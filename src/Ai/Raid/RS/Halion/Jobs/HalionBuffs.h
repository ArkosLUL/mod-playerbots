/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONBUFFS_H
#define PLAYERBOTS_RSHALIONBUFFS_H

#include <string>

class Player;
class PlayerbotAI;

namespace RsHalion
{
Player* GetHalionTankBuff(PlayerbotAI* botAI, std::string& spell);
bool IsHalionTankBuffOwned(PlayerbotAI* botAI);
}

#endif
