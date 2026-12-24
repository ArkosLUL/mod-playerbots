/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRASHCOMMON_H
#define PLAYERBOTS_RSTRASHCOMMON_H

#include <vector>

#include "Define.h"

class Player;
class PlayerbotAI;
class Unit;

namespace RsTrash
{
inline constexpr float RS_TRASH_TANK_SPREAD = 20.0f;
inline constexpr float RS_TRASH_RANGED_DIST = 25.0f;
inline constexpr float RS_TRASH_RANGED_TOL = 10.0f;
inline constexpr float RS_TRASH_RANGED_STEP = 7.0f;
inline constexpr float RS_TRASH_TANK_SPACE_TOL = 5.0f;
inline constexpr float RS_TRASH_DETECT_RANGE = 40.0f;
inline constexpr float RS_TRASH_TANK_GRAB_RANGE = 100.0f;

bool RsTrashIsCommander(uint32 entry);
bool RsTrashIsInvoker(uint32 entry);
bool RsTrashIsCharscale(uint32 entry);
bool RsTrashIsTrashEntry(uint32 entry);
int RsTrashPriorityRank(uint32 entry);
void RsTrashCollect(PlayerbotAI* botAI, std::vector<Unit*>& out);
bool RsTrashActive(PlayerbotAI* botAI, Player* bot);
}

#endif
