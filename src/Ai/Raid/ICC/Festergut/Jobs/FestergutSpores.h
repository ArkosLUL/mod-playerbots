/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCFESTERGUTSPORES_H
#define PLAYERBOTS_ICCFESTERGUTSPORES_H

#include <vector>

#include "FestergutState.h"

namespace IccFestergut
{
int32 SporeLeftMs(std::vector<Player*> const& members, bool last = false);
void UpdateDeal(FgState& state, Creature* boss, std::vector<Player*> const& members);
void UpdateShifts(FgState& state, Player* bot, Creature* boss, std::vector<Position> const& impacts);
}

#endif
