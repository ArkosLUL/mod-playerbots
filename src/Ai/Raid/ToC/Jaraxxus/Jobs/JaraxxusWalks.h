/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJARAXXUSWALKS_H
#define PLAYERBOTS_TOCJARAXXUSWALKS_H

#include "JaraxxusCommon.h"

namespace ToCJaraxxus
{
enum class FlameRole : uint8
{
    None,
    Carrier,
    Dodge
};

FlameRole FlameRoleOf(Player* bot);
bool AvoidFlame(RaidWalkAction& walk, Player* bot);
bool FlameNear(Player* bot);
bool WalkCrossesFlame(Player* bot, Position const& to);
std::optional<Position> StepRoundFlames(Player* bot, float yards);

Creature* PortalToClear(Player* bot);
Creature* PortalTooNear(Player* bot);
bool LeavePortal(RaidWalkAction& walk, Player* bot);
}

#endif
