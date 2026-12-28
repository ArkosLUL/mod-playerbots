/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGCLOCK_H
#define PLAYERBOTS_ICCLICHKINGCLOCK_H

#include "LichKingState.h"

namespace IccLichKing
{
constexpr uint32 SHAMBLING_PERIOD_MS = 60000;
constexpr uint32 BERSERK_MS = 900000;

void UpdatePace(LkState& st, float healthPct, uint32 now);
uint32 NextShamblingInMs(LkState const& st, uint32 now);
uint32 ShamblingSeenInMs(LkState const& st, uint32 count, uint32 now);
uint32 SeventyInMs(LkState const& st, float healthPct, uint32 now);
uint32 FirstCarryInMs(LkState const& st, uint32 now);
}

#endif
