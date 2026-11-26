/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRDOOR_H
#define PLAYERBOTS_TOCTWINVALKYRDOOR_H

#include "Position.h"
#include "TwinValkyrCommon.h"

namespace ToCTwinValkyr
{
struct TwinValkyrState;

Position DoorOf(TwinColour colour, size_t tankCount);
bool ParkedWalkDue(bool& parked, float distance);
void DealDoorStands(TwinValkyrState& state, Player* bot, uint32 now);

TwinDoorStand GetTwinDoorStand(Player* bot);
Position GetTwinDoorSpot(Player* bot, Unit* twin);
bool TwinValkyrDoorHold(PlayerbotAI* botAI);
bool TwinValkyrDoorWalkDue(PlayerbotAI* botAI);
}

#endif
