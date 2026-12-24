/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionState.h"

#include "Creature.h"
#include "HalionStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace RsHalion
{
RaidInstanceState<HalionState> halionStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;

HalionState* FindState(Player* bot)
{
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return nullptr;

    return halionStates.Find(bot->GetInstanceId());
}
}

HalionState const* StateOf(Player* bot)
{
    HalionState const* state = FindState(bot);
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? state : nullptr;
}

HalionMine* Mine(Player* self)
{
    HalionState* state = FindState(self);
    return state ? &state->mine[self->GetGUID()] : nullptr;
}

bool ShowPortalCountdown(Player* self, uint32 shown)
{
    HalionState* state = FindState(self);
    if (!state || state->portalCountdownShown == shown)
        return false;

    state->portalCountdownShown = shown;
    return true;
}

void OnMeteorMark(Creature* mark, MeteorTarget target)
{
    HalionState* state = halionStates.Find(mark->GetInstanceId());
    if (!state || !state->meteors.seenMarks.insert(mark->GetGUID()).second)
        return;

    switch (target)
    {
        case MeteorTarget::TankHome:
            state->meteors.tankMeteorTime = getMSTime();
            break;
        case MeteorTarget::TankEscape:
            state->meteors.tankReturnTime = getMSTime();
            break;
        case MeteorTarget::Raid:
            ++state->meteors.count;
            break;
    }
}

void OnAddAlive(Creature* add)
{
    if (HalionState* state = halionStates.Find(add->GetInstanceId()))
        state->portalAddGate.lastAddAliveTime = getMSTime();
}

void ResetHalion(PlayerbotAI* botAI) { halionStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
