/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadChains.h"
#include "Action.h"
#include "KelthuzadHazards.h"
#include "Map.h"
#include "NaxxInterrupts.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidSplash.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include <algorithm>
#include <iterator>

namespace NaxxKelthuzad
{
namespace
{
constexpr uint32 SPELL_CYCLONE = 33786;

struct ControlSpell
{
    uint8 playerClass;
    uint32 spellId;
};

constexpr ControlSpell CONTROLS[] = {{CLASS_DRUID, SPELL_CYCLONE}, {CLASS_PALADIN, 10308}, {CLASS_SHAMAN, 51514},
                                     {CLASS_MAGE, 12826},          {CLASS_PALADIN, 20066}, {CLASS_WARLOCK, 6215},
                                     {CLASS_ROGUE, 2094}};

constexpr uint64 HELD_BY = (1ull << MECHANIC_BANISH) | (1ull << MECHANIC_STUN) | (1ull << MECHANIC_POLYMORPH) |
                           (1ull << MECHANIC_KNOCKOUT) | (1ull << MECHANIC_FEAR) | (1ull << MECHANIC_DISORIENTED) |
                           (1ull << MECHANIC_HORROR) | (1ull << MECHANIC_SAPPED);

constexpr int32 NEXT_CONTROL_MS = 1500;
constexpr uint32 DUTY_MS = 4000;
constexpr float CONTROL_WALK = 10.0f;
constexpr float CONTROL_STANDOFF = 2.0f;

constexpr uint32 FIRST_CHAINS_MS = 90000;
constexpr uint32 CHAINS_PERIOD_MS = 90000;
constexpr int32 CHAINS_LATE_MS = 8000;
constexpr int32 LONGEST_SPLASH_MS = 20000;
constexpr float SPLASH_YARDS = 15.0f;

struct ControlPick
{
    uint32 spellId = 0;
    uint32 rank = 0;
};

int32 HeldForMs(Player* victim)
{
    int32 longest = 0;
    for (auto const& [id, application] : victim->GetAppliedAuras())
    {
        Aura const* aura = application->GetBase();
        if (aura->GetSpellInfo()->GetAllEffectsMechanicMask() & HELD_BY)
            longest = std::max(longest, aura->GetDuration());
    }
    return longest;
}

bool NeedsControl(Player* victim)
{
    return victim && victim->IsAlive() && Chained(victim) && HeldForMs(victim) <= NEXT_CONTROL_MS;
}

bool ReadyFor(Player* member, uint32 spellId, Player* victim)
{
    if (!victim->HasAura(SPELL_CYCLONE))
        return ReadySpell(member, spellId, victim);

    return member->HasSpell(spellId) && CanPay(member, spellId) && !member->GetSpellHistory()->HasCooldown(spellId) &&
           !member->HasUnitState(UNIT_STATE_LOST_CONTROL);
}

ControlPick ControlOf(Player* member, Player* victim)
{
    ControlPick best;
    uint32 rank = 0;
    for (ControlSpell const& row : CONTROLS)
    {
        ++rank;
        if (row.playerClass != member->getClass() || !ReadyFor(member, row.spellId, victim))
            continue;

        SpellInfo const* spell = sSpellMgr->AssertSpellInfo(row.spellId);
        uint32 const worn = victim->GetDiminishing(GetDiminishingReturnsGroupForSpell(spell, false));
        uint32 const cost = worn * std::size(CONTROLS) + rank;
        if (worn < DIMINISHING_LEVEL_IMMUNE && (!best.spellId || cost < best.rank))
            best = {row.spellId, cost};
    }
    return best;
}

float ReachOf(Player* member, uint32 spellId, Player* victim)
{
    return member->GetSpellMaxRangeForTarget(victim, sSpellMgr->AssertSpellInfo(spellId));
}

bool MayControl(KelthuzadEncounterState const& state, Player* member)
{
    ObjectGuid const guid = member->GetGUID();
    return IsDutyBot(member) && !Chained(member) && !Frozen(member) && state.guardianTank.Get() != guid &&
           state.holder.Get() != guid && !state.rescue.count(guid) && !state.control.count(guid) &&
           !state.steps.count(guid);
}

Player* VictimOf(Player* bot)
{
    auto const& control = KelthuzadStateOf(bot).control;
    auto const duty = control.find(bot->GetGUID());
    Player* victim = duty == control.end() ? nullptr : ObjectAccessor::GetPlayer(*bot, duty->second);
    return NeedsControl(victim) ? victim : nullptr;
}

bool ChainedNear(Player* bot)
{
    std::vector<Player*> const raid = LivingRaiders(bot);
    Unit* target = CurrentTargetOf(bot);
    return std::any_of(raid.begin(), raid.end(),
                       [=](Player* member)
                       {
                           return Chained(member) &&
                                  (Distance(At(member), At(bot)) <= SPLASH_YARDS ||
                                   (target && Distance(At(member), At(target)) <= SPLASH_YARDS));
                       });
}

bool Jumps(Player* bot, SpellInfo const* spell)
{
    return spell && std::any_of(std::begin(spell->Effects), std::end(spell->Effects),
                                [&](SpellEffectInfo const& effect)
                                {
                                    uint32 targets = effect.ChainTarget;
                                    bot->ApplySpellMod(spell->Id, SPELLMOD_JUMP_TARGETS, targets);
                                    return effect.IsEffect() && targets > 1;
                                });
}

std::optional<int32> SplashForMs(Player* bot, Action* action, RaidSplashCache& splash)
{
    RaidSplashCache::Facts& facts = splash.Of(action);
    SpellInfo const* spell = facts.cast ? sSpellMgr->GetSpellInfo(facts.spellId.Get(AiOf(bot), facts.cast)) : nullptr;
    if ((!Jumps(bot, spell) && !IsRaidAreaDamage(AiOf(bot), action, splash)) || facts.heal ||
        (spell && spell->IsPositive() && !facts.summon))
        return std::nullopt;

    return spell ? spell->GetDuration() : 0;
}

void DropDuties(KelthuzadEncounterState& state, Player* bot, std::vector<Player*>& timedOut, uint32 now)
{
    std::vector<ObjectGuid> ended;
    for (auto const& [guid, victimGuid] : state.control)
    {
        Player* member = ObjectAccessor::GetPlayer(*bot, guid);
        bool const late = getMSTimeDiff(state.controlSinceMs[guid], now) > DUTY_MS;
        if (member && late)
            timedOut.push_back(member);
        if (late || !member || !member->IsAlive() || Chained(member) || Frozen(member) ||
            !NeedsControl(ObjectAccessor::GetPlayer(*bot, victimGuid)))
            ended.push_back(guid);
    }

    for (ObjectGuid const& guid : ended)
    {
        state.control.erase(guid);
        state.controlSinceMs.erase(guid);
    }
}

Player* ControllerFor(KelthuzadEncounterState const& state, Player* victim, std::vector<Player*> const& raid,
                      std::vector<Player*> const& timedOut)
{
    auto const reaches = [&](Player* member)
    {
        if (!MayControl(state, member) || std::find(timedOut.begin(), timedOut.end(), member) != timedOut.end())
            return false;

        ControlPick const pick = ControlOf(member, victim);
        return pick.spellId &&
               member->IsWithinCombatRange(victim, ReachOf(member, pick.spellId, victim) + CONTROL_WALK);
    };
    return Lowest(raid, reaches,
                  [victim](Player* member)
                  { return std::make_pair(ControlOf(member, victim).rank, Distance(At(member), At(victim))); });
}
}

bool Controls(Player* bot) { return KelthuzadStateOf(bot).control.count(bot->GetGUID()); }

bool ServesHim(Player* bot) { return Fighting(bot) && Chained(bot); }

std::optional<Stand> ControlStand(Player* bot)
{
    Player* victim = VictimOf(bot);
    uint32 const spellId = victim ? ControlOf(bot, victim).spellId : 0;
    float const reach = spellId ? ReachOf(bot, spellId, victim) : 0.0f;
    if (!spellId || bot->IsWithinCombatRange(victim, reach))
        return std::nullopt;

    Point const at = Ahead(At(victim), Bearing(At(victim), At(bot)), std::max(reach - CONTROL_STANDOFF, 1.0f));
    return Stand{at, 0.5f, false, FloorZ(at)};
}

Unit* ControlDue(Player* bot)
{
    Player* victim = VictimOf(bot);
    return victim && !victim->HasAura(SPELL_CYCLONE) && !ControlStand(bot) && ControlOf(bot, victim).spellId ? victim
                                                                                                          : nullptr;
}

bool ControlChained(Player* bot)
{
    Player* victim = VictimOf(bot);
    uint32 const spellId = victim ? ControlOf(bot, victim).spellId : 0;
    if (!spellId)
        return false;

    if (sSpellMgr->AssertSpellInfo(spellId)->CheckShapeshift(bot->GetShapeshiftForm()) != SPELL_CAST_OK)
    {
        AiOf(bot)->RemoveShapeshift();
        AiOf(bot)->RemoveAura("tree of life");
    }
    return AiOf(bot)->CastSpell(spellId, victim);
}

bool VetoFriendlyFire(Player* bot, Action* action, RaidSplashCache& splash)
{
    KelthuzadEncounterState const& state = KelthuzadStateOf(bot);
    int32 const chainsInMs = static_cast<int32>(state.chainsDueMs - getMSTime());
    bool const chainsNear = state.chainsDueMs && chainsInMs > -CHAINS_LATE_MS && chainsInMs <= LONGEST_SPLASH_MS &&
                            !HoldsGuardians(bot);
    if (!InFight(bot) || (!state.chainsUp && !chainsNear))
        return false;

    Unit* target = action->GetTarget();
    if (target && target->IsPlayer() && Chained(target->ToPlayer()))
        return true;

    std::optional<int32> const lasts = SplashForMs(bot, action, splash);
    return lasts && ((chainsNear && *lasts > 0 && chainsInMs <= *lasts) || (state.chainsUp && ChainedNear(bot)));
}

void UpdateChainsClock(KelthuzadEncounterState& state, Player* bot, uint32 now)
{
    if (bot->GetMap()->GetDifficulty() != RAID_DIFFICULTY_25MAN_NORMAL || !InFight(bot))
        return;

    if (!state.chainsDueMs)
        state.chainsDueMs = now + FIRST_CHAINS_MS;

    std::vector<Player*> const raid = LivingRaiders(bot);
    bool const up = std::any_of(raid.begin(), raid.end(), &Chained);
    if (up && !state.chainsUp)
        state.chainsDueMs = now + CHAINS_PERIOD_MS;
    state.chainsUp = up;
}

void UpdateControl(KelthuzadEncounterState& state, Player* bot, uint32 now)
{
    std::vector<Player*> timedOut;
    DropDuties(state, bot, timedOut, now);

    std::vector<Player*> const raid = LivingRaiders(bot);
    for (Player* victim : raid)
    {
        bool const covered = std::any_of(state.control.begin(), state.control.end(), [victim](auto const& duty)
                                         { return duty.second == victim->GetGUID(); });
        Player* controller = covered || !NeedsControl(victim) ? nullptr : ControllerFor(state, victim, raid, timedOut);
        if (!controller)
            continue;

        state.control[controller->GetGUID()] = victim->GetGUID();
        state.controlSinceMs[controller->GetGUID()] = now;
        CutCast(controller);
    }
}
}
