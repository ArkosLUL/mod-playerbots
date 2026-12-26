/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_ANUBREKHANSWARM_H
#define _PLAYERBOT_ANUBREKHANSWARM_H

#include "AnubrekhanFight.h"

class Action;
class RaidSplashCache;

namespace NaxxAnubrekhan
{
struct AnubrekhanEncounterState;

bool SwarmLive(Player* bot);
bool RaidGathers(Player* bot);
bool InSwarmReach(Player* bot, Unit* unit);
float GuardWallBearing(Player* bot);

bool Kites(Player* bot);
std::optional<Stand> KiteStand(Player* bot);

bool CarriesPack(Player* bot);
bool PackDue(Player* bot);
uint32 TankButton(Player* bot, char const* note);
bool VetoBurst(Player* bot, Action* action, RaidSplashCache& splash);

void UpdateSwarm(AnubrekhanEncounterState& state, Player* bot);
}

#endif
