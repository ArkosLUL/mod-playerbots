/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSDOTS_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSDOTS_H

#include "ObjectGuid.h"

class PlayerbotAI;
class Unit;

namespace ToCFactionChampionsFight
{
bool FactionChampionsDotTarget(PlayerbotAI* botAI, Unit* unit);

bool FactionChampionsCarriesSpreadDot(Unit* unit);

bool FactionChampionsSwarmDue(PlayerbotAI* botAI);

void FactionChampionsDotExclusions(PlayerbotAI* botAI, GuidSet& exclusions, GuidVector const& candidates);
}

#endif
