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
constexpr float SPOT_MOVED = 0.1f;

Position const& StandSpot(uint8 id)
{
    if (id >= 1 && id <= DBS_SLOT_COUNT)
        return ICC_DBS_SLOTS[id - 1];

    if (id >= DBS_STAND_TANK && id < DBS_STAND_TANK + DBS_TANK_SPOTS)
        return ICC_DBS_TANK_SPOTS[id - DBS_STAND_TANK];

    return ICC_DBS_STACK_SPOT;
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

    StandKind kind = StandKind::Own;
    Position spot = StandSpot(held->second);
    auto const kite = state.kite.find(bot->GetGUID());
    auto const trap = state.trap.find(bot->GetGUID());
    if (kite != state.kite.end() && kite->second >= 1 && kite->second <= DBS_SLOT_COUNT)
    {
        kind = StandKind::Kite;
        spot = ICC_DBS_SLOTS[kite->second - 1];
    }
    else if (trap != state.trap.end() && trap->second >= 1 && trap->second <= DBS_TRAP_SIDES)
    {
        kind = StandKind::Trap;
        spot = ICC_DBS_TRAP_STANDS[state.trapVariant][trap->second - 1];
    }

    if (!stand.held || stand.id != held->second || stand.kind != kind || stand.spot.GetExactDist2d(spot) > SPOT_MOVED)
    {
        stand.id = held->second;
        stand.kind = kind;
        stand.spot = spot;
        stand.held = true;
        stand.parked = false;
    }

    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= DBS_STAND_UNPARK : distance <= DBS_STAND_PARK;
}

Stand const* GetDbsHeldStand(PlayerbotAI* botAI)
{
    DbsState const* state = StandState(botAI);
    if (!state)
        return nullptr;

    auto const itr = state->stands.find(botAI->GetBot()->GetGUID());
    return itr != state->stands.end() && itr->second.held ? &itr->second : nullptr;
}

bool IsDbsHoldingStand(PlayerbotAI* botAI) { return GetDbsHeldStand(botAI) != nullptr; }

bool IsDbsHoldingSpreadStand(PlayerbotAI* botAI)
{
    Stand const* stand = GetDbsHeldStand(botAI);
    return stand && stand->id <= DBS_STAND_STACK;
}

bool IsDbsHoldingTankStand(PlayerbotAI* botAI)
{
    Stand const* stand = GetDbsHeldStand(botAI);
    return stand && stand->id >= DBS_STAND_TANK;
}

bool GetDbsStandWalk(PlayerbotAI* botAI, Position& spot)
{
    Stand const* stand = GetDbsHeldStand(botAI);
    if (!stand || stand->parked)
        return false;

    spot = stand->spot;
    return true;
}
}
