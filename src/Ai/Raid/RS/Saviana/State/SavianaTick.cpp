/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SavianaState.h"

#include "Creature.h"
#include "Player.h"
#include "Playerbots.h"
#include "SavianaStateWrite.h"
#include "Timer.h"

namespace RsSaviana
{
namespace
{
constexpr uint32 PROBE_MS = 250;
constexpr uint32 PHASE_GROUND = 1;
constexpr uint32 PHASE_AIR = 2;
}

void TickSaviana(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return;

    SavianaState& state = savianaStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    state.refreshedMs = now;

    if (state.probedMs && getMSTimeDiff(state.probedMs, now) < PROBE_MS)
        return;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("find target", "saviana ragefire")->Get();
    Creature* boss = target ? target->ToCreature() : nullptr;
    if (!boss)
        return;

    state.probedMs = now;
    state.phase = boss->HasReactState(REACT_PASSIVE) ? PHASE_AIR : PHASE_GROUND;
    state.levitating = boss->IsLevitating();
    state.holder = boss->GetVictim() ? boss->GetVictim()->GetGUID() : ObjectGuid::Empty;
}
}
