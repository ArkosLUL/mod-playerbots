/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMARROWGARTARGETS_H
#define PLAYERBOTS_ICCMARROWGARTARGETS_H

#include "MarrowgarState.h"

class PlayerbotAI;
class Unit;

namespace IccMarrowgar
{
void ReadSpikes(LmState& state, Player* bot, uint32 now);
void UpdateBrake(LmState& state, Player* bot, Creature* boss);
bool IsLmBraked(PlayerbotAI* botAI);
bool IsLmOpening(PlayerbotAI* botAI);
bool IsLmOffTankTauntHeld(PlayerbotAI* botAI);
bool IsLmTricksOffTank(PlayerbotAI* botAI);
char const* GetLmBrakeCleaveBuff(PlayerbotAI* botAI);
Unit* GetLmTarget(PlayerbotAI* botAI);
}

#endif
