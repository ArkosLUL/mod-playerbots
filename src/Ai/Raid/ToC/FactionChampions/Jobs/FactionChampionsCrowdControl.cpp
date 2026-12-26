/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsCrowdControl.h"

#include <algorithm>
#include <array>
#include <limits>
#include <optional>
#include <tuple>

#include "Creature.h"
#include "FactionChampionsBallKite.h"
#include "FactionChampionsChain.h"
#include "FactionChampionsDefencePeel.h"
#include "FactionChampionsTargets.h"
#include "Player.h"
#include "RaidCombatHelpers.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr int32 CC_MIN_HOLD_MS = 2500;
constexpr int32 CC_RECAST_LEAD_MS = 2000;
constexpr int32 CC_RECAST_SLACK_MS = 400;
constexpr uint32 CC_DUTY_MS = 3000;
constexpr uint32 CC_SETTLE_MS = 1500;

constexpr std::array<uint32, 4> POLYMORPH_RANKS = {12826, 12825, 12824, 118};
constexpr std::array<uint32, 3> FEAR_RANKS = {6215, 6213, 5782};
constexpr std::array<uint32, 2> BANISH_RANKS = {18647, 710};
constexpr std::array<uint32, 1> HEX_RANKS = {51514};
constexpr uint32 SPELL_CAT_FORM = 768;
constexpr float CC_WALK_REACH = 15.0f;
constexpr uint32 CC_WALK_MS = 3000;
constexpr float CC_CHASED_RADIUS = 30.0f;
constexpr float CC_WALK_INSIDE = 3.0f;
constexpr float CC_SAME_SPOT = 3.0f;

struct Caster
{
    Player* player = nullptr;
    std::vector<uint32> spells;
    std::vector<Champion const*> holders{};
    bool busy = false;
};

struct CcOption
{
    Caster* caster = nullptr;
    uint32 spellId = 0;
    bool walk = false;
    bool breaks = false;
    int32 holdMs = 0;
    float distance = 0.0f;
};

bool AllDiminish(Unit const* unit)
{
    Creature const* creature = unit->ToCreature();
    return creature && creature->HasFlagsExtra(CREATURE_FLAG_EXTRA_ALL_DIMINISH);
}

int32 NextCcDurationMs(Unit* target, SpellInfo const* info)
{
    int32 duration = info->GetMaxDuration();
    DiminishingGroup const group = GetDiminishingReturnsGroupForSpell(info, false);
    if (duration < 0 || group == DIMINISHING_NONE)
        return duration;

    Unit const* owner = target->GetOwner();
    Unit const* drTarget = owner ? owner : target;

    int32 const limit = GetDiminishingReturnsLimitDuration(group, info);
    if (limit > 0 && duration > limit && (drTarget->IsPlayer() || AllDiminish(drTarget)))
        duration = limit;

    bool const likePlayer = drTarget->IsPlayer() || AllDiminish(target);
    DiminishingReturnsType const type = GetDiminishingReturnsGroupType(group);
    if (type != DRTYPE_ALL && !(type == DRTYPE_PLAYER && likePlayer))
        return duration;

    switch (target->GetDiminishing(group))
    {
        case DIMINISHING_LEVEL_2:
            return duration / 2;
        case DIMINISHING_LEVEL_3:
            return duration / 4;
        case DIMINISHING_LEVEL_IMMUNE:
            return 0;
        default:
            return duration;
    }
}

std::vector<uint32> CcSpells(Player* member, bool rangedDruid)
{
    if (!AiOf(member) || !IsRaidDpsBot(member))
        return {};

    std::vector<uint32> spells;
    switch (member->getClass())
    {
        case CLASS_MAGE:
            spells = {FirstKnownRank(member, POLYMORPH_RANKS)};
            break;
        case CLASS_WARLOCK:
            spells = {FirstKnownRank(member, BANISH_RANKS), FirstKnownRank(member, FEAR_RANKS)};
            break;
        case CLASS_DRUID:
            if (CycloneBot(member) || CatCaster(member, rangedDruid, SPELL_CYCLONE))
                spells = {SPELL_CYCLONE};
            break;
        case CLASS_SHAMAN:
            spells = {FirstKnownRank(member, HEX_RANKS)};
            break;
        default:
            break;
    }

    std::erase(spells, 0u);
    return spells;
}

bool CastingCcAt(Player* member, ObjectGuid target, uint32 spellId = 0)
{
    SpellInfo const* info = CastAt(member, target);
    return info && (spellId ? info->Id == spellId
                            : info->HasAura(SPELL_AURA_MOD_FEAR) || info->HasAura(SPELL_AURA_MOD_STUN) ||
                                  info->HasAura(SPELL_AURA_MOD_CONFUSE));
}

