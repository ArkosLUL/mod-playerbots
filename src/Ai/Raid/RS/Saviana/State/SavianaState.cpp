/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SavianaState.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "SavianaStateWrite.h"
#include "Timer.h"

namespace RsSaviana
{
RaidInstanceState<SavianaState> savianaStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;

SavianaState* FindState(Player* bot)
{
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return nullptr;

    return savianaStates.Find(bot->GetInstanceId());
}
}

SavianaState const* StateOf(Player* bot)
{
    SavianaState const* state = FindState(bot);
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? state : nullptr;
}

void ResetSaviana(PlayerbotAI* botAI) { savianaStates.Reset(botAI->GetBot()->GetInstanceId()); }

namespace
{
int SlotIn(RaidObs::ObsGuidMap<uint32> const& slots, ObjectGuid guid)
{
    auto it = slots.find(guid);
    return it != slots.end() ? static_cast<int>(it->second) - 1 : -1;
}
}

int BeaconSlotOf(Player* member)
{
    SavianaState const* state = StateOf(member);
    return state ? SlotIn(state->beaconSlots, member->GetGUID()) : -1;
}

int MeleeSlotOf(Player* member)
{
    SavianaState const* state = StateOf(member);
    return state ? SlotIn(state->meleeSlots, member->GetGUID()) : -1;
}

void ClaimBeaconSlot(Player* self, int slot)
{
    if (SavianaState* state = FindState(self))
        state->beaconSlots.Set(self->GetGUID(), static_cast<uint32>(slot) + 1);
}

void ReleaseBeaconSlot(Player* self)
{
    if (SavianaState* state = FindState(self))
        state->beaconSlots.erase(self->GetGUID());
}

void ClaimMeleeSlot(Player* self, int slot)
{
    if (SavianaState* state = FindState(self))
        state->meleeSlots.Set(self->GetGUID(), static_cast<uint32>(slot) + 1);
}

void ReleaseMeleeSlot(Player* self)
{
    if (SavianaState* state = FindState(self))
        state->meleeSlots.erase(self->GetGUID());
}
}
