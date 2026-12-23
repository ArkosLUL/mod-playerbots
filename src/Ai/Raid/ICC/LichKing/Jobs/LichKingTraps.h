/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGTRAPS_H
#define PLAYERBOTS_ICCLICHKINGTRAPS_H

#include "LichKingState.h"

namespace IccLichKing
{
constexpr float TRAP_CLEAR = 6.0f;
constexpr float TRAP_THROW = 10.5f;

float NearestTrap(LkState const& st, Position const& pos);
bool SegmentClearOfTraps(LkState const& st, Position const& from, Position const& to);
bool DetourTo(LkState const& st, Player* bot, Position const& to, bool rimSide, Position& out);
AddInfo const* TankedShambling(LkState const& st, Player* bot);
bool SweepAround(LkState const& st, Player* bot, Position const& center, Position& out,
                 Position const* anchor = nullptr, float within = 0.0f, Position const* faced = nullptr,
                 bool direct = true);
void UpdateTrap(LkState const& st, LkBotState& bs, Player* bot, Creature* boss, uint32 now);
void UpdateTrapReach(LkState const& st, LkBotState& bs, Player* bot, Unit* pick, uint32 now);
bool IsLkTrapNear(PlayerbotAI* botAI);
bool IsLkCastBeforeTrap(PlayerbotAI* botAI);
}

#endif
