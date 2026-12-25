/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_OSSHARED_H
#define _PLAYERBOT_OSSHARED_H

#include "OSData.h"
#include "OSGeometry.h"
#include "RaidFight.h"

#include <cstddef>
#include <vector>

class Creature;
class GameObject;
class InstanceScript;
class Player;

namespace ObsidianSanctum
{
InstanceScript* OsInstance(Player* bot);
bool OsFightInProgress(Player* bot, uint32 dataId);
Creature* OsBoss(Player* bot, uint32 dataId);
Creature* OsBossNear(Player* bot, uint32 dataId, float range);

std::vector<Creature*> OsCreaturesNear(Player* bot, std::vector<uint32> const& entries, float range);

bool HasTwilightShift(Unit const* unit);
bool OsTaunt(Player* bot, Unit* target);
bool OsRedirectWaiting(Player const* bot);
bool OsRedirectRunning(Player const* bot);
std::vector<ObjectGuid> OsPortalSquadOf(Player* bot, ObjectGuid lastHealer = ObjectGuid::Empty,
                                        std::size_t healersOut = 1);
}

#endif
