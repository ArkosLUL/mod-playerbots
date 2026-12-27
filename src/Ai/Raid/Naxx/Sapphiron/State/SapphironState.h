/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SAPPHIRONSTATE_H
#define _PLAYERBOT_SAPPHIRONSTATE_H

#include "NaxxLead.h"
#include "ObjectGuid.h"
#include "RaidObs.h"
#include "RaidRows.h"
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Player;
class PlayerbotAI;

namespace NaxxSapphiron
{
enum class SapphironPhase : uint8
{
    Ground = 1,
    WalkHome = 2,
    Bolts = 3,
    Hide = 4,
    Landing = 5
};

enum class BreathCover : uint8
{
    Open = 1,
    Hidden = 2,
    Attacking = 3,
    Frozen = 4
};

struct IceBlock
{
    ObjectGuid guid;
    RaidRows::Point at;
    uint32 seenMs = 0;
    float coversTo = 0.0f;
};

struct SapphironEncounterState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<SapphironPhase> phase{"sapphiron.phase"};
    uint32 phaseMs = 0;
    uint32 flightMs = 0;
    RaidObs::ObsValue<uint32> flights{"sapphiron.flights"};
    RaidObs::ObsValue<ObjectGuid> holder{"sapphiron.holder"};
    Naxxramas::TankLead lead{"sapphiron.opened", "sapphiron.braked"};
    RaidObs::ObsValue<bool> burstHeld{"sapphiron.bursthold"};

    std::vector<IceBlock> blocks;
    RaidObs::ObsValue<uint32> blocksUp{"sapphiron.blocks"};
    bool lastBoltCast = false;
    std::unordered_set<ObjectGuid> leavesEarly;
    RaidObs::ObsGuidMap<BreathCover> cover{"sapphiron.cover"};
    RaidObs::ObsValue<ObjectGuid> raidSaver{"sapphiron.raidsaver"};

    std::vector<RaidRows::Point> chills;
    std::unordered_map<ObjectGuid, RaidRows::Stand> chillSteps;
};

SapphironEncounterState const& SapphironStateOf(Player* bot);

void TickSapphiron(PlayerbotAI* botAI);
void ResetSapphiron(PlayerbotAI* botAI);
}

#endif
