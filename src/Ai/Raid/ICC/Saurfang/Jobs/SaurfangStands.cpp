/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangStands.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "SaurfangState.h"

namespace IccSaurfang
{
namespace
{
Position const& StandSpot(uint8 id)
{
    if (id >= 1 && id <= DBS_SLOT_COUNT)
        return ICC_DBS_SLOTS[id - 1];

    if (id >= DBS_STAND_TANK && id < DBS_STAND_TANK + DBS_TANK_SPOTS)
        return ICC_DBS_TANK_SPOTS[id - DBS_STAND_TANK];

    return ICC_DBS_STACK_SPOT;
}

Stand const* HeldStand(PlayerbotAI* botAI)
{
    DbsState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const itr = state->stands.find(botAI->GetBot()->GetGUID());
    return itr != state->stands.end() && itr->second.held ? &itr->second : nullptr;
}
}

void UpdateStand(DbsState& state, Player* bot)
{
    Stand& stand = state.stands[bot->GetGUID()];
    auto const held = state.slot.find(bot->GetGUID());
    if (!bot->IsAlive() || held == state.slot.end())
    {
        stand.held = false;
        return;
    }

    if (!stand.held || stand.id != held->second)
    {
        stand.id = held->second;
        stand.spot = StandSpot(stand.id);
        stand.held = true;
        stand.parked = false;
    }

    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= DBS_STAND_UNPARK : distance <= DBS_STAND_PARK;
}

bool IsDbsHoldingStand(PlayerbotAI* botAI) { return HeldStand(botAI) != nullptr; }

bool IsDbsHoldingSpreadStand(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && stand->id <= DBS_STAND_STACK;
}

bool IsDbsHoldingTankStand(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && stand->id >= DBS_STAND_TANK;
}

bool GetDbsStandWalk(PlayerbotAI* botAI, Position& spot)
{
    Stand const* stand = HeldStand(botAI);
    if (!stand || stand->parked)
        return false;

    spot = stand->spot;
    return true;
}
}
