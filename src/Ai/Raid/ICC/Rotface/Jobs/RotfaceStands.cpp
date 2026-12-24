/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceStands.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RotfaceCarriers.h"
#include "RotfaceCures.h"
#include "RotfaceHazards.h"
#include "RotfaceKite.h"
#include "RotfacePlaces.h"

using namespace EncounterHelpers;

namespace IccRotface
{
namespace
{
constexpr float DPS_SPOT_LEAD_DEG = 30.0f;
constexpr float ROUTE_STEP_DEG = 15.0f;
constexpr float GAS_PICK_SLACK = 0.5f;

Position DpsKiterWait(RfState const& st)
{
    return RingPoint(RF_KITE_RADIUS, 45.0f + 90.0f * OozeQuadrant(st) + DPS_SPOT_LEAD_DEG);
}

Position TankSpot() { return RingPoint(RF_TANK_SPOT_DISTANCE, 0.0f); }

Position DragSpot(Creature* boss)
{
    float const dx = ICC_RF_CENTER.GetPositionX() - boss->GetPositionX();
    float const dy = ICC_RF_CENTER.GetPositionY() - boss->GetPositionY();
    float const len = std::sqrt(dx * dx + dy * dy);
    if (len < 0.1f)
        return TankSpot();

    return Position(ICC_RF_CENTER.GetPositionX() + dx / len * RF_DRAG_DISTANCE,
                    ICC_RF_CENTER.GetPositionY() + dy / len * RF_DRAG_DISTANCE, ICC_RF_CENTER.GetPositionZ());
}

bool CoveredByHazard(std::vector<Hazard> const& hazards, Position const& spot)
{
    return std::any_of(hazards.begin(), hazards.end(), [&spot](Hazard const& hazard)
                       { return hazard.at.GetExactDist2d(spot) < hazard.radius + DODGE_TRIGGER; });
}

bool RouteRoundGasPick(PlayerbotAI* botAI, RfState const& st, Creature* boss, Position const& stand,
                       std::vector<Hazard> const& hazards, Position& spot)
{
    Player* bot = botAI->GetBot();
    if (!KeepsOutOfVileGasPick(botAI, boss))
        return false;

    Position const from = bot->GetPosition();
    HazardCircle const pick = VileGasPickCircle(bot, boss);
    if (boss->GetExactDist2d(stand) < pick.second || !SegmentCrossesCircle(from, stand, pick))
        return false;

    float const fromDeg = BearingDeg(from);
    float delta = BearingDeg(stand) - fromDeg;
    if (delta > 180.0f)
        delta -= 360.0f;
    else if (delta <= -180.0f)
        delta += 360.0f;

    float const toDeg = fromDeg + delta;
    int32 const first = static_cast<int32>(std::floor(std::min(fromDeg, toDeg) / ROUTE_STEP_DEG)) + 1;
    int32 const last = static_cast<int32>(std::ceil(std::max(fromDeg, toDeg) / ROUTE_STEP_DEG)) - 1;
    for (int32 step = 0; step <= last - first; ++step)
    {
        int32 const index = delta > 0.0f ? last - step : first + step;
        Position const point = RingPoint(RF_PLACE_OUT, index * ROUTE_STEP_DEG);
        if (SegmentCrossesCircle(from, point, pick) || CoveredByHazard(hazards, point) ||
            !ClearOfSpray(st, boss, point.GetPositionX(), point.GetPositionY(), DODGE_TRIGGER))
            continue;

        spot = point;
        return true;
    }

    return false;
}
}

void UpdateStand(RfState& st, Player* bot, Creature* boss)
{
    Stand& stand = st.stands[bot->GetGUID()];
    StandKind kind = StandKind::None;
    Position spot;
    if (bot->IsAlive() && !IsCarrierBot(bot, st) && !st.cureWalk.count(bot->GetGUID()) &&
        !IsKiterFreeWalker(bot, st))
    {
        if (bot->GetGUID() == st.holder)
        {
            kind = StandKind::Tank;
            spot = st.dragging ? DragSpot(boss) : TankSpot();
        }
        else if (IsKiterBot(bot, st))
        {
            Creature* ooze = nullptr;
            KiteMode const mode = ModeOf(bot, st, ooze);
            if (mode == KiteMode::Spot)
            {
                kind = StandKind::OozeSpot;
                spot = IsTankPlayer(bot) ? OozeSpot(st) : DpsKiterWait(st);
            }
        }
        else
        {
            auto const held = st.places.find(bot->GetGUID());
            if (held != st.places.end())
            {
                kind = KeepsOuterPlace(st, bot) ? StandKind::Outer : StandKind::Inner;
                spot = held->second;
            }
        }
    }

    if (kind == StandKind::None)
    {
        stand.held = false;
        return;
    }

    if (!stand.held || stand.kind != kind || stand.spot.GetExactDist2d(spot) > 0.5f)
    {
        stand.kind = kind;
        stand.spot = spot;
        stand.held = true;
        stand.parked = false;
    }

    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= RF_STAND_UNPARK : distance <= RF_STAND_PARK;
}

Stand const* HeldStand(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    if (!st)
        return nullptr;

    auto const itr = st->stands.find(botAI->GetBot()->GetGUID());
    return itr != st->stands.end() && itr->second.held ? &itr->second : nullptr;
}

HazardCircle VileGasPickCircle(Player* bot, Creature* boss)
{
    return {boss->GetPosition(), std::min(VileGasKeep(bot, boss), boss->GetExactDist2d(bot) - GAS_PICK_SLACK)};
}

float VileGasKeepIn(Player* bot, Creature* boss)
{
    return VileGasPickRange(bot, boss) - RF_VILE_GAS_KEEP_IN_MARGIN;
}

bool KeepsOutOfVileGasPick(PlayerbotAI* botAI, Creature* boss)
{
    Player* bot = botAI->GetBot();
    Stand const* stand = HeldStand(botAI);
    return stand && stand->kind == StandKind::Outer && IcecrownHelpers::IsHeroic(bot) &&
           boss->GetExactDist2d(bot) >= VileGasKeep(bot, boss) - RF_VILE_GAS_PICK_MARGIN;
}

bool IsRfHoldingStand(PlayerbotAI* botAI) { return HeldStand(botAI) != nullptr; }

bool GetRfStandWalk(PlayerbotAI* botAI, Position& spot)
{
    Creature* boss = nullptr;
    RfState const* st = LiveState(botAI, &boss);
    Stand const* stand = st ? HeldStand(botAI) : nullptr;
    if (!stand || stand->parked)
        return false;

    if (!ClearOfSpray(*st, boss, stand->spot.GetPositionX(), stand->spot.GetPositionY(), DODGE_TRIGGER))
        return false;

    std::vector<Hazard> const& hazards = HazardsFor(botAI, *st);
    if (CoveredByHazard(hazards, stand->spot))
        return false;

    if (!RouteRoundGasPick(botAI, *st, boss, stand->spot, hazards, spot))
        spot = stand->spot;

    return true;
}

bool IsRfMovementOwned(PlayerbotAI* botAI)
{
    return IsRfHoldingStand(botAI) || IsRfKiteHeld(botAI) || IsRfCarrierHeld(botAI) || IsRfCureWalkHeld(botAI) ||
           IsRfFreerWalkHeld(botAI);
}
}