bool ClearForBreakable(Unit* target, std::vector<Player*> const& members, std::vector<Caster> const& casters)
{
    for (Player* member : members)
    {
        for (Unit* controlled : member->m_Controlled)
            if (controlled->IsAlive() && controlled->GetVictim() == target)
                return false;

        if (CastAt(member, target->GetGUID()))
            return false;

        if (std::ranges::find(casters, member, &Caster::player) == casters.end() &&
            (member->GetVictim() == target || member->GetTarget() == target->GetGUID()))
            return false;
    }

    return !CarriesGroupDot(target);
}

std::vector<Champion const*> CcCandidates(FactionChampionsState const& state, Creature* chained)
{
    ObjectGuid const killGuid = state.killTarget.Get();
    std::vector<Champion const*> candidates;
    for (Champion const& champion : state.champions)
        if (champion.inCombat && !champion.pulled && !champion.iced && champion.guid != killGuid &&
            champion.guid != state.suspended && champion.guid != state.skulled &&
            !(chained && champion.guid == chained->GetGUID()))
            candidates.push_back(&champion);

    ObjectGuid const danger = state.danger.Get();
    Champion const* kill = state.First([killGuid](Champion const& champion) { return champion.guid == killGuid; });
    auto const rank = [danger, kill](Champion const* champion) -> std::pair<int, float>
    {
        if (champion->Heals() && !champion->covered)
            return {0, kill ? Distance(kill->at, champion->at) : 0.0f};

        return {champion->Heals()           ? 1
                : champion->guid == danger  ? 2
                : champion->covered         ? 5
                : IsMelee(champion->kind)   ? 4
                                            : 3,
                0.0f};
    };

    std::ranges::stable_sort(candidates, {}, rank);
    return candidates;
}

bool HoldsPastRecast(Aura const* aura, Player* caster, uint32 spellId)
{
    if (!aura || aura->GetDuration() < 0)
        return aura != nullptr;

    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    int32 const castMs = info ? static_cast<int32>(info->CalcCastTime(caster)) : 0;
    return aura->GetDuration() > castMs + CC_RECAST_SLACK_MS;
}

bool Chased(FactionChampionsState const& state, Player* member)
{
    return state.First(
        [member](Champion const& champion)
        {
            Creature* creature = champion.inCombat ? AliveCreature(member, champion.guid) : nullptr;
            return creature && KitesFrom(member, creature) && member->GetExactDist2d(creature) <= CC_CHASED_RADIUS;
        });
}

void ReleaseDuties(FactionChampionsState& state, Player* bot, std::vector<Caster> const& casters,
                   std::vector<Champion const*> const& candidates, uint32 now)
{
    std::erase_if(
        state.ccDuties,
        [&](auto const& held)
        {
            auto const& [ccBot, duty] = held;
            auto const caster = std::ranges::find(casters, ccBot, [](Caster const& entry)
                                                  { return entry.player->GetGUID(); });
            Player* player = caster != casters.end() ? caster->player : nullptr;
            bool const wanted = std::ranges::find(candidates, duty.target, &Champion::guid) != candidates.end();
            Creature* target = wanted ? AliveCreature(bot, duty.target) : nullptr;
            if (target && ChainGuarded(bot, target))
                target = nullptr;

            bool const casting = player && CastingCcAt(player, duty.target, duty.spellId);
            if (casting && !target)
                player->InterruptNonMeleeSpells(false);

            bool const keep =
                player && target && InControl(player) && !Chased(state, player) &&
                (casting ||
                 (!HoldsPastRecast(target->GetAura(duty.spellId, ccBot), player, duty.spellId) &&
                  getMSTimeDiff(duty.sinceMs, now) < CC_DUTY_MS + (duty.walk ? CC_WALK_MS : 0)));
            if (!keep)
                state.ccTargets.erase(ccBot);

            return !keep;
        });
}

