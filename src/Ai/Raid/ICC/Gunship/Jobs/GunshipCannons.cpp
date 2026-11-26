/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipCannons.h"

#include "GunshipJumps.h"
#include "GunshipState.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "Transport.h"
#include "Vehicle.h"

namespace IccGunship
{
namespace
{
constexpr float GSB_CANNON_RANGE = 150.0f;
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

    return GsbFreeCannon(botAI) != nullptr;
}

Creature* GsbFreeCannon(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbState const* state = StateOf(bot);
    if (!state)
        return nullptr;

    Creature* best = nullptr;
    for (ObjectGuid const& guid : state->cannons)
    {
        Creature* cannon = AliveCreature(bot, guid);
        if (!cannon || !cannon->IsFriendlyTo(bot) || cannon->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) ||
            cannon->HasAura(SPELL_BELOW_ZERO) || !cannon->GetVehicleKit() ||
            !cannon->GetVehicleKit()->GetAvailableSeatCount())
            continue;

        if (!best || bot->GetExactDist(cannon) < bot->GetExactDist(best))
            best = cannon;
    }

    return best;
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
