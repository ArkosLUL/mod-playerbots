/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCVALITHRIAHAZARDS_H
#define PLAYERBOTS_ICCVALITHRIAHAZARDS_H

#include "ValithriaState.h"

namespace IccValithria
{
bool ColumnLive(Column const& column, uint32 now);
bool ZombieDying(Creature* zombie);
bool BurstThreat(Creature* zombie);
char const* Danger(VdState const& st, Player* bot);
bool SpotInHazard(VdState const& st, Player* bot, Position const& spot);
bool InVoid(VdState const& st, Player* bot);
bool IsVdInDanger(PlayerbotAI* botAI);
bool FindVdDodgeSpot(PlayerbotAI* botAI, Position& spot);
bool GetVdVoidStep(PlayerbotAI* botAI, Position& spot);
}

#endif
