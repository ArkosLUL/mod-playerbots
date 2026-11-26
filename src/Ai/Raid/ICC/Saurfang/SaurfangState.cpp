/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangState.h"

#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"

namespace IccSaurfang
{
RaidInstanceState<DbsState> dbsStates;

DbsState* LiveState(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return bot && bot->GetInstanceId() && IsDbsLive(botAI) ? dbsStates.Find(bot->GetInstanceId()) : nullptr;
}

std::vector<Creature*> LiveBeasts(Player* bot, DbsState const& state)
{
    std::vector<Creature*> beasts;
    for (ObjectGuid const& guid : state.beasts)
    {
        Creature* beast = bot->GetMap()->GetCreature(guid);
        if (beast && beast->IsAlive() && beast->IsInCombat())
            beasts.push_back(beast);
    }

    return beasts;
}
}
