/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperInterrupts.h"

#include <algorithm>
#include <iterator>
#include <vector>

#include "DeathwhisperCommon.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperState.h"
#include "RaidObs.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr float LDW_MELEE_INTERRUPT_RANGE = 5.0f;
constexpr uint32 LDW_KICK_UPDATE_MS = 100;
constexpr uint32 LDW_KICK_PLAN_MS = 1000;

char const* const LDW_INTERRUPTS[] = {"kick", "pummel", "shield bash", "mind freeze", "counterspell", "wind shear"};

using IcecrownHelpers::IsHealer;
using IcecrownHelpers::PlayerOf;

SpellInfo const* InterruptInfo(PlayerbotAI* botAI, char const* name)
{
    uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
    return spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
}

int KickerRank(Player* member)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || !IsDutyBot(member) || IsTankPlayer(member) || IsHealer(member) || IsDominated(member))
        return -1;

    int const magic = PlayerbotAI::IsMelee(member) ? 0 : 1;
    int rank = -1;
    for (char const* name : LDW_INTERRUPTS)
        if (SpellInfo const* info = InterruptInfo(memberAI, name))
            rank = std::max(rank, (info->SchoolMask & SPELL_SCHOOL_MASK_NORMAL) ? 2 : magic);

    return rank;
}

bool KeepsSlot(Player* bot, ObjectGuid holder, std::vector<Player*> const& pool)
{
    return std::any_of(pool.begin(), pool.end(), [holder](Player* member) { return member->GetGUID() == holder; }) &&
           PlayerOf(bot, holder);
}

void FillSlots(Player* bot, RaidObs::ObsGuidMap<uint8>& slots, uint8 count, std::vector<Player*>& pool,
               std::vector<Player*> const& kickers)
{
    std::vector<ObjectGuid> stale;
    for (auto const& [holder, slot] : slots)
        if (slot > count || !KeepsSlot(bot, holder, kickers))
            stale.push_back(holder);

    for (ObjectGuid const& holder : stale)
        slots.erase(holder);

    for (uint8 slot = 1; slot <= count; ++slot)
    {
        if (std::any_of(slots.begin(), slots.end(), [slot](auto const& held) { return held.second == slot; }))
            continue;

        auto const next = std::find_if(pool.begin(), pool.end(),
                                       [&slots](Player* member) { return !slots.count(member->GetGUID()); });
        if (next == pool.end())
            break;

        slots.Set((*next)->GetGUID(), slot);
        pool.erase(next);
    }

    pool.erase(std::remove_if(pool.begin(), pool.end(),
                              [&slots](Player* member) { return slots.count(member->GetGUID()) != 0; }),
               pool.end());
}

Player* SlotHolder(Player* bot, RaidObs::ObsGuidMap<uint8> const& slots, uint8 slot)
{
    for (auto const& [holder, held] : slots)
        if (held == slot)
            return PlayerOf(bot, holder);

    return nullptr;
}

bool InRotation(LdwState const& state, Player* member) { return state.boltRota.count(member->GetGUID()) != 0; }

bool ShroudBound(LdwState const& state, Player* member) { return state.shroudKick.count(member->GetGUID()) != 0; }

Player* FrostboltKicker(Player* bot, Creature* boss, LdwState const& state)
{
    if (state.bolts)
    {
        uint8 const slot = static_cast<uint8>((state.bolts - 1) % LDW_ROTA_SLOTS + 1);
        for (uint8 pick : {slot, static_cast<uint8>(slot + LDW_ROTA_SLOTS)})
        {
            Player* holder = SlotHolder(bot, state.boltRota, pick);
            if (holder && holder->IsAlive() && !IsDominated(holder) && !ShroudBound(state, holder) &&
                LdwReadyInterrupt(holder, boss))
                return holder;
        }
    }

    Player* first = nullptr;
    for (Player* member : MembersOnMap(bot))
        if (IsDutyBot(member) && !ShroudBound(state, member) && (!first || member->GetGUID() < first->GetGUID()) &&
            LdwReadyInterrupt(member, boss))
            first = member;

    return first;
}

bool CastingFrostbolt(Unit* boss)
{
    return boss->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_FROSTBOLT, boss)) != nullptr;
}

bool PhysicalKickOnly(Unit* target) { return target->HasAura(SPELL_LDW_SHROUD_OF_THE_OCCULT); }

