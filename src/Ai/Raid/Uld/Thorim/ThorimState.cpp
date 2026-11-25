/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThorimState.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "Unit.h"

namespace UldThorim
{
RaidInstanceState<ThorimEncounterState> thorimStates;

ThorimEncounterState& ThorimStateFor(Player* bot) { return thorimStates.For(bot->GetInstanceId()); }

ThorimEncounterState* FindState(Player const* bot)
{
    return bot ? thorimStates.Find(bot->GetInstanceId()) : nullptr;
}

ThorimSquad SquadOf(ThorimEncounterState const& state, Player const* member)
{
    auto const itr = state.squads.find(member->GetGUID());
    return itr == state.squads.end() ? ThorimSquad::Arena : static_cast<ThorimSquad>(itr->second);
}

bool ThorimEncounterStateIsStale(PlayerbotAI* botAI)
{
    if (!NearThorimEncounter(botAI ? botAI->GetBot() : nullptr))
        return false;

    Unit* boss = GetThorim(botAI);
    if (!boss)
        return false;

    ThorimEncounterState* state = FindState(botAI->GetBot());
    if (!state)
        return false;

    if (boss->GetHealth() < boss->GetMaxHealth() || boss->IsInCombat())
    {
        state->engagedSeen = true;

        state->resetDone.clear();

        if (boss->GetPositionZ() >= ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD)
            state->phase2StartMs = 0;

        return false;
    }

    if (!state->engagedSeen)
        return false;

    return state->resetDone.count(botAI->GetBot()->GetGUID()) == 0;
}

bool ThorimBotHasEncounterState(Player* bot)
{
    ThorimEncounterState const* state = FindState(bot);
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

void ResetThorimEncounterState(Player* bot, bool clearInstance)
{
    if (!bot)
        return;

    if (clearInstance)
    {
        thorimStates.Reset(bot->GetInstanceId());
        return;
    }

    ThorimEncounterState* state = FindState(bot);
    if (!state)
        return;

    state->meleeSlots.erase(bot->GetGUID());
    state->ringArrived.erase(bot->GetGUID());
    state->ringStepped.erase(bot->GetGUID());
    state->barrierBailing.erase(bot->GetGUID());
    state->followMasterStripped.erase(bot->GetGUID());
    state->arenaAnchorArrived.erase(bot->GetGUID());
    state->orbEscapes.erase(bot->GetGUID());
    state->petRecalls.erase(bot->GetGUID());
    state->balconyStep.erase(bot->GetGUID());
    state->dpsTargets.erase(bot->GetGUID());
    state->rangedSlots.erase(bot->GetGUID());
    state->rangedShelters.erase(bot->GetGUID());
    state->ringChainHolds.erase(bot->GetGUID());
    state->openingSlots.erase(bot->GetGUID());
    state->balconyHoldSlots.erase(bot->GetGUID());
    state->openingReleased.erase(bot->GetGUID());

    for (Unit* pet : bot->m_Controlled)
        if (pet)
            state->petRecallMs.erase(pet->GetGUID());

    bool const firstThisCycle = state->resetDone.empty();
    state->resetDone.insert(bot->GetGUID());
    if (!firstThisCycle)
        return;

    state->runicSmashSide = 0;
    state->runicSmashSeenMs = 0;
    state->smashScanMs = 0;
    state->gauntletTraced = false;
    state->leverPulled = false;
    state->leadNext = 0;
    state->leadStepMs = 0;
    state->chargedOrbGuid = ObjectGuid::Empty;
    state->orbScanMs = 0;
    state->lightningOrbGuid = ObjectGuid::Empty;
    state->lightningOrbScanMs = 0;
    state->lightningOrbLitMs = 0;
    state->lightningOrbLastLitMs = 0;
    state->ringSlots = {};
    state->ringAnchor = 0.0f;
    state->ringLatched = false;
    state->ringOrb.Clear();
    state->ringSolveMs = 0;
    state->rangedShelters.clear();
    state->ringChainHolds.clear();
    state->chainLightningEndMs = 0;
    state->blizzardSpots.clear();
    state->blizzardBunnies.clear();
    state->blizzardScanMs = 0;
    state->bossGuid.Clear();
    state->colossusGuid.Clear();
    state->colossusScanMs = 0;
    state->runeGiantGuid.Clear();
    state->runeGiantScanMs = 0;
    state->squads.clear();
    state->squadsAssigned = false;
    state->sifJoined = false;
    state->squadsNoted = false;
    state->humanSquadScanMs = 0;
    state->marksCleared = false;
    state->phase2StartMs = 0;
    state->openingReleased.clear();
    state->unreachable = ObjectGuid::Empty;
    state->unreachableSinceMs = 0;
}
}
