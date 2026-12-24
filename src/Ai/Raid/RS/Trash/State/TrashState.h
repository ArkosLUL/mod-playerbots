/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRASHSTATE_H
#define PLAYERBOTS_RSTRASHSTATE_H

#include <unordered_map>
#include <vector>

#include "ObjectGuid.h"
#include "Position.h"
#include "RSMiniboss.h"
#include "RaidObs.h"
#include "TrashCommon.h"

class Player;
class PlayerbotAI;

namespace RsTrash
{
struct FlameWave
{
    uint32 startMs = 0;
    bool answered = false;
};

struct TrashSpot
{
    Position spot;
    bool known = false;
};

struct TrashStep
{
    Position spot;
    bool urgent = false;
};

struct TrashState
{
    uint32 refreshedMs = 0;
    uint32 scanMs = 0;
    uint32 engagedMs = 0;
    uint32 heldMs = 0;
    bool packPlaced = false;
    bool commanderPlaced = false;
    std::vector<ObjectGuid> mobs;
    std::vector<ObjectGuid> split;
    ObjectGuid second;
    std::unordered_map<ObjectGuid, uint32> seenMs;
    std::unordered_map<ObjectGuid, FlameWave> waves;
    RsMiniboss::TankSeat packSeat;
    RsMiniboss::TankSeat secondSeat;
    TrashSpot packSpot;
    TrashSpot commanderSpot;
    std::unordered_map<ObjectGuid, RsMiniboss::Stand> stands;
    std::unordered_map<ObjectGuid, TrashStep> steps;
    RaidObs::ObsValue<Pack> pack{"rs.pack"};
    RaidObs::ObsValue<uint32> phase{"rs.phase"};
    RaidObs::ObsValue<uint32> alive{"rs.mobs"};
    RaidObs::ObsValue<uint32> nearCommander{"rs.near"};
    RaidObs::ObsValue<uint32> rallied{"rs.rally"};
    RaidObs::ObsValue<ObjectGuid> focus{"rs.focus"};
    RaidObs::ObsGuidMap<uint32> duty{"rs.duty"};
};

TrashState const* StateOf(Player* bot);

void TickTrash(PlayerbotAI* botAI);
void ResetTrash(PlayerbotAI* botAI);
}

#endif