bool CastingKickableBolt(Creature* add)
{
    if (!add || !add->IsAlive())
        return false;

    uint32 spell = 0;
    if (add->GetEntry() == NPC_LDW_CULT_ADHERENT || add->GetEntry() == NPC_LDW_REANIMATED_ADHERENT)
        spell = SPELL_LDW_DEATHCHILL_BOLT;
    else if (add->GetEntry() == NPC_LDW_EMPOWERED_ADHERENT)
        spell = SPELL_LDW_DEATHCHILL_BLAST;
    else
        return false;

    return add->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(spell, add)) != nullptr;
}

bool KickHeldFor(LdwState const& state, ObjectGuid add)
{
    return std::any_of(state.kickDuty.begin(), state.kickDuty.end(),
                       [add](auto const& duty) { return duty.second == add; });
}

Player* ShroudKicker(Player* bot, LdwState const& state, ObjectGuid add)
{
    for (auto const& [kicker, held] : state.shroudKick)
        if (held == add)
            return PlayerOf(bot, kicker);

    return nullptr;
}

bool ShroudedEmpowered(Creature* add)
{
    return add && add->IsAlive() && add->IsInCombat() && add->GetEntry() == NPC_LDW_EMPOWERED_ADHERENT &&
           add->HasAura(SPELL_LDW_SHROUD_OF_THE_OCCULT);
}

bool KeepsShroudKick(Player* holder, Creature* add, LdwState const& state)
{
    return holder && holder->IsAlive() && !IsDominated(holder) && add && add->IsAlive() &&
           add->GetEntry() == NPC_LDW_EMPOWERED_ADHERENT &&
           (add->HasAura(SPELL_LDW_SHROUD_OF_THE_OCCULT) || CastingKickableBolt(add)) &&
           !LdwShadeLeadMs(holder, state).has_value();
}

bool KicksShroud(Player* member)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || (member->getClass() != CLASS_ROGUE && member->getClass() != CLASS_WARRIOR))
        return false;

    for (char const* name : LDW_INTERRUPTS)
    {
        SpellInfo const* info = InterruptInfo(memberAI, name);
        if (info && (info->SchoolMask & SPELL_SCHOOL_MASK_NORMAL) &&
            info->CheckShapeshift(member->GetShapeshiftForm()) == SPELL_CAST_OK &&
            member->HasItemFitToSpellRequirements(info))
            return true;
    }

    return false;
}

bool FreeForShroud(Player* member, LdwState const& state)
{
    ObjectGuid const guid = member->GetGUID();
    return IsDutyBot(member) && member->IsAlive() && !IsDominated(member) && !IsTankPlayer(member) &&
           !state.shroudKick.count(guid) && !state.kickDuty.count(guid) && !state.ccDuty.count(guid) &&
           !state.stunDuty.count(guid) && !state.purgeDuty.count(guid) && !state.mdDuty.count(guid) &&
           !state.mdSide.count(guid) && !state.salvationDuty.count(guid) && !state.freeDuty.count(guid) &&
           !state.snareDuty.count(guid) && !LdwShadeLeadMs(member, state).has_value() && KicksShroud(member);
}

void UpdateShroudKicks(Player* bot, LdwState& state)
{
    std::vector<ObjectGuid> done;
    for (auto const& [kicker, addGuid] : state.shroudKick)
        if (!KeepsShroudKick(PlayerOf(bot, kicker), ObjectAccessor::GetCreature(*bot, addGuid), state))
            done.push_back(kicker);

    for (ObjectGuid const& kicker : done)
        state.shroudKick.erase(kicker);

    std::vector<Player*> const members = MembersOnMap(bot);
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!ShroudedEmpowered(add) || ShroudKicker(bot, state, guid))
            continue;

        Player* best = nullptr;
        for (Player* member : members)
            if (FreeForShroud(member, state) &&
                (!best || member->GetExactDist2d(add) < best->GetExactDist2d(add)))
                best = member;

        if (best)
            state.shroudKick[best->GetGUID()] = guid;
    }
}

bool IsLdwCaster(uint32 entry)
{
    switch (entry)
    {
        case NPC_LADY_DEATHWHISPER:
        case NPC_LDW_CULT_FANATIC:
        case NPC_LDW_DEFORMED_FANATIC:
        case NPC_LDW_REANIMATED_FANATIC:
        case NPC_LDW_CULT_ADHERENT:
        case NPC_LDW_EMPOWERED_ADHERENT:
        case NPC_LDW_REANIMATED_ADHERENT:
            return true;
        default:
            return false;
    }
}
}

