/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipCannons.h"
#include "GunshipHazards.h"
#include "GunshipJumps.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "Timer.h"
#include "Transport.h"
#include "Vehicle.h"
#include <cmath>
#include <vector>

namespace IccGunship
{
namespace
{
constexpr float GSB_CANNON_RANGE = 150.0f;
constexpr float GSB_BESIDE_CANNON = 4.0f;
constexpr float GSB_SEAT_RUSH_REACH = 10.0f;
constexpr float GSB_SEAT_RUSH_MAGE_PCT = 20.0f;
constexpr uint32 GSB_SEAT_RUSH_MS = 4000;
constexpr float GSB_SAME_ROCKET = 0.5f;

bool CanSit(Player* bot, Creature* cannon)
{
    return cannon && cannon->IsFriendlyTo(bot) && !cannon->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) &&
           !cannon->HasAura(SPELL_BELOW_ZERO) && cannon->GetVehicleKit() &&
           cannon->GetVehicleKit()->GetAvailableSeatCount();
}

bool SeatRushOpen(GsbState const& state, Player* bot, uint32 now)
{
    if (!state.frozen)
        return state.thawed && !state.boarding && getMSTimeDiff(state.releasedMs, now) <= GSB_SEAT_RUSH_MS;

    Creature* mage = AliveCreature(bot, state.mage);
    return mage && mage->GetHealthPct() <= GSB_SEAT_RUSH_MAGE_PCT;
}
}

bool GsbWantsCannon(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    GsbState const* state = StateOf(bot);
    if (!side || !state || !bot->IsAlive() || bot->GetVehicle() || DutyIn(*state, bot) != GsbDuty::Cannon ||
        state->frozen)
        return false;

    bool const live = GsbLive(botAI);
    bool const onHome = live ? GsbDeckOf(*side, bot) == GsbDeck::Home
                             : bot->GetTransport() && bot->GetTransport()->GetGUID() == state->homeShip;
    if (!onHome)
        return false;

    if (!GsbHasRocketPack(bot) && (!live || !IsRangedDpsPlayer(bot)))
        return false;

    return CanSit(bot, GsbOwnCannon(*state, bot));
}

Creature* GsbOwnCannon(GsbState const& state, Player* bot)
{
    auto const found = state.seat.find(bot->GetGUID());
    return found != state.seat.end() ? AliveCreature(bot, found->second) : nullptr;
}

Position GsbBesideCannon(Player* bot, Creature* cannon)
{
    float const angle = cannon->GetAngle(bot);
    return Position(cannon->GetPositionX() + GSB_BESIDE_CANNON * std::cos(angle),
                    cannon->GetPositionY() + GSB_BESIDE_CANNON * std::sin(angle), cannon->GetPositionZ());
}

bool GsbSeatFirst(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbState const* state = StateOf(bot);
    if (!state || bot->GetVehicle() || DutyIn(*state, bot) != GsbDuty::Cannon)
        return false;

    auto const found = state->seatRush.find(bot->GetGUID());
    return found != state->seatRush.end() && found->second.on;
}

void UpdateSeatRush(PlayerbotAI* botAI, GsbState& state, GsbSide const& side, uint32 now)
{
    Player* bot = botAI->GetBot();
    if (DutyIn(state, bot) != GsbDuty::Cannon)
        return;

    GsbSeatRush& rush = state.seatRush[bot->GetGUID()];
    rush.on = false;
    Creature* cannon = GsbOwnCannon(state, bot);
    if (!cannon || bot->GetVehicle() || !SeatRushOpen(state, bot, now) || GsbDeckOf(side, bot) != GsbDeck::Home ||
        bot->GetExactDist2d(cannon) > GSB_SEAT_RUSH_REACH)
        return;

    std::vector<EncounterHelpers::HazardCircle> covering;
    for (EncounterHelpers::HazardCircle const& circle : GsbHazards(botAI, false))
    {
        float const reach = circle.second + GSB_DODGE_TRIGGER_MARGIN;
        if (bot->GetExactDist2d(circle.first) < reach || cannon->GetExactDist2d(circle.first) < reach)
            covering.push_back(circle);
    }

    if (covering.empty())
    {
        rush.on = true;
        return;
    }

    Position const& rocket = covering.front().first;
    if (covering.size() > 1 || (rush.rocketTaken && rush.rocket.GetExactDist2d(rocket) > GSB_SAME_ROCKET))
        return;

    rush.rocketTaken = true;
    rush.rocket = rocket;
    rush.on = true;
}

Unit* GsbCannonTarget(PlayerbotAI* botAI, Unit* cannon)
{
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    GsbState const* state = StateOf(bot);
    if (!side || !state || !cannon)
        return nullptr;

    if (cannon->HasAura(SPELL_GSB_OVERHEAT))
    {
        RaidObs::NoteDerived(bot, "gsb.cannon", "overheat");
        return nullptr;
    }

    auto const nearest = [bot, cannon, side](std::vector<ObjectGuid> const& guids) -> Unit*
    {
        Unit* best = nullptr;
        for (ObjectGuid const& guid : guids)
        {
            Creature* unit = AliveCreature(bot, guid);
            if (!unit || !unit->IsHostileTo(bot) || GsbDeckOf(*side, unit) != GsbDeck::Enemy ||
                cannon->GetExactDist(unit) > GSB_CANNON_RANGE)
                continue;

            if (!best || cannon->GetExactDist(unit) < cannon->GetExactDist(best))
                best = unit;
        }

        return best;
    };

    char const* aim = "none";
    Unit* pick = nearest(state->mortars);
    if (pick)
        aim = "mortar";
    else if ((pick = nearest(state->gunners)))
        aim = "gunner";
    else if ((pick = nearest({state->captain})))
        aim = "other";

    RaidObs::NoteDerived(bot, "gsb.cannon", aim);
    return pick;
}
}
