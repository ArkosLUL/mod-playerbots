/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PatchwerkState.h"
#include "PatchwerkStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxPatchwerk
{
RaidInstanceState<PatchwerkEncounterState> patchwerkStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

PatchwerkEncounterState const& PatchwerkStateOf(Player* bot)
{
    static PatchwerkEncounterState const none{};
    PatchwerkEncounterState const* state =
        bot->GetInstanceId() ? patchwerkStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

uint32 FightMs(Player* bot)
{
    uint32 const start = PatchwerkStateOf(bot).fightStartMs;
    return start ? getMSTimeDiff(start, getMSTime()) : 0;
}

void PatchwerkNoteHealAhead(Player* healer, PredictiveHealing::HealAhead const& plan)
{
    PredictiveHealing::NoteAheadCast(patchwerkStates.For(healer->GetInstanceId()).prediction, healer, plan);
}

void PatchwerkNoteSpikeHeal(Player* healer, PredictiveHealing::SpikeAnswer const& answer)
{
    PredictiveHealing::NoteSpikeCast(patchwerkStates.For(healer->GetInstanceId()).prediction, healer, answer);
}

void ResetPatchwerk(PlayerbotAI* botAI) { patchwerkStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
