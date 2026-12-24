/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGFALL_H
#define PLAYERBOTS_ICCLICHKINGFALL_H

class Player;
class PlayerbotAI;

namespace IccLichKing
{
void TickLkFalls(PlayerbotAI* botAI);
bool IsAnyLkFall(Player* bot);
bool IsLkFalling(Player* player);
bool IsLkFallBody(Player* bot, Player* dead);
}

#endif