std::vector<CcOption> CcOptions(FactionChampionsState const& state, Champion const& champion, Creature* target,
                                std::vector<Player*> const& members, std::vector<Caster>& casters)
{
    std::optional<bool> clear;
    std::vector<CcOption> options;
    for (Caster& entry : casters)
    {
        Player* caster = entry.player;
        if (entry.busy || !InControl(caster))
            continue;

        bool const standsForCyclone = CycloneBot(caster) && state.KillTargetOut() && PackHealer(state);
        for (std::size_t i = 0; i < entry.spells.size(); ++i)
        {
            uint32 const spellId = entry.spells[i];
            Champion const* holder = entry.holders[i];
            if (holder && (holder->guid == champion.guid || !champion.Heals() || holder->Heals()))
                continue;

            SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
            if (!info || !SpellReady(caster, spellId) || !info->CheckTargetCreatureType(target) ||
                target->IsImmunedToSpell(info))
                continue;

            float const range = info->GetMaxRange(false, caster);
            bool const walk = !caster->IsWithinCombatRange(target, range);
            if (walk && (standsForCyclone || !caster->IsWithinCombatRange(target, range + CC_WALK_REACH)))
                continue;

            int32 const holdMs = NextCcDurationMs(target, info);
            if (holdMs >= 0 && holdMs <= CC_MIN_HOLD_MS)
                continue;

            bool const breaks = BreaksOnDamage(spellId);
            if (breaks && !Once(clear, [&] { return ClearForBreakable(target, members, casters); }))
                continue;

            options.push_back({&entry, spellId, walk, breaks, holdMs, caster->GetExactDist(target)});
        }
    }

    std::ranges::sort(options, {},
                      [](CcOption const& option)
                      {
                          int32 const hold = option.holdMs < 0 ? std::numeric_limits<int32>::min() : -option.holdMs;
                          return std::tuple(option.walk, option.breaks, hold, option.distance);
                      });
    return options;
}
}

uint32 PlayerCcAura(Unit* unit, int32* leftMs)
{
    uint32 spellId = 0;
    int32 longest = 0;
    for (AuraType type : {SPELL_AURA_MOD_FEAR, SPELL_AURA_MOD_STUN, SPELL_AURA_MOD_CONFUSE})
    {
        for (AuraEffect const* effect : unit->GetAuraEffectsByType(type))
        {
            if (!effect->GetCasterGUID().IsPlayer())
                continue;

            int32 const left = effect->GetBase()->GetDuration();
            if (!spellId || left < 0 || (longest >= 0 && left > longest))
            {
                spellId = effect->GetId();
                longest = left;
            }
        }
    }

    if (leftMs)
        *leftMs = longest;

    return spellId;
}

void UpdateCcAuras(FactionChampionsState& state)
{
    Release(state.ccAuras,
            [&state](ObjectGuid guid, uint32)
            {
                return !state.First([guid](Champion const& champion)
                                    { return champion.guid == guid && champion.ccAura; });
            });

    for (Champion const& champion : state.champions)
        if (champion.ccAura)
            state.ccAuras.Set(champion.guid, champion.ccAura);
}

void UpdateCcDuties(FactionChampionsState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    bool const rangedDruid = std::ranges::any_of(members, RangedDruid);
    std::vector<Caster> casters;
    for (Player* member : members)
        if (std::vector<uint32> spells = CcSpells(member, rangedDruid); !spells.empty())
            casters.push_back({member, std::move(spells)});

    std::ranges::sort(casters, {}, [](Caster const& caster) { return caster.player->GetGUID().GetRawValue(); });

    std::vector<Champion const*> const candidates = CcCandidates(state, ChainTarget(bot));
    ReleaseDuties(state, bot, casters, candidates, now);
    if (getMSTimeDiff(state.liveSinceMs, now) < CC_SETTLE_MS)
        return;

    for (Caster& caster : casters)
    {
        caster.busy = state.ccDuties.contains(caster.player->GetGUID()) || Chased(state, caster.player);
        for (uint32 spellId : caster.spells)
            caster.holders.push_back(state.First(
                [&](Champion const& champion)
                {
                    Creature* creature = AliveCreature(bot, champion.guid);
                    return creature && HoldsPastRecast(creature->GetAura(spellId, caster.player->GetGUID()),
                                                       caster.player, spellId);
                }));
    }

    for (Champion const* champion : candidates)
    {
        if (std::ranges::all_of(casters, &Caster::busy))
            break;

        bool const covered = std::ranges::any_of(state.ccDuties, [champion](auto const& held)
                                                 { return held.second.target == champion->guid; });
        Creature* target = covered ? nullptr : AliveCreature(bot, champion->guid);
        if (!target || ChainGuarded(bot, target) || target->HasAura(SPELL_BLADESTORM))
            continue;

        int32 ccLeftMs = 0;
        if (PlayerCcAura(target, &ccLeftMs) && (ccLeftMs < 0 || ccLeftMs > CC_RECAST_LEAD_MS))
            continue;

        if (std::ranges::any_of(members, [champion](Player* member) { return CastingCcAt(member, champion->guid); }))
            continue;

        for (CcOption const& option : CcOptions(state, *champion, target, members, casters))
        {
            Player* caster = option.caster->player;
            if (!option.walk && !caster->IsWithinLOSInMap(target))
                continue;

            state.ccDuties[caster->GetGUID()] = {champion->guid, option.spellId, now, option.walk};
            state.ccTargets.Set(caster->GetGUID(), champion->guid);
            option.caster->busy = true;
            break;
        }
    }
}

