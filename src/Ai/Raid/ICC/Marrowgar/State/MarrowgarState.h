/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMARROWGARSTATE_H
#define PLAYERBOTS_ICCMARROWGARSTATE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "MarrowgarCommon.h"
#include "ObjectGuid.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"

namespace IccMarrowgar
{
enum class StandKind : uint8
{
    Tank,
    Pull,
    Round,
    OffTank,
    Inner,
    Bait,
    Anchor
};

struct Stand
{
    StandKind kind = StandKind::Tank;
    Position raw;
    Position spot;
    Position boss;
    bool held = false;
    bool parked = false;
    bool waiting = false;
    bool storm = false;
};

struct Head
{
    ObjectGuid guid;
    Position last;
    uint32 firstSeenMs = 0;
    uint32 lastMoveMs = 0;
};

struct LmState
{
    bool engaged = false;
    uint32 engageMs = 0;

    ObjectGuid boss;
    uint32 bossScanMs = 0;
    bool bossScanned = false;
    Position bossLast;
    uint32 bossMovedMs = 0;
    bool bossTracked = false;

    uint32 rosterMs = 0;
    bool rosterBuilt = false;
    RaidObs::ObsGuidMap<uint8> duty{"lm.duty"};
    RaidObs::ObsGuidMap<uint8> anchor{"lm.anchor"};
    std::vector<ObjectGuid> offTanks;
    std::vector<ObjectGuid> inner;
    std::vector<ObjectGuid> baits;

    bool pulling = false;
    bool recentreDue = false;
    Position pull;
    uint32 pulls = 0;

    bool sliceArmed = false;
    uint32 sliceOpenMs = 0;
    uint32 sliceWindow = 0;
    std::unordered_map<ObjectGuid, uint32> defensiveWindow;
    uint32 humanCallWindow = 0;

    bool stormArmed = false;
    uint32 stormStartMs = 0;
    uint32 stormLandMs = 0;

    RaidObs::ObsGuidMap<uint8> cover{"lm.cover"};
    bool coverArmed = false;
    uint32 coverNext = 0;
    uint8 coverSpent = 0;
    ObjectGuid coverHolder;
    uint32 coverStartMs = 0;

    uint32 hazardMs = 0;
    bool hazardScanned = false;
    std::vector<Head> heads;
    std::vector<Position> circles;
    Position notedCross;
    bool crossNoted = false;

    uint32 spikeMs = 0;
    bool spikesRead = false;
    std::vector<ObjectGuid> spikes;
    std::vector<bool> spikeFar;
    std::vector<bool> spikeHealer;
    std::vector<ObjectGuid> rangedDps;

    RaidObs::ObsGuidSet brake{"lm.brake"};

    std::unordered_map<ObjectGuid, Stand> stands;
};

struct LmRoster
{
    Player* mainTank = nullptr;
    std::vector<Player*> bots;
    std::vector<Player*> tanks;
    std::vector<Player*> ranged;
    std::vector<Player*> baits;
};

LmRoster ReadLmRoster(Player* bot);
LmState const* LiveState(PlayerbotAI* botAI);
LmState const* LmStateOf(Player* player);
bool BossSettled(LmState const& state, uint32 now);
uint8 DutyOf(LmState const& state, ObjectGuid guid);
uint8 AnchorOf(LmState const& state, ObjectGuid guid);
int32 UntilMs(uint32 when, uint32 now);
bool InSliceWindow(LmState const& state, uint32 now);
bool SlicingNow(LmState const& state, uint32 now);
Creature* GetLmBoss(PlayerbotAI* botAI);
void NoteLmTankDefensive(PlayerbotAI* botAI);
bool IsLmRtiUnchecked(PlayerbotAI* botAI);
void TickLmEncounter(PlayerbotAI* botAI);
void ResetLmEncounter(PlayerbotAI* botAI);
}

#endif
