/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSABEACONS_H
#define PLAYERBOTS_ICCSINDRAGOSABEACONS_H

#include <vector>

#include "SindragosaState.h"

namespace IccSindragosa
{
void AssignBeacons(SgState& st, Player* bot, std::vector<Player*> const& members);
std::vector<Position> BeaconHazards(SgState const& st, Player* bot, int32 withinMs = 0);
int32 BeaconMs(SgState const& st, Player* bot);
int32 NextTombMs(SgState const& st, Player* bot, TombInfo const& tomb, uint32 now);
}

#endif
