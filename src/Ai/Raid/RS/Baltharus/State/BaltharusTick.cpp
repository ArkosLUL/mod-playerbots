/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BaltharusState.h"

#include "BaltharusStateWrite.h"
#include "Creature.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSEncounterGate.h"
#include "Timer.h"

namespace RsBaltharus
{
namespace
{
uint32 PhaseOf(Creature* boss)
{
    if (!boss->GetMap()->Is25ManRaid())
        return boss->HealthAbovePct(50) ? 1 : 2;

    return boss->HealthAbovePct(66) ? 1 : boss->HealthAbovePct(33) ? 2 : 3;
}
}

void TickBaltharus(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return;

    BaltharusState& state = baltharusStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (state.refreshedMs == now)
        return;

    state.refreshedMs = now;

    InstanceScript* instance = bot->GetInstanceScript();
    Creature* boss = instance ? instance->GetCreature(RS_BOSS_BALTHARUS_THE_WARBORN) : nullptr;
    if (!boss || !boss->IsAlive())
        return;

    state.phase = PhaseOf(boss);
    state.holder = boss->GetVictim() ? boss->GetVictim()->GetGUID() : ObjectGuid::Empty;
}
}
