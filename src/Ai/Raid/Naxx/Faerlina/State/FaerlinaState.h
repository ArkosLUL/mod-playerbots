/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_FAERLINASTATE_H
#define _PLAYERBOT_FAERLINASTATE_H

#include "ObjectGuid.h"
#include "RaidObs.h"
#include "RaidRows.h"

#include <unordered_map>
#include <unordered_set>
#include <vector>

class Player;
class PlayerbotAI;

namespace NaxxFaerlina
{
enum class FrenzyPhase : uint8
{
    Calm = 1,
    Frenzy = 2,
    Embrace = 3
};

struct RainPatch
{
    RaidRows::Point at;
    uint32 seenMs = 0;
};

struct FaerlinaEncounterState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<FrenzyPhase> phase{"faerlina.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"faerlina.holder"};
    RaidObs::ObsValue<uint32> worshippers{"faerlina.worshippers"};

    RaidObs::ObsValue<uint32> embraces{"faerlina.embraces"};
    uint32 embraceMs = 0;
    RaidObs::ObsValue<bool> embraceDue{"faerlina.embracedue"};
    RaidObs::ObsValue<ObjectGuid> sacrifice{"faerlina.sacrifice"};

    RaidObs::ObsValue<ObjectGuid> priest{"faerlina.priest"};
    bool priestCasting = false;
    std::unordered_set<ObjectGuid> failedPriests;

    std::vector<RainPatch> rains;
    std::unordered_map<ObjectGuid, RaidRows::Stand> dodges;
};

FaerlinaEncounterState const& FaerlinaStateOf(Player* bot);

void TickFaerlina(PlayerbotAI* botAI);
void ResetFaerlina(PlayerbotAI* botAI);
}

#endif
