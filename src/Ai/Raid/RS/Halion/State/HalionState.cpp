/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionState.h"

#include "Creature.h"
#include "HalionCommon.h"
#include "HalionStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "Timer.h"

namespace RsHalion
{
RaidInstanceState<HalionState> halionStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;

HalionState* FindState(Player* bot)
{
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return nullptr;

    return halionStates.Find(bot->GetInstanceId());
}

HalionMine* Mine(Player* self)
{
    HalionState* state = FindState(self);
    return state ? &state->mine[self->GetGUID()] : nullptr;
}

PredictiveHealing::Prediction* PredictionOf(Player* self)
{
    HalionState* state = FindState(self);
    if (!state)
        return nullptr;

    return RealmOf(self) == HalionRealm::Twilight ? &state->hitsInside : &state->hitsOutside;
}
}

HalionState const* StateOf(Player* bot)
{
    HalionState const* state = FindState(bot);
    bool const fresh =
        state && state->startedMs && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS;
    return fresh ? state : nullptr;
}

HalionMine const* MineOf(Player* self)
{
    HalionState const* state = FindState(self);
    if (!state)
        return nullptr;

    auto const itr = state->mine.find(self->GetGUID());
    return itr != state->mine.end() ? &itr->second : nullptr;
}

void SetWalkBooked(Player* self, Point spot)
{
    if (HalionMine* mine = Mine(self))
    {
        mine->booked = spot;
        mine->walkBooked = true;
    }
}

void SetPortalUsed(Player* self, uint32 now)
{
    if (HalionMine* mine = Mine(self))
        mine->portalUseMs = now;
}

void NoteHalionHealAhead(Player* self, PredictiveHealing::HealAhead const& plan)
{
    if (PredictiveHealing::Prediction* prediction = PredictionOf(self))
        PredictiveHealing::NoteAheadCast(*prediction, self, plan);
}

void NoteHalionSpikeHeal(Player* self, PredictiveHealing::SpikeAnswer const& answer)
{
    if (PredictiveHealing::Prediction* prediction = PredictionOf(self))
        PredictiveHealing::NoteSpikeCast(*prediction, self, answer);
}

void OnHalionCleave(Creature* dragon)
{
    HalionState* state = halionStates.Find(dragon->GetInstanceId());
    if (!state || !state->startedMs)
        return;

    bool const inside = dragon->GetEntry() == NPC_TWILIGHT_HALION;
    (inside ? state->twilight : state->physical).cleaveMs = getMSTime();
}

void OnHalionSighting(Creature* creature)
{
    HalionState* state = halionStates.Find(creature->GetInstanceId());
    if (!state || !state->startedMs)
        return;

    uint32 const now = getMSTime();
    HalionSighting& sighting = state->sightings[creature->GetGUID()];
    if (!sighting.entry)
    {
        sighting.entry = creature->GetEntry();
        sighting.firstMs = now;
    }

    sighting.lastMs = now;
    sighting.phaseMask = creature->GetPhaseMask();
    sighting.at = {creature->GetPositionX(), creature->GetPositionY()};
    sighting.facing = creature->GetOrientation();
    sighting.victim = creature->GetVictim() ? creature->GetVictim()->GetGUID() : ObjectGuid::Empty;
    sighting.stacks = static_cast<uint8>(
        creature->GetAuraCount(sighting.entry == NPC_LIVING_EMBER ? SPELL_AWAKEN_FLAMES : SPELL_HALION_SCALE));
}

void ResetHalion(PlayerbotAI* botAI) { halionStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
