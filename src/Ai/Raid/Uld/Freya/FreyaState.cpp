/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FreyaState.h"

#include "FreyaStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidEncounter.h"
#include "Timer.h"
#include "UldEncounterGate.h"

namespace UldFreya
{
namespace
{
constexpr uint32 FREYA_ARMY_STALE_MS = 1000;
}

RaidInstanceState<FreyaArmyState> freyaArmyStates;

FreyaArmyState const* FreyaArmyStateOf(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->GetInstanceId() || !BossStateGateLive(botAI, ULD_BOSS_FREYA))
        return nullptr;

    FreyaArmyState const* state = freyaArmyStates.Find(bot->GetInstanceId());
    if (!state || !state->scanMs || GetMSTimeDiffToNow(state->scanMs) > FREYA_ARMY_STALE_MS)
        return nullptr;

    return state;
}
}
