/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "VezaxState.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "Timer.h"
#include "UldHardMode.h"
#include "VezaxAnimus.h"
#include "VezaxCamp.h"
#include "VezaxCommon.h"
#include "VezaxHolds.h"
#include "VezaxStateWrite.h"

namespace UldVezax
{
void TickVezax(PlayerbotAI* botAI)
{
    if (VezaxEncounterActive(botAI))
    {
        VezaxEncounterState& state = vezaxEncounterStates.For(botAI->GetBot()->GetInstanceId());
        if (!state.engageMs)
            state.engageMs = getMSTime();

        UpdateVezaxCamp(state, botAI);
        UpdateVezaxAnimusLead(state, botAI);
    }

    if (!RaidObs::Active())
        return;

    char const* reason = "on";
    switch (ReadVezaxFormation(botAI))
    {
        case VezaxFormation::Outside:
            reason = "outside";
            break;
        case VezaxFormation::NoBoss:
            reason = "noboss";
            break;
        case VezaxFormation::Idle:
            reason = "idle";
            break;
        case VezaxFormation::Kept:
            reason = "kept";
            break;
        case VezaxFormation::On:
            break;
    }

    RaidObs::NoteDerived(botAI->GetBot(), "vezax.formation", reason);

    char const* hardMode = "off";
    if (IsVezaxHardModeActive(botAI))
    {
        VezaxEncounterState const* state = vezaxEncounterStates.Find(botAI->GetBot()->GetInstanceId());
        hardMode = !state                 ? "pending"
                   : state->vaporKilled    ? "lost"
                   : state->animusSummoned ? "animus"
                                           : "pending";
    }

    RaidObs::NoteDerived(botAI->GetBot(), "vezax.hardmode", hardMode);

    Unit* vezax = VezaxHardModePending(botAI) ? GetVezax(botAI) : nullptr;
    if (vezax && vezax->GetHealthPct() <= ULDUAR_VEZAX_HOLD_HEALTH_PCT + ULDUAR_VEZAX_HIT_LOG_MARGIN_PCT)
        RaidObs::LogHitsOn(botAI->GetBot(), NPC_VEZAX);
}
}