bool LdwCastingKickable(Unit* unit)
{
    Creature* creature = unit ? unit->ToCreature() : nullptr;
    if (!creature)
        return false;

    return creature->GetEntry() == NPC_LADY_DEATHWHISPER ? CastingFrostbolt(creature) : CastingKickableBolt(creature);
}

bool LdwIsClassInterrupt(std::string const& name)
{
    return name == "spell lock" || std::any_of(std::begin(LDW_INTERRUPTS), std::end(LDW_INTERRUPTS),
                                               [&name](char const* kick) { return name == kick; });
}

bool LdwKickWasted(PlayerbotAI* botAI, Unit* target, std::string const& interrupt)
{
    Creature* unit = target ? target->ToCreature() : nullptr;
    if (!unit || !IsLdwCaster(unit->GetEntry()))
        return false;

    if (!LdwCastingKickable(unit))
        return true;

    if (!PhysicalKickOnly(unit))
        return false;

    SpellInfo const* info = InterruptInfo(botAI, interrupt.c_str());
    return !info || !(info->SchoolMask & SPELL_SCHOOL_MASK_NORMAL);
}

char const* LdwReadyInterrupt(Player* bot, Unit* target)
{
    PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
    if (!botAI || bot->HasUnitState(UNIT_STATE_CASTING))
        return nullptr;

    bool const physicalOnly = PhysicalKickOnly(target);
    for (char const* interrupt : LDW_INTERRUPTS)
    {
        SpellInfo const* info = InterruptInfo(botAI, interrupt);
        if (!info || !CanPayFor(bot, info) || info->CheckShapeshift(bot->GetShapeshiftForm()) != SPELL_CAST_OK ||
            (physicalOnly && !(info->SchoolMask & SPELL_SCHOOL_MASK_NORMAL)))
            continue;

        float const range = bot->GetSpellMaxRangeForTarget(target, info);
        bool const inReach =
            range <= LDW_MELEE_INTERRUPT_RANGE ? bot->IsWithinMeleeRange(target) : bot->IsWithinCombatRange(target, range);
        if (inReach && botAI->CanCastSpell(info->Id, target))
            return interrupt;
    }

    return nullptr;
}

bool LdwIsFrostboltInterrupter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    LdwState const* state = boss ? LiveState(botAI) : nullptr;
    if (!state)
        return false;

    bool const interrupter =
        IsDutyBot(bot) && CastingFrostbolt(boss) && LdwReadyInterrupt(bot, boss) && FrostboltKicker(bot, boss, *state) == bot;

    RaidObs::NoteDerived(bot, "ldw.interrupter", interrupter ? "1" : "0");
    return interrupter;
}

void LdwUpdateKickPlan(PlayerbotAI* botAI, LdwState& state)
{
    uint32 const now = getMSTime();
    if (state.kickPlanMs && getMSTimeDiff(state.kickPlanMs, now) < LDW_KICK_PLAN_MS)
        return;
    state.kickPlanMs = now;

    Player* bot = botAI->GetBot();
    std::vector<std::pair<int, Player*>> ranked;
    for (Player* member : MembersOnMap(bot))
    {
        int const rank = KickerRank(member);
        if (rank >= 0)
            ranked.emplace_back(rank, member);
    }

    std::sort(ranked.begin(), ranked.end(),
              [](auto const& a, auto const& b)
              { return a.first != b.first ? a.first > b.first : a.second->GetGUID() < b.second->GetGUID(); });

    std::vector<Player*> kickers;
    for (auto const& entry : ranked)
        kickers.push_back(entry.second);

    std::vector<Player*> pool = kickers;
    FillSlots(bot, state.spotKick, static_cast<uint8>(std::size(LDW_ADHERENT_SPOTS)), pool, kickers);

    for (auto it = ranked.rbegin(); it != ranked.rend(); ++it)
        if (state.spotKick.count(it->second->GetGUID()))
            pool.push_back(it->second);

    FillSlots(bot, state.boltRota, static_cast<uint8>(2 * LDW_ROTA_SLOTS), pool, kickers);
}

int LdwAdherentSpot(Unit* add)
{
    Creature* creature = add ? add->ToCreature() : nullptr;
    if (!creature)
        return -1;

    switch (creature->GetEntry())
    {
        case NPC_LDW_CULT_ADHERENT:
        case NPC_LDW_EMPOWERED_ADHERENT:
        case NPC_LDW_REANIMATED_ADHERENT:
            break;
        default:
            return -1;
    }

    for (size_t spot = 0; spot < std::size(LDW_ADHERENT_SPOTS); ++spot)
        if (creature->GetHomePosition().GetExactDist2d(LDW_ADHERENT_SPOTS[spot]) <= LDW_SPAWN_MATCH)
            return static_cast<int>(spot);

    return -1;
}

