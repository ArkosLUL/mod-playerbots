/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThorimState.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "ThorimStateWrite.h"
#include "Timer.h"
#include "Unit.h"

namespace UldThorim
{
RaidInstanceState<ThorimEncounterState> thorimStates;

ThorimEncounterState const* ThorimStateOf(Player const* bot)
{
    ThorimEncounterState const* state = bot ? thorimStates.Find(bot->GetInstanceId()) : nullptr;
    if (!state || !state->refreshMs || getMSTimeDiff(state->refreshMs, getMSTime()) > ULDUAR_THORIM_STATE_STALE_MS)
        return nullptr;

    return state;
}

ThorimMine& Mine(Player* self) { return thorimStates.For(self->GetInstanceId()).mine[self->GetGUID()]; }

ThorimMine const* MineOf(Player const* self)
{
    ThorimEncounterState const* state = ThorimStateOf(self);
    if (!state)
        return nullptr;

    auto const mine = state->mine.find(self->GetGUID());
    return mine != state->mine.end() ? &mine->second : nullptr;
}

ThorimSquad SquadOf(ThorimEncounterState const& state, Player const* member)
{
    auto const itr = state.squads.find(member->GetGUID());
    return itr == state.squads.end() ? ThorimSquad::Arena : static_cast<ThorimSquad>(itr->second);
}

void ThorimNoteLeverPulled(Player* bot)
{
    if (ThorimEncounterState* state = bot ? thorimStates.Find(bot->GetInstanceId()) : nullptr)
    {
        state->leverPulled = true;
        state->leadStepMs = getMSTime();
    }
}

void ThorimNoteOrbEscape(Player* bot, Position const& spot)
{
    if (!bot)
        return;

    ThorimEncounterState& state = thorimStates.For(bot->GetInstanceId());
    auto const noted = state.orbEscapes.find(bot->GetGUID());
    if (noted != state.orbEscapes.end() &&
        noted->second.GetExactDist2d(spot.GetPositionX(), spot.GetPositionY()) <= 1.0f)
        return;

    state.orbEscapes[bot->GetGUID()] = spot;
}

void ThorimNoteFollowMasterStripped(Player* bot)
{
    if (!bot)
        return;

    thorimStates.For(bot->GetInstanceId()).followMasterStripped.insert(bot->GetGUID());
}

void ThorimNoteFollowMasterRestored(Player* bot)
{
    if (ThorimEncounterState* state = bot ? thorimStates.Find(bot->GetInstanceId()) : nullptr)
        state->followMasterStripped.erase(bot->GetGUID());
}

void ThorimNoteArenaArrived(Player* bot, bool arrived)
{
    ThorimEncounterState& state = thorimStates.For(bot->GetInstanceId());
    if (arrived)
        state.arenaAnchorArrived.insert(bot->GetGUID());
    else
        state.arenaAnchorArrived.erase(bot->GetGUID());
}

void ThorimRingMarkArrived(Player* bot)
{
    if (bot)
        thorimStates.For(bot->GetInstanceId()).ringArrived.insert(bot->GetGUID());
}

void ThorimRingClearArrived(Player* bot)
{
    if (bot)
        thorimStates.For(bot->GetInstanceId()).ringArrived.erase(bot->GetGUID());
}

void ThorimNoteRingCovered(Player* bot, bool covered)
{
    ThorimEncounterState& state = thorimStates.For(bot->GetInstanceId());
    if (covered != (state.ringStepped.count(bot->GetGUID()) > 0))
    {
        if (covered)
            state.ringStepped.insert(bot->GetGUID());
        else
            state.ringStepped.erase(bot->GetGUID());

        state.ringArrived.erase(bot->GetGUID());
    }
}

void ThorimNoteOpeningReleased(Player* bot)
{
    thorimStates.For(bot->GetInstanceId()).openingReleased.insert(bot->GetGUID());
}

void ThorimNoteBalconyStep(Player* bot, uint8 step)
{
    if (ThorimEncounterState* state = bot ? thorimStates.Find(bot->GetInstanceId()) : nullptr)
        state->balconyStep[bot->GetGUID()] = step;
}

void ThorimNoteDpsTarget(Player* bot, ObjectGuid target)
{
    if (ThorimEncounterState* state = bot ? thorimStates.Find(bot->GetInstanceId()) : nullptr)
        state->dpsTargets[bot->GetGUID()] = target;
}

void ThorimNoteMarksCleared(Player* bot) { thorimStates.For(bot->GetInstanceId()).marksCleared = true; }

void ThorimNotePetRecall(Player* bot, Unit* pet)
{
    if (ThorimEncounterState* state = bot ? thorimStates.Find(bot->GetInstanceId()) : nullptr)
    {
        state->petRecallMs[pet->GetGUID()] = getMSTime();
        state->petRecalls[bot->GetGUID()] = pet->GetGUID();
    }
}

void ThorimNotePetOrder(Player* bot, Unit* pet)
{
    if (ThorimEncounterState* state = bot ? thorimStates.Find(bot->GetInstanceId()) : nullptr)
        state->petRecallMs[pet->GetGUID()] = getMSTime();
}

bool ThorimEncounterStateIsStale(PlayerbotAI* botAI)
{
    if (!NearThorimEncounter(botAI ? botAI->GetBot() : nullptr))
        return false;

    Unit* boss = GetThorim(botAI);
    if (!boss)
        return false;

    ThorimEncounterState const* state = ThorimStateOf(botAI->GetBot());
    if (!state)
        return false;

    if (boss->GetHealth() < boss->GetMaxHealth() || boss->IsInCombat())
        return false;

    if (!state->engagedSeen)
        return false;

    return state->resetDone.count(botAI->GetBot()->GetGUID()) == 0;
}

bool ThorimBotHasEncounterState(Player* bot)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state)
        return false;

    // Has to cover everything the reset below drops, or a bot holding only the missing latch keeps it next pull.
    return state->meleeSlots.count(bot->GetGUID()) || state->ringArrived.count(bot->GetGUID()) ||
           state->ringStepped.count(bot->GetGUID()) || state->barrierBailing.count(bot->GetGUID()) ||
           state->squads.count(bot->GetGUID()) || state->followMasterStripped.count(bot->GetGUID()) ||
           state->arenaAnchorArrived.count(bot->GetGUID()) || state->balconyStep.count(bot->GetGUID()) ||
           state->orbEscapes.count(bot->GetGUID()) || state->dpsTargets.count(bot->GetGUID()) ||
           state->petRecalls.count(bot->GetGUID()) || state->openingSlots.count(bot->GetGUID()) ||
           state->balconyHoldSlots.count(bot->GetGUID()) || state->openingReleased.count(bot->GetGUID()) ||
           state->runicSmashSide;
}

