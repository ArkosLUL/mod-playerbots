/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGSTANDS_H
#define PLAYERBOTS_ICCSAURFANGSTANDS_H

#include "Position.h"

class Player;
class PlayerbotAI;

namespace IccSaurfang
{
struct DbsState;
struct Stand;

void UpdateStand(DbsState& state, Player* bot);
Stand const* GetDbsHeldStand(PlayerbotAI* botAI);
bool IsDbsHoldingStand(PlayerbotAI* botAI);
bool IsDbsHoldingSpreadStand(PlayerbotAI* botAI);
bool IsDbsHoldingTankStand(PlayerbotAI* botAI);
bool GetDbsStandWalk(PlayerbotAI* botAI, Position& spot);
}

#endif
