/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANASTATE_H
#define PLAYERBOTS_RSSAVIANASTATE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "EncounterHelpers.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RSMiniboss.h"
#include "RaidObs.h"

class Player;
class PlayerbotAI;

namespace RsSaviana
{
struct SavianaState
{
    uint32 refreshedMs = 0;
    uint32 searchMs = 0;
    uint32 scanMs = 0;
    uint32 markMs = 0;
    uint32 enrageMs = 0;
    ObjectGuid boss;
    ObjectGuid stray;
    RsMiniboss::TankSeat seat;
    std::unordered_map<ObjectGuid, uint32> markedSinceMs;
    std::unordered_set<ObjectGuid> markedThisFlight;
    std::vector<EncounterHelpers::HazardCircle> hazards;
    std::unordered_map<ObjectGuid, Position> steps;
    std::unordered_map<ObjectGuid, RsMiniboss::Stand> stands;
    RaidObs::ObsValue<uint32> phase{"sav.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"sav.holder"};
    RaidObs::ObsValue<uint32> enrage{"sav.enrage"};
    RaidObs::ObsGuidMap<uint32> duty{"sav.duty"};
    RaidObs::ObsGuidMap<uint32> place{"sav.place"};
    RaidObs::ObsGuidMap<uint32> run{"sav.run"};
    RaidObs::ObsGuidSet marks{"sav.mark"};
    RaidObs::ObsGuidSet caught{"sav.caught"};
    RaidObs::ObsGuidSet yields{"sav.yield"};
};

SavianaState const* StateOf(Player* bot);

void TickSaviana(PlayerbotAI* botAI);
void ResetSaviana(PlayerbotAI* botAI);
}

#endif
