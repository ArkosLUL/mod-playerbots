/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCMarrowgarState.h"

#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace IccMarrowgar
{
namespace
{
constexpr float BOSS_SEARCH_RADIUS = 200.0f;
constexpr uint32 BOSS_RESCAN_MS = 1000;
constexpr uint32 BOSS_SETTLE_MS = 500;
}

RaidInstanceState<LmState> lmStates;
RaidInstanceState<std::unordered_set<ObjectGuid>> lmRtiChecked;

LmState* LiveState(PlayerbotAI* botAI)
{
    if (!IsLmLive(botAI))
        return nullptr;

    Player* bot = botAI->GetBot();
    return bot->GetInstanceId() ? &lmStates.For(bot->GetInstanceId()) : nullptr;
}

bool BossSettled(LmState const& state, uint32 now)
{
    return state.bossTracked && getMSTimeDiff(state.bossMovedMs, now) >= BOSS_SETTLE_MS;
}

uint8 DutyOf(LmState const& state, ObjectGuid guid)
{
    auto const itr = state.duty.find(guid);
    return itr == state.duty.end() ? 0 : itr->second;
}

uint8 AnchorOf(LmState const& state, ObjectGuid guid)
{
    auto const itr = state.anchor.find(guid);
    return itr == state.anchor.end() ? 0 : itr->second;
}

int32 UntilMs(uint32 when, uint32 now) { return static_cast<int32>(when - now); }

bool InSliceWindow(LmState const& state, uint32 now)
{
    int32 const until = UntilMs(state.sliceOpenMs, now);
    return state.sliceArmed && until <= static_cast<int32>(LM_DEFENSIVE_LEAD_MS) &&
           -until < static_cast<int32>(LM_DEFENSIVE_SPAN_MS);
}

bool SlicingNow(LmState const& state, uint32 now) { return state.sliceArmed && UntilMs(state.sliceOpenMs, now) <= 0; }

Creature* GetLmBoss(PlayerbotAI* botAI)
{
    LmState* state = LiveState(botAI);
    if (!state)
        return nullptr;

    Player* bot = botAI->GetBot();
    Creature* boss = state->boss.IsEmpty() ? nullptr : bot->GetMap()->GetCreature(state->boss);
    if (!boss || !boss->IsAlive())
    {
        uint32 const now = getMSTime();
        if (state->bossScanned && getMSTimeDiff(state->bossScanMs, now) < BOSS_RESCAN_MS)
            return nullptr;

        state->bossScanned = true;
        state->bossScanMs = now;
        boss = bot->FindNearestCreature(NPC_LORD_MARROWGAR, BOSS_SEARCH_RADIUS);
        state->boss = boss ? boss->GetGUID() : ObjectGuid::Empty;
    }

    return boss && boss->IsAlive() && boss->IsInCombat() ? boss : nullptr;
}
}
