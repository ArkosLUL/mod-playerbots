/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrTargets.h"

#include <string>

#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "TwinValkyrDoor.h"
#include "TwinValkyrTanks.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCTwinValkyr
{
Unit* GetTwinDpsTarget(PlayerbotAI* botAI)
{
    if (!botAI)
        return nullptr;

    Player* bot = botAI->GetBot();
    size_t const tankCount = TwinTankGuids(bot).size();
    bool const melee = !PlayerbotAI::IsRanged(bot);
    auto const reachable = [&](Unit* twin)
    {
        return twin && (!melee || twin->GetExactDist2d(DoorOf(TwinColourOf(twin), tankCount)) <=
                                      TWIN_DOOR_MELEE_REACH);
    };

    Unit* target = nullptr;
    char const* rule = "none";
    Unit* skull = GetRaidHumanSkull(botAI, [](Unit* unit) { return TwinColourOf(unit) != TwinColour::None; });
    if (reachable(skull))
    {
        target = skull;
        rule = "skull";
    }

    Unit* pact = target ? nullptr : GetTwinCastingPact(botAI);
    Map* map = bot->GetMap();
    if (pact && TwinColourOf(pact) == TwinColour::Dark && !(map && map->IsHeroic()))
        pact = nullptr;

    if (reachable(pact))
    {
        target = pact;
        rule = "pact";
    }

    if (!target)
    {
        TwinColour const held = EssenceOf(bot);
        rule = ColourName(held);

        Unit* fjola = GetFjola(botAI);
        Unit* eydis = GetEydis(botAI);
        Unit* pick = nullptr;
        Unit* sister = nullptr;
        if (!fjola || !eydis)
        {
            pick = fjola ? fjola : eydis;
        }
        else if (tankCount == 1)
        {
            rule = "lone";
            pick = fjola;
        }
        else
        {
            pick = held == TwinColour::Light ? eydis : fjola;
            sister = pick == fjola ? eydis : fjola;
        }

        if (reachable(pick))
        {
            target = pick;
        }
        else if (reachable(sister))
        {
            target = sister;
            rule = "door";
        }
    }

    if (RaidObs::Active())
    {
        std::string const probe =
            target ? std::string(TwinColourOf(target) == TwinColour::Light ? "fjola" : "eydis") + ":" + rule : "none";
        RaidObs::NoteDerived(bot, "tv.target", probe);
    }

    return target;
}
}
