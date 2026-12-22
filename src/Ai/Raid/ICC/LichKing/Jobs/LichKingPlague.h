/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGPLAGUE_H
#define PLAYERBOTS_ICCLICHKINGPLAGUE_H

#include <string>
#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
constexpr int32 PLAGUE_TICK_MARGIN_MS = 1000;

struct JumpPick
{
    bool found = false;
    bool add = false;
    bool pile = false;
    bool plagued = false;
    ObjectGuid guid;
};

JumpPick NearestJumpUnit(LkState const& st, Player* carrier, std::vector<Player*> const& members);
bool PileBound(LkState const& st, Player* carrier);
bool Delivers(LkState const& st, Player* carrier, JumpPick const& jump);
void UpdatePlague(LkState const& st, LkBotState& bs, Player* bot, std::vector<Player*> const& members,
                  uint32 now);
std::string PlagueNote(LkBotState const& bs);

void GetLkSplashAdds(PlayerbotAI* botAI, std::vector<Position>& out);
bool IsLkTriggeredArea(uint32 spellId);
bool IsLkChannelSplashing(PlayerbotAI* botAI);
}

#endif
