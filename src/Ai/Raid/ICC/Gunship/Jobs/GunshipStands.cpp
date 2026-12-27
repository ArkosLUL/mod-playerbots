/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipStands.h"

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
        case GsbStandKind::Hold:
            return "hold";
        case GsbStandKind::Cannon:
            return "cannon";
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

bool EdgeSpot(GsbState const& state, Player* bot, Position& spot)
{
    auto const slot = state.edgeSlot.find(bot->GetGUID());
    if (slot == state.edgeSlot.end() || state.edgeSlots.empty())
        return false;

    spot = state.edgeSlots[slot->second % state.edgeSlots.size()];
    return true;
}

bool InReach(PlayerbotAI* botAI, GsbState const& state, GsbSide const& side)
{
    Player* bot = botAI->GetBot();
    bool const heals = IsHealPlayer(bot);
    float const range = botAI->GetRange(heals ? "heal" : "spell");
    for (ObjectGuid const& guid : state.boarders)
    {
        Creature* boarder = AliveCreature(bot, guid);
        if (boarder && GsbDeckOf(side, boarder) == GsbDeck::Home && !bot->IsWithinCombatRange(boarder, range))
            return false;
    }

    if (heals)
    {
        for (auto const& [guid, duty] : state.duty)
        {
            Player* tank = duty == GsbDuty::HomeTank ? ObjectAccessor::GetPlayer(*bot, guid) : nullptr;
            if (tank && tank->IsAlive() && !bot->IsWithinCombatRange(tank, range))
                return false;
        }

        return true;
    }

    bool anyGunner = false;
    for (ObjectGuid const& guid : state.gunners)
        if (Creature* gunner = AliveCreature(bot, guid))
        {
            anyGunner = true;
            if (bot->IsWithinCombatRange(gunner, range))
                return true;
        }

    return !anyGunner;
}

bool MageInReach(PlayerbotAI* botAI, GsbState const& state)
{
    Player* bot = botAI->GetBot();
    Creature* mage = AliveCreature(bot, state.mage);
    return !state.frozen || !mage || bot->IsWithinCombatRange(mage, botAI->GetRange("spell"));
}

GsbStandKind DeckStand(PlayerbotAI* botAI, GsbState const& state, GsbSide const& side, Position& spot)
{
    Player* bot = botAI->GetBot();
    bool const hasSlot = EdgeSpot(state, bot, spot);
    if (state.placed.count(bot->GetGUID()) &&
        (!hasSlot || bot->GetExactDist2d(spot) <= GSB_STAND_UNPARK || InReach(botAI, state, side)))
    {
        spot = bot->GetPosition();
        return GsbStandKind::Hold;
    }

    return hasSlot ? GsbStandKind::Edge : GsbStandKind::None;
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
            return GsbShipSpot(Ship(bot, state.enemyShip), side.tankSpot, spot) ? GsbStandKind::Tank
                                                                                 : GsbStandKind::None;

        if (duty == GsbDuty::BoardHeal && board == GsbBoard::Go)
        {
            spot = side.landing;
            return GsbStandKind::Landing;
        }

        if (board == GsbBoard::Go && IsRangedDpsPlayer(bot) && MageInReach(botAI, state))
        {
            spot = bot->GetPosition();
            return GsbStandKind::Hold;
        }

        return GsbStandKind::None;
    }

    if (deck != GsbDeck::Home || board == GsbBoard::Go)
        return GsbStandKind::None;

    if (GsbNeedsRocketPack(bot))
        return GsbStandKind::None;

    if (board == GsbBoard::Wait)
        return GsbLaunchSpot(botAI, state, side, spot) ? GsbStandKind::Launch : GsbStandKind::None;

    bool const boardersHere = AnyBoarderOnHomeDeck(state, side, bot);
    switch (duty)
    {
        case GsbDuty::BoardTank:
            return !boardersHere && GsbLaunchSpot(botAI, state, side, spot) ? GsbStandKind::Launch
                                                                            : GsbStandKind::None;
        case GsbDuty::HomeTank:
            return !boardersHere && GsbShipSpot(Ship(bot, state.homeShip), side.portalExit, spot)
                       ? GsbStandKind::Exit
                       : GsbStandKind::None;
        case GsbDuty::HomeHeal:
        case GsbDuty::BoardHeal:
        case GsbDuty::HomeRanged:
            return DeckStand(botAI, state, side, spot);
        case GsbDuty::Cannon:
            if (bot->GetVehicle() || !IsRangedDpsPlayer(bot) || GsbWantsCannon(botAI))
                return GsbStandKind::None;
            if (Creature* cannon = GsbOwnCannon(state, bot))
            {
                bool const beside = bot->GetExactDist2d(cannon) <= GSB_SEAT_STAND;
                spot = beside ? bot->GetPosition() : GsbBesideCannon(bot, cannon);
                return beside ? GsbStandKind::Hold : GsbStandKind::Cannon;
            }
            return DeckStand(botAI, state, side, spot);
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

    if (kind == GsbStandKind::Hold)
    {
        stand = GsbStand{spot, kind, true};
        RaidObs::NoteDerived(bot, "gsb.stand", StandName(kind));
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
    if (kind == GsbStandKind::Edge && stand.parked)
        state.placed.insert(bot->GetGUID());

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
    if (!stand || stand->parked)
        return false;

    bool const passing = stand->kind == GsbStandKind::Launch;
    if (!botAI->GetBot()->isMoving() &&
        (passing ? SpotUnderRocket(botAI, stand->spot) : SpotCovered(botAI, stand->spot)))
        return false;

    spot = stand->spot;
    return true;
}
}
