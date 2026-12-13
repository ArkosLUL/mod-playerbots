/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutState.h"

#include <algorithm>
#include <iterator>
#include <unordered_map>
#include <vector>

#include "AiFactory.h"
#include "Creature.h"
#include "FestergutDefensives.h"
#include "FestergutGoo.h"
#include "FestergutSpores.h"
#include "FestergutStands.h"
#include "FestergutStateWrite.h"
#include "FestergutTanks.h"
#include "GenericBuffUtils.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCSharedHelpers.h"
#include "ICCScripts.h"
#include "PaladinBlessingAction.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "RitualOfSoulsValues.h"
#include "Timer.h"

namespace IccFestergut
{
namespace
{
constexpr uint32 ROSTER_REFRESH_MS = 1000;
constexpr uint32 DEAL_REFRESH_MS = 200;
constexpr uint32 FG_RITUAL_WAIT_MS = 10000;
constexpr size_t VILE_GAS_MIN_TARGETS_10 = 3;
constexpr size_t VILE_GAS_MIN_TARGETS_25 = 8;
constexpr uint8 OPENING_WAIT_DEAD = 1;
constexpr uint8 OPENING_WAIT_LOGIN = 2;
constexpr uint8 OPENING_WAIT_BLESSING = 3;
constexpr uint8 OPENING_WAIT_RITUAL = 4;
constexpr uint8 OPENING_WAIT_UNRUN = 5;

constexpr uint8 HEALER_SLOTS_10[] = {1, 2, 3, 8, 9, 10};
constexpr uint8 HEALER_SLOTS_25[] = {4, 5, 6, 2, 7, 3, 1, 8, 9, 10};
constexpr uint8 RANGED_SLOTS[] = {11, 12, 13, 14, 15, 16, 17, 18, 9, 10, 8, 4, 5, 6, 7, 2, 3, 1};
constexpr uint8 FILL_SLOTS[] = {2, 3, 1, 4, 5, 6, 7, 9, 10, 8, 11, 12, 13, 14, 15, 16, 17, 18};

uint8 StandStillRank(Player* healer)
{
    switch (healer->getClass())
    {
        case CLASS_PALADIN:
            return 0;
        case CLASS_PRIEST:
            return AiFactory::GetPlayerSpecTab(healer) == PRIEST_TAB_HOLY ? 1 : 3;
        case CLASS_SHAMAN:
            return 2;
        default:
            return 4;
    }
}

void SeatThirdTank(std::unordered_map<ObjectGuid, uint8>& wanted, std::vector<Player*> const& tanks, Creature* boss)
{
    Unit* victim = boss->GetVictim();
    bool const tankHolds = victim && std::find(tanks.begin(), tanks.end(), victim) != tanks.end();
    auto const held = tankHolds ? wanted.find(victim->GetGUID()) : wanted.end();
    if (held == wanted.end() || held->second != FG_STAND_LEG)
        return;

    uint32 const bloat = BloatId(boss);
    Player* relieved = nullptr;
    uint32 relievedStacks = 0;
    for (Player* tank : tanks)
    {
        auto const stand = wanted.find(tank->GetGUID());
        if (stand == wanted.end() || stand->second < FG_STAND_TANK)
            continue;

        uint32 const stacks = Stacks(tank, bloat);
        if (!relieved || stacks > relievedStacks || (stacks == relievedStacks && tank->GetGUID() < relieved->GetGUID()))
        {
            relieved = tank;
            relievedStacks = stacks;
        }
    }

    if (relieved)
        std::swap(held->second, wanted[relieved->GetGUID()]);
}

void RefreshRoster(FgState& state, Player* bot, Creature* boss, uint32 now)
{
    if (state.rosterBuilt && getMSTimeDiff(state.rosterMs, now) < ROSTER_REFRESH_MS)
        return;

    state.rosterBuilt = true;
    state.rosterMs = now;

    std::vector<Player*> tanks;
    std::vector<Player*> healers;
    std::vector<Player*> ranged;
    std::vector<Player*> melee;
    size_t playersOut = 0;
    for (Player* member : MembersOnMap(bot))
    {
        if (!IsDutyBot(member))
        {
            if (!IsTankPlayer(member) && (PlayerbotAI::IsHeal(member) || PlayerbotAI::IsRanged(member)))
                ++playersOut;

            continue;
        }

        if (IsTankPlayer(member))
            tanks.push_back(member);
        else if (PlayerbotAI::IsHeal(member))
            healers.push_back(member);
        else if (PlayerbotAI::IsRanged(member))
            ranged.push_back(member);
        else
            melee.push_back(member);
    }

    std::sort(healers.begin(), healers.end(),
              [](Player* a, Player* b)
              {
                  uint8 const rankA = StandStillRank(a);
                  uint8 const rankB = StandStillRank(b);
                  return rankA != rankB ? rankA < rankB : a->GetGUID() < b->GetGUID();
              });
    std::sort(ranged.begin(), ranged.end(), IccGuidLess());
    std::sort(melee.begin(), melee.end(), IccGuidLess());
    std::sort(tanks.begin(), tanks.end(),
              [](Player* a, Player* b)
              {
                  bool const mainA = PlayerbotAI::IsMainTank(a);
                  bool const mainB = PlayerbotAI::IsMainTank(b);
                  return mainA != mainB ? mainA : a->GetGUID() < b->GetGUID();
              });

    std::unordered_map<ObjectGuid, uint8> wanted;
    for (size_t i = 0; i < tanks.size(); ++i)
        wanted[tanks[i]->GetGUID()] = i < FG_TANK_SPOTS ? static_cast<uint8>(FG_STAND_TANK + i) : FG_STAND_LEG;
    for (Player* member : melee)
        wanted[member->GetGUID()] = FG_STAND_LEG;
    SeatThirdTank(wanted, tanks, boss);

    bool taken[FG_SLOT_COUNT + 1] = {};
    auto const keep = [&](Player* member)
    {
        auto const held = state.slot.find(member->GetGUID());
        if (held == state.slot.end())
            return false;

        uint8 const id = held->second;
        if (id < 1 || id > FG_SLOT_COUNT || taken[id])
            return false;

        taken[id] = true;
        wanted[member->GetGUID()] = id;
        return true;
    };
    auto const take = [&](uint8 const* order, size_t count, Player* member)
    {
        for (size_t i = 0; i < count; ++i)
        {
            if (taken[order[i]])
                continue;

            taken[order[i]] = true;
            wanted[member->GetGUID()] = order[i];
            return true;
        }

        return false;
    };

    std::vector<Player*> openHealers;
    std::vector<Player*> openRanged;
    for (Player* member : healers)
        if (!keep(member))
            openHealers.push_back(member);
    for (Player* member : ranged)
        if (!keep(member))
            openRanged.push_back(member);

    bool const raid25 = IsRaid25Man(bot);
    uint8 const* healerSlots = raid25 ? HEALER_SLOTS_25 : HEALER_SLOTS_10;
    size_t const healerSlotCount = raid25 ? std::size(HEALER_SLOTS_25) : std::size(HEALER_SLOTS_10);
    std::vector<Player*> spareHealers;
    for (Player* member : openHealers)
        if (!take(healerSlots, healerSlotCount, member))
            spareHealers.push_back(member);
    for (Player* member : openRanged)
        take(RANGED_SLOTS, std::size(RANGED_SLOTS), member);
    for (Player* member : spareHealers)
        take(RANGED_SLOTS, std::size(RANGED_SLOTS), member);

    size_t slotted = playersOut;
    for (uint8 id = 1; id <= FG_SLOT_COUNT; ++id)
        slotted += taken[id] ? 1 : 0;
    size_t const needed = raid25 ? VILE_GAS_MIN_TARGETS_25 : VILE_GAS_MIN_TARGETS_10;
    if (slotted < needed)
    {
        size_t fill = needed - slotted;
        for (Player* member : melee)
            if (fill && keep(member))
                --fill;
        for (Player* member : melee)
        {
            auto const held = wanted.find(member->GetGUID());
            if (fill && held != wanted.end() && held->second == FG_STAND_LEG &&
                take(FILL_SLOTS, std::size(FILL_SLOTS), member))
                --fill;
        }
    }

    std::vector<ObjectGuid> departed;
    for (auto const& [guid, id] : state.slot.Raw())
        if (!wanted.count(guid))
            departed.push_back(guid);
    for (ObjectGuid const& guid : departed)
        state.slot.erase(guid);
    for (auto const& [guid, id] : wanted)
        state.slot.Set(guid, id);
}

bool IccFestergutSporeCycle(Player* bot)
{
    bool const spores = IccAnyGroupMemberHasAura(bot, SPELL_GAS_SPORE);
    NoteDerived(bot, "fg.phase", spores ? "spore" : "normal");
    return spores;
}

bool RitualPortalUp(Player* member)
{
    return member->getClass() == CLASS_WARLOCK &&
           (member->GetGameObject(SPELL_RITUAL_OF_SOULS_R2) || member->GetGameObject(SPELL_RITUAL_OF_SOULS_R1));
}

void UpdateOpeningReady(FgState& state, Player* bot, uint32 now)
{
    if (state.openingReady || (state.openingRan && getMSTimeDiff(state.openingMs, now) < ROSTER_REFRESH_MS))
        return;

    state.openingRan = true;
    state.openingMs = now;
    std::vector<Player*> members;
    if (Group* group = bot->GetGroup())
    {
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
            if (IccSameInstance(bot, ref->GetSource()))
                members.push_back(ref->GetSource());
    }
    else
        members.push_back(bot);

    for (Player* member : members)
    {
        uint8 const wait = !member->IsAlive()                                ? OPENING_WAIT_DEAD
                           : ai::buff::IsWithinPostLoginBuffGrace(member) ? OPENING_WAIT_LOGIN
                                                                           : 0;
        if (wait)
        {
            state.openingWait = wait;
            return;
        }

        PlayerbotAI* memberAI = member->getClass() == CLASS_PALADIN ? GET_PLAYERBOT_AI(member) : nullptr;
        if (memberAI && ai::blessing::PaladinBlessingPlanner(memberAI).Plan().spellId)
        {
            state.openingWait = OPENING_WAIT_BLESSING;
            return;
        }
    }

    if (std::any_of(members.begin(), members.end(), RitualPortalUp))
    {
        if (!state.ritualRan)
        {
            state.ritualRan = true;
            state.ritualMs = now;
        }

        if (getMSTimeDiff(state.ritualMs, now) < FG_RITUAL_WAIT_MS)
        {
            state.openingWait = OPENING_WAIT_RITUAL;
            return;
        }
    }

    state.openingLastWait = state.openingWait.Get();
    state.openingReadyMs = now;
    state.openingWait = 0;
    state.openingReady = true;
}

void UpdatePetHold(FgState& state, Player* bot, Creature* boss, uint32 now)
{
    if (!state.fightRan)
    {
        state.fightRan = true;
        state.fightMs = now;
    }

    if (state.petsFree.Get())
        return;

    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    bool const tank = holder && IsTankPlayer(holder) && holder->IsInSameRaidWith(bot);
    if (tank && !state.tankHeld)
        state.tankSinceMs = now;

    state.tankHeld = tank;
    if ((tank && getMSTimeDiff(state.tankSinceMs, now) >= FG_PET_HOLD_DWELL_MS) ||
        getMSTimeDiff(state.fightMs, now) >= FG_PET_HOLD_CAP_MS)
        state.petsFree = 1;
}

void UpdateGasDue(FgState& state, uint32 now)
{
    if (state.burstDue)
    {
        state.lastBurstMs = state.burstMs;
        state.burstSeen = true;
    }

    int32 const since = static_cast<int32>(now - state.lastBurstMs);
    bool const cast = !state.gasPending.IsEmpty() && static_cast<int32>(state.gasPendingMs - state.lastBurstMs) >= 0;
    bool const due = state.burstSeen && !state.burstDue && !cast &&
                     since >= FG_VILE_GAS_AFTER_BURST_MS - FG_VILE_GAS_LEAD_MS &&
                     since <= FG_VILE_GAS_AFTER_BURST_MS + FG_VILE_GAS_LATE_MS;
    state.gasDue = due ? 1 : 0;
}

void TickFgOpening(PlayerbotAI* botAI, Player* bot)
{
    Creature* boss = GetFgIdleBoss(botAI);
    if (!boss)
        return;

    FgState& state = fgStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    RefreshRoster(state, bot, boss, now);
    UpdateOpeningReady(state, bot, now);
    UpdateOpeningStand(state, botAI, boss);
}
}

void TickFgEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    Creature* boss = GetFgBoss(botAI);
    if (!boss)
    {
        TickFgOpening(botAI, bot);
        return;
    }