bool ThorimFollowMasterRestoreDue(Player* bot)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    return state && state->followMasterStripped.count(bot->GetGUID()) && state->resetDone.count(bot->GetGUID());
}

void TrackThorimEngagement(ThorimEncounterState& state, Unit* boss)
{
    if (boss->GetHealth() < boss->GetMaxHealth() || boss->IsInCombat())
    {
        state.engagedSeen = true;

        state.resetDone.clear();

        if (boss->GetPositionZ() >= ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD)
            state.phase2StartMs = 0;
    }
}

void ResetThorimEncounterState(ThorimEncounterState& state, Player* bot)
{
    state.meleeSlots.erase(bot->GetGUID());
    state.ringArrived.erase(bot->GetGUID());
    state.ringStepped.erase(bot->GetGUID());
    state.barrierBailing.erase(bot->GetGUID());
    state.arenaAnchorArrived.erase(bot->GetGUID());
    state.orbEscapes.erase(bot->GetGUID());
    state.petRecalls.erase(bot->GetGUID());
    state.balconyStep.erase(bot->GetGUID());
    state.dpsTargets.erase(bot->GetGUID());
    state.rangedSlots.erase(bot->GetGUID());
    state.mine.erase(bot->GetGUID());
    state.openingSlots.erase(bot->GetGUID());
    state.balconyHoldSlots.erase(bot->GetGUID());
    state.openingReleased.erase(bot->GetGUID());

    for (Unit* pet : bot->m_Controlled)
        if (pet)
            state.petRecallMs.erase(pet->GetGUID());

    bool const firstThisCycle = state.resetDone.empty();
    state.resetDone.insert(bot->GetGUID());
    if (!firstThisCycle)
        return;

    state.runicSmashSide = 0;
    state.runicSmashSeenMs = 0;
    state.smashScanMs = 0;
    state.gauntletTraced = false;
    state.leverPulled = false;
    state.leadNext = 0;
    state.leadStepMs = 0;
    state.chargedOrbGuid = ObjectGuid::Empty;
    state.orbScanMs = 0;
    state.lightningOrbGuid = ObjectGuid::Empty;
    state.lightningOrbScanMs = 0;
    state.lightningOrbLitMs = 0;
    state.lightningOrbLastLitMs = 0;
    state.ringSlots = {};
    state.ringAnchor = 0.0f;
    state.ringLatched = false;
    state.ringOrb.Clear();
    state.ringSolveMs = 0;
    state.mine.clear();
    state.chainLightningEndMs = 0;
    state.chainLightningStartMs = 0;
    state.blizzardSpots.clear();
    state.blizzardBunnies.clear();
    state.blizzardScanMs = 0;
    state.bossGuid.Clear();
    state.colossusGuid.Clear();
    state.colossusScanMs = 0;
    state.runeGiantGuid.Clear();
    state.runeGiantScanMs = 0;
    state.squads.clear();
    state.squadsAssigned = false;
    state.sifJoined = false;
    state.sifSpot = Position();
    state.sifLandedMs = 0;
    state.sifScanMs = 0;
    state.squadsNoted = false;
    state.humanSquadScanMs = 0;
    state.marksCleared = false;
    state.phase2StartMs = 0;
    state.openingReleased.clear();
    state.unreachable = ObjectGuid::Empty;
    state.unreachableSinceMs = 0;
}
}