Creature* LdwSpotAdherent(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const held = state->spotKick.find(bot->GetGUID());
    if (held == state->spotKick.end())
        return nullptr;

    Creature* pick = nullptr;
    for (ObjectGuid const& guid : state->adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (add && add->IsAlive() && add->IsInCombat() && LdwAdherentSpot(add) + 1 == held->second &&
            (!pick || add->GetGUID() < pick->GetGUID()))
            pick = add;
    }

    return pick;
}

void LdwUpdateBoltKicks(PlayerbotAI* botAI, Creature* boss, LdwState& state)
{
    uint32 const now = getMSTime();
    if (state.kickUpdatedMs && getMSTimeDiff(state.kickUpdatedMs, now) < LDW_KICK_UPDATE_MS)
        return;
    state.kickUpdatedMs = now;

    bool const frostbolt = CastingFrostbolt(boss);
    if (frostbolt && !state.boltCasting)
        ++state.bolts;
    state.boltCasting = frostbolt;

    Player* bot = botAI->GetBot();
    UpdateShroudKicks(bot, state);

    std::vector<ObjectGuid> done;
    for (auto const& [kicker, addGuid] : state.kickDuty)
    {
        Player* holder = PlayerOf(bot, kicker);
        Creature* add = ObjectAccessor::GetCreature(*bot, addGuid);
        if (!holder || !holder->IsAlive() || IsDominated(holder) || !CastingKickableBolt(add) ||
            !LdwReadyInterrupt(holder, add))
            done.push_back(kicker);
    }

    for (ObjectGuid const& kicker : done)
        state.kickDuty.erase(kicker);

    std::vector<Creature*> casting;
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (CastingKickableBolt(add) && !KickHeldFor(state, guid))
            casting.push_back(add);
    }

    if (casting.empty())
        return;

    bool const barrier = boss->HasAura(SPELL_LDW_MANA_BARRIER);
    std::vector<Player*> free;
    for (Player* member : MembersOnMap(bot))
        if (IsDutyBot(member) && member->IsAlive() && !IsDominated(member) && !state.kickDuty.count(member->GetGUID()) &&
            !state.ccDuty.count(member->GetGUID()) && !ShroudBound(state, member))
            free.push_back(member);

    std::sort(free.begin(), free.end(), [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); });
    std::sort(casting.begin(), casting.end(), [](Creature* a, Creature* b) { return a->GetGUID() < b->GetGUID(); });

    for (Creature* add : casting)
    {
        Player* bound = ShroudKicker(bot, state, add->GetGUID());
        if (bound && !state.kickDuty.count(bound->GetGUID()) && LdwReadyInterrupt(bound, add))
        {
            state.kickDuty[bound->GetGUID()] = add->GetGUID();
            continue;
        }

        int const spot = LdwAdherentSpot(add);
        Player* holder = spot >= 0 ? SlotHolder(bot, state.spotKick, static_cast<uint8>(spot + 1)) : nullptr;
        auto pick = std::find(free.begin(), free.end(), holder);
        if (pick == free.end() || !LdwReadyInterrupt(holder, add))
            pick = std::find_if(free.begin(), free.end(),
                                [add, barrier, &state](Player* member)
                                {
                                    return (barrier || !InRotation(state, member)) &&
                                           LdwReadyInterrupt(member, add) != nullptr;
                                });
        if (pick == free.end())
            continue;

        state.kickDuty[(*pick)->GetGUID()] = add->GetGUID();
        free.erase(pick);
    }
}

Creature* LdwBoltKickDuty(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const duty = state->kickDuty.find(bot->GetGUID());
    if (duty == state->kickDuty.end())
        return nullptr;

    Creature* add = ObjectAccessor::GetCreature(*bot, duty->second);
    return CastingKickableBolt(add) && LdwReadyInterrupt(bot, add) ? add : nullptr;
}

Creature* LdwShroudKickDuty(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const duty = state->shroudKick.find(bot->GetGUID());
    if (duty == state->shroudKick.end())
        return nullptr;

    Creature* add = ObjectAccessor::GetCreature(*bot, duty->second);
    return add && add->IsAlive() ? add : nullptr;
}
}
