/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefenceState.h"

#include "FactionChampionsDefenceStateWrite.h"
#include "FactionChampionsState.h"
#include "Timer.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr uint32 DEFENCE_STALE_MS = 1000;

FactionChampionsDefenceState* FindDefence(Player* bot)
{
    return bot->GetInstanceId() ? defenceStates.Find(bot->GetInstanceId()) : nullptr;
}
}

RaidInstanceState<FactionChampionsDefenceState> defenceStates;

FactionChampionsDefenceState const* DefenceOf(Player* bot)
{
    FactionChampionsDefenceState const* state = IsLive(bot) ? FindDefence(bot) : nullptr;
    return state && state->memoValid && getMSTimeDiff(state->memoMs, getMSTime()) <= DEFENCE_STALE_MS ? state
                                                                                                      : nullptr;
}

std::vector<uint32>* PetHoldsOf(Player* bot)
{
    FactionChampionsDefenceState* state = FindDefence(bot);
    return state ? &state->petHolds[bot->GetGUID()] : nullptr;
}

void TrackWallGrip(Player* bot, Unit* champion)
{
    FactionChampionsDefenceState* state = IsLive(bot) ? FindDefence(bot) : nullptr;
    if (!state)
        return;

    auto const duty = state->walls.find(bot->GetGUID());
    if (duty == state->walls.end() || duty->second.champion != champion->GetGUID() || duty->second.gripped)
        return;

    duty->second.gripped = true;
    duty->second.grippedMs = getMSTime();
}
}
