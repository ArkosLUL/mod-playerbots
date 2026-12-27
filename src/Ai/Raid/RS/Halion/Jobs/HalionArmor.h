/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONARMOR_H
#define PLAYERBOTS_RSHALIONARMOR_H

class Creature;
class PlayerbotAI;

namespace RsHalion
{
Creature* GetHalionExposeTarget(PlayerbotAI* botAI);
bool SavesPointsForExpose(PlayerbotAI* botAI);
bool SavesPointsOverSliceAndDice(PlayerbotAI* botAI);
}

#endif
