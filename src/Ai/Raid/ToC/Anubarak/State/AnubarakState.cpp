/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakState.h"

#include "AnubarakCommon.h"
#include "AnubarakDodge.h"
#include "AnubarakSpheres.h"
#include "AnubarakStateWrite.h"
#include "Creature.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Timer.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
namespace
{
constexpr uint32 ANUBARAK_STATE_STALE_MS = 1000;

bool Fresh(MsMemo const& memo) { return memo.valid && getMSTimeDiff(memo.ms, getMSTime()) <= ANUBARAK_STATE_STALE_MS; }

AnubarakState* InstanceState(Player* player)
{
    return InToCInstance(player) ? anubarakStates.Find(player->GetInstanceId()) : nullptr;
}

AnubarakState* LiveState(Player* bot)
{
    if (!InToCInstance(bot) || !AnubarakEngaged(bot) || !GetAnubarak(bot))
        return nullptr;

    AnubarakState* state = InstanceState(bot);
    return state && Fresh(state->phaseMemo) ? state : nullptr;
}
}

RaidInstanceState<AnubarakState> anubarakStates;

AnubarakState const* StateOf(Player* bot) { return LiveState(bot); }

AnubarakState const* LatchesOf(Player* player)
{
    if (player && AiOf(player))
        return StateOf(player);

    AnubarakState const* state = InstanceState(player);
    return state && Fresh(state->phaseMemo) ? state : nullptr;
}

AnubarakState const* SweepOf(Player* bot)
{
    AnubarakState const* state = InstanceState(bot);
    return state && Fresh(state->sweepMemo) ? state : nullptr;
}

AnubarakMine* Mine(Player* self)
{
    AnubarakState* state = InstanceState(self);
    return state ? &state->mine[self->GetGUID()] : nullptr;
}

AnubarakMine const* MineOf(Player* self)
{
    AnubarakState const* state = InstanceState(self);
    return state ? Known(state->mine, self->GetGUID()) : nullptr;
}

void SetAnubarakDodgeHold(Player* bot, Position const& spot)
{
    AnubarakState* state = LiveState(bot);
    if (!state || !GetPursuingSpike(bot))
        return;

    Player* kiter = GetSpikeTarget(bot);
    DodgeHold& hold = state->mine[bot->GetGUID()].dodgeHold.emplace();
    hold.spot = spot;
    hold.home = DodgeHome(bot);
    hold.kiter = kiter ? kiter->GetGUID() : ObjectGuid::Empty;
    hold.setMs = getMSTime();
    hold.arrived = false;
}

bool ClaimAnubarakChamberTrigger(Player* bot)
{
    if (!InToCInstance(bot))
        return false;

    AnubarakState& state = anubarakStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (state.chamberTriggerSent && getMSTimeDiff(state.chamberTriggerMs, now) < ANUBARAK_CHAMBER_TRIGGER_RESEND_MS)
        return false;

    state.chamberTriggerSent = true;
    state.chamberTriggerMs = now;
    return true;
}

void ClearAnubarakDrag(Player* bot)
{
    AnubarakMine* mine = Mine(bot);
    if (mine && mine->drag.valid && mine->drag.tank == bot->GetGUID())
        mine->drag = DragLegLatch();
}

void NoteAnubarakStopFailed(Player* bot, char const* spell)
{
    AnubarakState* state = LiveState(bot);
    if (!state)
        return;

    AnubarakMine& mine = state->mine[bot->GetGUID()];
    mine.stopFailed = true;
    mine.stopFailedMs = getMSTime();
    state->strikeMemo.valid = false;
    RaidObs::Note(bot, "anub.stopfail", spell);
}

void TrackAnubarakGripCast(Player* bot, Creature* sphere, uint8 side)
{
    AnubarakState* state = sphere && side < 2 ? LiveState(bot) : nullptr;
    if (!state)
        return;

    state->dutyMemo.valid = false;
    GripCast& cast = state->grips[side];
    GripRelay& relay = state->relays[side];
    bool const relayLink = relay.dk == bot->GetGUID() && cast.valid && cast.landed && cast.sphere == sphere->GetGUID();
    cast.prevDk = relayLink ? cast.dk : ObjectGuid::Empty;
    cast.prevFrom = relayLink ? cast.from : Position();
    cast.relayLink = relayLink;
    cast.valid = true;
    cast.dk = bot->GetGUID();
    cast.sphere = sphere->GetGUID();
    cast.castMs = getMSTime();
    cast.from = bot->GetPosition();
    cast.landed = false;
    cast.startDist = bot->GetExactDist(sphere);
    state->needs[side].gripFailed = false;

    if (relay.dk == bot->GetGUID())
    {
        relay = GripRelay();
        RaidObs::NoteDerived(bot, "anub.relay", "cast");
    }

    RefreshDuties(bot, state);
}

void NoteAnubarakHealAhead(Player* bot, PredictiveHealing::HealAhead const& plan)
{
    if (AnubarakState* state = LiveState(bot))
        PredictiveHealing::NoteAheadCast(state->prediction, bot, plan);
}

void NoteAnubarakSpikeHeal(Player* bot, PredictiveHealing::SpikeAnswer const& answer)
{
    if (AnubarakState* state = LiveState(bot))
        PredictiveHealing::NoteSpikeCast(state->prediction, bot, answer);
}
}
