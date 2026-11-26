/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipStands.h"

#include <algorithm>
#include <cmath>

#include "GunshipBoarding.h"
#include "GunshipCannons.h"
#include "GunshipHazards.h"
#include "GunshipJumps.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Transport.h"

namespace IccGunship
{
namespace
{
char const* StandName(GsbStandKind kind)
{
    switch (kind)
    {
        case GsbStandKind::Tank:
            return "tank";
        case GsbStandKind::Landing:
            return "landing";
        case GsbStandKind::Launch:
            return "launch";
        case GsbStandKind::Exit:
            return "exit";
        case GsbStandKind::Edge:
            return "edge";
        default:
            return "none";
    }
}

bool AnyBoarderOnHomeDeck(GsbState const& state, GsbSide const& side, Player* bot)
{
    for (ObjectGuid const& guid : state.boarders)
        if (Creature* boarder = AliveCreature(bot, guid))
            if (GsbDeckOf(side, boarder) == GsbDeck::Home)
                return true;

    return false;
}

Position TankSpot(GsbSide const& side)
{
    float const dx = side.mageArea.GetPositionX() - side.landing.GetPositionX();
    float const dy = side.mageArea.GetPositionY() - side.landing.GetPositionY();
    float const length = std::max(0.1f, std::sqrt(dx * dx + dy * dy));
    return Position(side.landing.GetPositionX() + dx / length * GSB_TANK_SPOT_DEPTH,
                    side.landing.GetPositionY() + dy / length * GSB_TANK_SPOT_DEPTH,
                    side.landing.GetPositionZ());
}

bool ExitSpot(GsbState const& state, GsbSide const& side, Player* bot, Position& spot)
{
    Transport* home = Ship(bot, state.homeShip);
    if (!home)
        return false;

    float x = side.portalExit.GetPositionX();
    float y = side.portalExit.GetPositionY();
    float z = side.portalExit.GetPositionZ();
    home->CalculatePassengerPosition(x, y, z);
    spot = Position(x, y, z);
    return true;
}

bool EdgeSpot(GsbState const& state, Player* bot, Position& spot)
{
    auto const slot = state.edgeSlot.find(bot->GetGUID());
    if (slot == state.edgeSlot.end() || state.edgeSlots.empty())
        return false;

    spot = state.edgeSlots[slot->second % state.edgeSlots.size()];
    return true;
}

GsbStandKind DesiredStand(PlayerbotAI* botAI, GsbState const& state, GsbSide const& side, Position& spot)
{
    Player* bot = botAI->GetBot();
    GsbDeck const deck = GsbDeckOf(side, bot);
    GsbDuty const duty = DutyIn(state, bot);
    GsbBoard const board = DeriveBoard(state, side, bot);
    if (deck == GsbDeck::Enemy)
    {
        if (duty == GsbDuty::BoardTank)
        {
            spot = TankSpot(side);
            return GsbStandKind::Tank;
        }

        if (duty == GsbDuty::BoardHeal && board == GsbBoard::Go)
        {
            spot = side.landing;
            return GsbStandKind::Landing;
        }

        return GsbStandKind::None;
    }

    if (deck != GsbDeck::Home || board == GsbBoard::Go)
        return GsbStandKind::None;

    if (GsbNeedsRocketPack(bot))
        return GsbStandKind::None;

    if (board == GsbBoard::Wait)
    {
        spot = side.launch;
        return GsbStandKind::Launch;
    }

    bool const boardersHere = AnyBoarderOnHomeDeck(state, side, bot);
    switch (duty)
    {
        case GsbDuty::BoardTank:
            if (boardersHere)
                return GsbStandKind::None;
            spot = side.launch;
            return GsbStandKind::Launch;
        case GsbDuty::HomeTank:
            return !boardersHere && ExitSpot(state, side, bot, spot) ? GsbStandKind::Exit : GsbStandKind::None;
        case GsbDuty::HomeHeal:
        case GsbDuty::BoardHeal:
        case GsbDuty::HomeRanged:
            return EdgeSpot(state, bot, spot) ? GsbStandKind::Edge : GsbStandKind::None;
        case GsbDuty::Cannon:
            if (bot->GetVehicle() || !IsRangedDpsPlayer(bot) || GsbWantsCannon(botAI))
                return GsbStandKind::None;
            return EdgeSpot(state, bot, spot) ? GsbStandKind::Edge : GsbStandKind::None;
        default:
            return GsbStandKind::None;
    }
}

GsbStand const* HeldStand(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbState const* state = StateOf(bot);
    if (!state || !GsbLive(botAI))
        return nullptr;

    auto const found = state->stands.find(bot->GetGUID());
    return found != state->stands.end() && found->second.kind != GsbStandKind::None ? &found->second : nullptr;
}
}

void UpdateStand(PlayerbotAI* botAI, GsbState& state, GsbSide const& side)
{
    Player* bot = botAI->GetBot();
    GsbStand& stand = state.stands[bot->GetGUID()];
    Position spot;
    GsbStandKind const kind = bot->IsAlive() ? DesiredStand(botAI, state, side, spot) : GsbStandKind::None;
    if (kind == GsbStandKind::None)
    {
        stand.kind = GsbStandKind::None;
        RaidObs::NoteDerived(bot, "gsb.stand", "none");
        return;
    }

    if (stand.kind != kind || stand.spot.GetExactDist2d(spot) > GSB_STAND_PARK)
    {
        stand.spot = spot;
        stand.kind = kind;
        stand.parked = false;
    }

    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= GSB_STAND_UNPARK : distance <= GSB_STAND_PARK;
    RaidObs::NoteDerived(bot, "gsb.stand", StandName(kind));
}

bool GsbHoldsStand(PlayerbotAI* botAI) { return HeldStand(botAI) != nullptr; }

GsbStandKind GsbStandOf(PlayerbotAI* botAI, Position& spot)
{
    GsbStand const* stand = HeldStand(botAI);
    if (!stand)
        return GsbStandKind::None;

    spot = stand->spot;
    return stand->kind;
}

bool GsbStandWalk(PlayerbotAI* botAI, Position& spot)
{
    GsbStand const* stand = HeldStand(botAI);
    if (!stand || stand->parked || SpotCovered(botAI, stand->spot))
        return false;

    spot = stand->spot;
    return true;
}
}
