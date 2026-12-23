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
}
}
