/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGHELP_H
#define PLAYERBOTS_ICCLICHKINGHELP_H

#include "LichKingState.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace IccLichKing
{
void UpdateHelp(LkState& st, Creature* boss, uint32 now);
Unit* HelpTarget(LkState const& st, LkBotState const* bs, Player* bot);
bool IsLkHelping(PlayerbotAI* botAI);
}

#endif