    IccFestergutSporeCycle(bot);

    FgState& state = fgStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    state.openingWait = state.openingRan ? state.openingWait.Get() : OPENING_WAIT_UNRUN;
    UpdatePetHold(state, bot, boss, now);
    state.openingLead = state.openingReady ? getMSTimeDiff(state.openingReadyMs, state.fightMs) : 0;
    state.openingHeld = state.openingLastWait;
    UpdateBlight(state, boss);
    RefreshRoster(state, bot, boss, now);

    if (!state.dealRan || getMSTimeDiff(state.dealMs, now) >= DEAL_REFRESH_MS)
    {
        state.dealRan = true;
        state.dealMs = now;
        state.split = IsRaid25Man(bot);
        std::vector<Player*> const members = MembersOnMap(bot);
        int32 const burstLeft = SporeLeftMs(members, true);
        state.burstDue = burstLeft >= 0;
        state.burstMs = now + static_cast<uint32>(std::max(burstLeft, 0));
        UpdateGasDue(state, now);
        std::vector<Position> const impacts = LiveGoo(bot->GetInstanceId(), burstLeft);
        UpdateFlips(state, impacts, SporeLeftMs(members));
        UpdateDeal(state, boss, members);
        UpdateShifts(state, bot, boss, impacts);
        UpdateDrag(state, boss);
        UpdateGasClouds(state, boss, members);
        UpdateExternal(state, boss, members);
    }

    UpdateBrake(bot, boss, state);
    CallHumanTank(state, bot, boss, now);
    UpdateStand(state, bot, boss);

    std::vector<Position> impacts;
    if (GetFgGoo(botAI, impacts) && !IsFgInGoo(botAI))
        NoteDerived(bot, "fg.goo", "out");
}

void ResetFgEncounter(PlayerbotAI* botAI) { fgStates.Reset(botAI->GetBot()->GetInstanceId()); }

void NoteFgVileGasCast(uint32 instanceId, Unit* target)
{
    FgState* state = fgStates.Find(instanceId);
    if (!state)
        return;

    state->gasPending = target->GetGUID();
    state->gasPendingAt = target->GetPosition();
    state->gasPendingMs = getMSTime();
}
}
