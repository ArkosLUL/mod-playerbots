/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThorimOpening.h"

#include <algorithm>
#include <array>
#include <unordered_set>

#include "Group.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "ThorimBalcony.h"
#include "ThorimCamp.h"
#include "ThorimSquads.h"
#include "ThorimState.h"
#include "Timer.h"

namespace UldThorim
{
namespace
{
std::array<Position const*, ULDUAR_THORIM_OPENING_SLOTS> const openingSpots = {{
    &ULDUAR_THORIM_PHASE2_OPENING1_SPOT,
    &ULDUAR_THORIM_PHASE2_OPENING2_SPOT,
    &ULDUAR_THORIM_PHASE2_OPENING3_SPOT,
    &ULDUAR_THORIM_PHASE2_OPENING4_SPOT,
}};

std::array<Position const*, ULDUAR_THORIM_BALCONY_HOLD_SLOTS> const balconyHoldSpots = {{
    &ULDUAR_THORIM_BALCONY_HOLD1_SPOT,
    &ULDUAR_THORIM_BALCONY_HOLD2_SPOT,
    &ULDUAR_THORIM_BALCONY_HOLD3_SPOT,
    &ULDUAR_THORIM_BALCONY_HOLD4_SPOT,
    &ULDUAR_THORIM_BALCONY_HOLD5_SPOT,
    &ULDUAR_THORIM_BALCONY_HOLD6_SPOT,
}};

template <size_t N, typename TakesSlot>
void EnsureNearestSlot(Player* bot, RaidObs::ObsGuidMap<uint8>& slots, std::array<Position const*, N> const& spots,
                       TakesSlot const& takesSlot)
{
    Group* group = bot->GetGroup();
    if (!group)
    {
        slots[bot->GetGUID()] = 0;
        return;
    }

    uint32 const instanceId = bot->GetInstanceId();

    std::unordered_set<ObjectGuid> present;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (HoldsFormationSlot(member, instanceId) && takesSlot(member))
            present.insert(member->GetGUID());
    }

    for (auto itr = slots.begin(); itr != slots.end();)
        itr = present.count(itr->first) ? std::next(itr) : slots.erase(itr);

    if (slots.count(bot->GetGUID()))
        return;

    std::array<uint8, N> load = {};
    for (auto const& assignment : slots)
        if (assignment.second < N)
            ++load[assignment.second];

    uint8 chosen = 0;
    for (uint8 slot = 1; slot < N; ++slot)
    {
        bool const nearer = bot->GetExactDist2d(spots[slot]) < bot->GetExactDist2d(spots[chosen]);
        if (load[slot] < load[chosen] || (load[slot] == load[chosen] && nearer))
            chosen = slot;
    }

    slots[bot->GetGUID()] = chosen;
}

void EnsureOpeningSlot(Player* bot)
{
    ThorimEncounterState& state = ThorimStateFor(bot);
    EnsureNearestSlot(bot, state.openingSlots, openingSpots,
                      [&state](Player* member)
                      { return TakesRangedSpot(member) && SquadOf(state, member) != ThorimSquad::Gauntlet; });
}

void EnsureBalconyHoldSlot(Player* bot)
{
    ThorimEncounterState& state = ThorimStateFor(bot);
    EnsureNearestSlot(bot, state.balconyHoldSlots, balconyHoldSpots,
                      [&state](Player* member)
                      { return TakesRangedSpot(member) && SquadOf(state, member) == ThorimSquad::Gauntlet; });
}

bool SlotOf(RaidObs::ObsGuidMap<uint8> const& slots, Player* bot, uint8& slot)
{
    auto const itr = slots.find(bot->GetGUID());
    if (itr == slots.end())
        return false;

    slot = itr->second;
    return true;
}
}

bool ThorimPhase2ElapsedMs(PlayerbotAI* botAI, uint32& elapsedMs)
{
    if (!ThorimPhase2Active(botAI))
        return false;

    Unit* boss = GetThorim(botAI);
    if (!boss || !boss->IsInCombat())
        return false;

    ThorimEncounterState& state = ThorimStateFor(botAI->GetBot());
    if (!state.phase2StartMs.Get())
        state.phase2StartMs = std::max<uint32>(getMSTime(), 1);

    elapsedMs = GetMSTimeDiffToNow(state.phase2StartMs.Get());
    return true;
}

bool ThorimPhase2OpeningHold(PlayerbotAI* botAI, Player* bot, Position const& holdSpot)
{
    uint32 elapsed = 0;
    if (!bot || !ThorimPhase2ElapsedMs(botAI, elapsed))
        return false;

    ThorimEncounterState& state = ThorimStateFor(bot);
    if (state.openingReleased.count(bot->GetGUID()))
        return false;

    if (elapsed < ULDUAR_THORIM_OPENING_HOLD_MIN_MS)
        return true;

    Unit* boss = GetThorim(botAI);
    bool const atAnchor =
        boss && boss->GetExactDist2d(&ULDUAR_THORIM_PHASE2_TANK_SPOT) <= ULDUAR_THORIM_OPENING_SETTLED_RADIUS;

    if (elapsed < ULDUAR_THORIM_OPENING_HOLD_MAX_MS && !atAnchor && !ThorimCampSpotInLitCone(botAI, holdSpot))
        return true;

    state.openingReleased.insert(bot->GetGUID());
    return false;
}

bool ThorimBalconyHoldSpot(PlayerbotAI* botAI, Player* bot, Position& out)
{
    if (!botAI || !bot || !TakesRangedSpot(bot) || GetThorimSquad(botAI, bot) != ThorimSquad::Gauntlet)
        return false;

    uint32 elapsed = 0;
    if (!ThorimPhase2ElapsedMs(botAI, elapsed) || elapsed >= ULDUAR_THORIM_OPENING_HOLD_MAX_MS)
        return false;

    EnsureBalconyHoldSlot(bot);

    uint8 slot = 0;
    if (!SlotOf(ThorimStateFor(bot).balconyHoldSlots, bot, slot))
        return false;

    Position const& spot = *balconyHoldSpots[std::min<uint8>(slot, ULDUAR_THORIM_BALCONY_HOLD_SLOTS - 1)];
    if (!ThorimPhase2OpeningHold(botAI, bot, spot))
        return false;

    out = spot;
    return true;
}

bool ThorimOpeningSpot(PlayerbotAI* botAI, Player* bot, Position& out)
{
    if (ThorimEncounterState const* state = FindState(bot); !state || state->openingReleased.count(bot->GetGUID()))
        return false;

    uint32 elapsed = 0;
    if (!ThorimPhase2ElapsedMs(botAI, elapsed) || elapsed >= ULDUAR_THORIM_OPENING_HOLD_MAX_MS)
        return false;

    if (GetThorimSquad(botAI, bot) == ThorimSquad::Gauntlet)
        return false;

    EnsureOpeningSlot(bot);

    uint8 slot = 0;
    if (!SlotOf(ThorimStateFor(bot).openingSlots, bot, slot))
        return false;

    Position const& spot = *openingSpots[std::min<uint8>(slot, ULDUAR_THORIM_OPENING_SLOTS - 1)];
    if (!ThorimPhase2OpeningHold(botAI, bot, spot))
        return false;

    out = spot;
    return true;
}
}
