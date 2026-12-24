/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANASTATE_H
#define PLAYERBOTS_RSSAVIANASTATE_H

#include "ObjectGuid.h"
#include "RaidObs.h"

class Player;
class PlayerbotAI;

namespace RsSaviana
{
struct SavianaState
{
    uint32 refreshedMs = 0;
    uint32 probedMs = 0;
    RaidObs::ObsGuidMap<uint32> beaconSlots{"sav.beacon"};
    RaidObs::ObsGuidMap<uint32> meleeSlots{"sav.airslot"};
    RaidObs::ObsValue<uint32> phase{"sav.phase"};
    RaidObs::ObsValue<bool> levitating{"sav.levitating"};
    RaidObs::ObsValue<ObjectGuid> holder{"sav.holder"};
};

SavianaState const* StateOf(Player* bot);
int BeaconSlotOf(Player* member);
int MeleeSlotOf(Player* member);

void ClaimBeaconSlot(Player* self, int slot);
void ReleaseBeaconSlot(Player* self);
void ClaimMeleeSlot(Player* self, int slot);
void ReleaseMeleeSlot(Player* self);

void TickSaviana(PlayerbotAI* botAI);
void ResetSaviana(PlayerbotAI* botAI);
}

#endif
