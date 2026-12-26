/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsBallStateWrite.h"
#include "FactionChampionsState.h"
#include "Timer.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr uint32 BALL_STALE_MS = 1000;

BallState* FindBall(Player* bot)
{
    return bot->GetInstanceId() ? ballStates.Find(bot->GetInstanceId()) : nullptr;
}
}

RaidInstanceState<BallState> ballStates;

BallState const* BallOf(Player* bot)
{
    BallState const* state = IsLive(bot) ? FindBall(bot) : nullptr;
    return state && state->memoValid && getMSTimeDiff(state->memoMs, getMSTime()) <= BALL_STALE_MS ? state : nullptr;
}

BallMine* BallMineOf(Player* self)
{
    BallState* state = FindBall(self);
    return state ? &state->mine[self->GetGUID()] : nullptr;
}
}
