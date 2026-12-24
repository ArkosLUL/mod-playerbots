/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ZarithrianState.h"

#include "Creature.h"
#include "InstanceScript.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "RSEncounterGate.h"
#include "Timer.h"
#include "ZarithrianStateWrite.h"

namespace RsZarithrian
{
namespace
{
constexpr uint32 PROBE_MS = 500;
constexpr float ADD_SCAN_RANGE = 150.0f;
constexpr uint32 PHASE_ALONE = 1;
constexpr uint32 PHASE_ADDS = 2;
}

void TickZarithrian(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return;

    ZarithrianState& state = zarithrianStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (state.probedMs && getMSTimeDiff(state.probedMs, now) < PROBE_MS)
        return;

    state.probedMs = now;

    InstanceScript* instance = bot->GetInstanceScript();
    Creature* boss = instance ? instance->GetCreature(RS_BOSS_GENERAL_ZARITHRIAN) : nullptr;
    if (!boss || !boss->IsAlive())
        return;

    state.phase = boss->FindNearestCreature(NPC_ONYX_FLAMECALLER, ADD_SCAN_RANGE) ? PHASE_ADDS : PHASE_ALONE;
    state.holder = boss->GetVictim() ? boss->GetVictim()->GetGUID() : ObjectGuid::Empty;
}
}