SpellAt<uint32> CcOrder(Player* bot)
{
    FactionChampionsState const* state = LiveChampions(bot);
    if (!state)
        return {};

    auto const duty = state->ccDuties.find(bot->GetGUID());
    if (duty == state->ccDuties.end())
        return {};

    return {AliveCreature(bot, duty->second.target), duty->second.spellId};
}

bool WalkToCrowdControl(ChampionsWalk& walk, Player* bot)
{
    SpellAt<uint32> const cc = CcOrder(bot);
    SpellInfo const* info = cc ? sSpellMgr->GetSpellInfo(cc.spell) : nullptr;
    if (!info)
        return walk.Stop();

    Unit* champion = cc.target;
    float const range = info->GetMaxRange(false, bot);
    if (!bot->IsWithinCombatRange(champion, range) || !bot->IsWithinLOSInMap(champion))
    {
        float const away = bot->GetExactDist2d(champion);
        float const share = away > 0.0f ? std::max(0.0f, range - CC_WALK_INSIDE) / away : 0.0f;
        Position const spot(champion->GetPositionX() + (bot->GetPositionX() - champion->GetPositionX()) * share,
                            champion->GetPositionY() + (bot->GetPositionY() - champion->GetPositionY()) * share,
                            bot->GetPositionZ());
        return walk.HeadsFor(spot, CC_SAME_SPOT) || walk.WalkTo(spot);
    }

    walk.Stop();
    return StandForCast(bot, cc.spell) && ShiftForCast(bot, cc.spell) && AiOf(bot)->CastSpell(cc.spell, champion);
}

bool HasCcDuty(Player* member)
{
    FactionChampionsState const* state = ChampionsOf(member);
    return state && state->ccDuties.contains(member->GetGUID());
}

bool IsCcProtected(Player* bot, Unit* unit)
{
    FactionChampionsState const* state = unit ? LiveChampions(bot) : nullptr;
    if (!state)
        return false;

    return std::ranges::any_of(state->ccDuties,
                               [unit](auto const& held)
                               {
                                   return held.second.target == unit->GetGUID() &&
                                          BreaksOnDamage(held.second.spellId);
                               }) ||
           HeldByBreakableCc(unit) || BreakablePeelAt(bot, unit);
}

SpellInfo const* CastAt(Player* member, ObjectGuid target)
{
    Spell const* spell = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    return spell && spell->m_targets.GetUnitTargetGUID() == target ? spell->GetSpellInfo() : nullptr;
}

bool HeldByBreakableCc(Unit* unit) { return unit && BreaksOnDamage(PlayerCcAura(unit)); }

bool BreaksOnDamage(uint32 spellId)
{
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || (info->AuraInterruptFlags & AURA_INTERRUPT_FLAG_TAKE_DAMAGE))
        return info != nullptr;

    return info->ProcFlags && !info->HasAura(SPELL_AURA_PROC_TRIGGER_SPELL) &&
           std::ranges::any_of(std::array{SPELL_AURA_MOD_CONFUSE, SPELL_AURA_MOD_FEAR, SPELL_AURA_MOD_STUN,
                                          SPELL_AURA_MOD_ROOT, SPELL_AURA_TRANSFORM},
                               [info](AuraType aura) { return info->HasAura(aura); });
}

bool CarriesGroupDot(Unit* unit)
{
    if (!unit)
        return false;

    for (AuraType type : {SPELL_AURA_PERIODIC_DAMAGE, SPELL_AURA_PERIODIC_DAMAGE_PERCENT, SPELL_AURA_PERIODIC_LEECH})
        for (AuraEffect const* effect : unit->GetAuraEffectsByType(type))
            if (Unit* caster = effect->GetCaster())
                if (caster->GetCharmerOrOwnerPlayerOrPlayerItself())
                    return true;

    return false;
}

bool RangedDruid(Player* member)
{
    return member->getClass() == CLASS_DRUID && IsRaidDpsBot(member) && !PlayerbotAI::IsMelee(member) &&
           member->HasSpell(SPELL_CYCLONE);
}

bool CycloneBot(Player* member) { return RangedDruid(member) && AiOf(member); }

bool CatCaster(Player* member, bool rangedDruid, uint32 spellId)
{
    if (rangedDruid || member->getClass() != CLASS_DRUID || !AiOf(member) || !IsRaidDpsBot(member) ||
        !PlayerbotAI::IsMelee(member) || !spellId || !member->HasSpell(spellId))
        return false;

    SpellInfo const* spell = sSpellMgr->GetSpellInfo(spellId);
    SpellInfo const* form = sSpellMgr->GetSpellInfo(SPELL_CAT_FORM);
    return spell && form &&
           spell->CalcPowerCost(member, spell->GetSchoolMask()) + form->CalcPowerCost(member, form->GetSchoolMask()) <=
               static_cast<int32>(member->GetPower(POWER_MANA));
}
}
