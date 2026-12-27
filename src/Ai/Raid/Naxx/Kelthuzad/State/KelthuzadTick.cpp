/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "KelthuzadChains.h"
#include "KelthuzadFight.h"
#include "KelthuzadHazards.h"
#include "KelthuzadInterrupts.h"
#include "KelthuzadStands.h"
#include "KelthuzadState.h"
#include "KelthuzadStateWrite.h"
#include "KelthuzadSupport.h"
#include "KelthuzadTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxKelthuzad
{
namespace
{
constexpr float GUARDIANS_PCT = 45.0f;

KelthuzadPhase PhaseNow(Player* bot)
{
    if (InAddsPhase(bot))
        return KelthuzadPhase::Adds;

    return ViewOf(bot).boss->GetHealthPct() < GUARDIANS_PCT ? KelthuzadPhase::Guardians : KelthuzadPhase::Fight;
}

void UpdateFight(KelthuzadEncounterState& state, Player* bot, uint32 now)
{
    Unit* victim = ViewOf(bot).boss->GetVictim();
    state.phase = PhaseNow(bot);
    state.holder = victim ? victim->GetGUID() : ObjectGuid::Empty;
    state.burstHold = state.phase == KelthuzadPhase::Adds    ? BurstHold::All
                      : state.phase == KelthuzadPhase::Fight ? BurstHold::Long
                                                             : BurstHold::Free;
    DealAbominations(state, bot);
    PickGuardianTank(state, bot);
    UpdateAnchor(state, bot);
    CutCastsInFissures(bot);
    UpdateInterrupter(state, bot, now);
    UpdateChainsClock(state, bot, now);
    UpdateControl(state, bot, now);
    UpdateRescues(state, bot);
    UpdateRaidSaver(state, bot, now);
}
}

void TickKelthuzad(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    if (!Fighting(bot))
        return;

    KelthuzadEncounterState& state = kelthuzadStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    state.refreshedMs = now;
    if (state.sharedTick != WorldTick())
    {
        state.sharedTick = WorldTick();
        UpdateFight(state, bot, now);
    }

    UpdateStep(state, bot);
    DropTankShield(bot);
    NoteDuty(bot);
}
}
