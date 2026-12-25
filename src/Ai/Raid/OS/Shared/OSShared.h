/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_OSSHARED_H
#define _PLAYERBOT_OSSHARED_H

#include "OSData.h"
#include "OSGeometry.h"
#include "ObjectGuid.h"
#include "Unit.h"

#include <cstddef>
#include <optional>
#include <string>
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

uint32 OsWorldTick();
std::vector<Creature*> OsCreaturesNear(Player* bot, std::vector<uint32> const& entries, float range);

std::vector<Player*> OsRaiders(Player* bot);
std::vector<Player*> OsLivingRaiders(Player* bot);

bool IsOsDutyBot(Player* player);
bool HasTwilightShift(Unit const* unit);
bool Selectable(Unit const* unit);
Player* HeldBy(Unit const* unit);
Point At(WorldObject const* object);
Stance StanceOf(WorldObject const* object);
float MeleeStandReach(Player* bot, Unit* target);

bool OsTaunt(Player* bot, Unit* target);
bool OsRedirectWaiting(Player const* bot);
bool OsRedirectRunning(Player const* bot);
std::vector<ObjectGuid> OsPortalSquadOf(Player* bot, ObjectGuid lastHealer = ObjectGuid::Empty,
                                        std::size_t healersOut = 1);

void OsNote(Player* bot, char const* key, std::string const& value);
void OsNoteUnit(Player* bot, char const* key, std::string const& why, Unit* unit);

template <class Units, class Keep, class Key>
typename Units::value_type Lowest(Units const& units, Keep const& keep, Key const& key)
{
    typename Units::value_type pick{};
    for (auto const& unit : units)
        if (keep(unit) && (!pick || key(unit) < key(pick)))
            pick = unit;

    return pick;
}

template <class Units, class Keep>
typename Units::value_type NearestTo(Unit* from, Units const& units, Keep const& keep)
{
    return Lowest(units, keep, [from](auto* unit) { return Distance(At(from), At(unit)); });
}
}

#endif
