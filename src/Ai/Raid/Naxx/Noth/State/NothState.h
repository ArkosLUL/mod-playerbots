/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_NOTHSTATE_H
#define _PLAYERBOT_NOTHSTATE_H

#include "ObjectGuid.h"
#include "RaidObs.h"
#include <unordered_set>
#include <vector>

class Player;
class PlayerbotAI;

namespace NaxxNoth
{
enum class Phase : uint8
{
    None = 0,
    Ground = 1,
    Balcony = 2
};

struct KickTrack
{
    ObjectGuid guardian;
    ObjectGuid kicker;
    uint32 askedMs = 0;
    std::unordered_set<ObjectGuid> asked;
};

struct NothEncounterState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<Phase> phase{"noth.phase"};
    uint32 phaseMs = 0;
    RaidObs::ObsValue<uint32> balconies{"noth.balconies"};
    RaidObs::ObsValue<ObjectGuid> holder{"noth.holder"};

    RaidObs::ObsValue<uint32> blinks{"noth.blinks"};
    uint32 blinkMs = 0;
    uint32 blinkDueMs = 0;
    uint32 tankHitsMs = 0;
    bool settled = false;
    RaidObs::ObsValue<bool> blinkHold{"noth.blink.hold"};

    RaidObs::ObsValue<uint32> cursed{"noth.cursed"};

    std::vector<KickTrack> kicks;
    RaidObs::ObsValue<uint32> guardianCasts{"noth.guardian.casts"};
    RaidObs::ObsValue<ObjectGuid> kicker{"noth.kicker"};

    RaidObs::ObsValue<bool> burstHeld{"noth.burst.held"};
};

NothEncounterState const& NothStateOf(Player* bot);
uint32 FightMs(Player* bot);
uint32 BlinkAgeMs(Player* bot);

void TickNoth(PlayerbotAI* botAI);
void ResetNoth(PlayerbotAI* botAI);
}

#endif
