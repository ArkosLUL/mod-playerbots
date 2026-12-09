/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCVALITHRIASIDES_H
#define PLAYERBOTS_ICCVALITHRIASIDES_H

#include <vector>

#include "ValithriaState.h"

namespace IccValithria
{
void LatchAddSides(VdState& st, Player* bot, Creature* valithria);
void AssignSides(VdState& st, std::vector<Player*> const& members);
int8 SideOf(VdState const& st, ObjectGuid const& member);
int8 AddSideOf(VdState const& st, ObjectGuid const& add);
}

#endif
