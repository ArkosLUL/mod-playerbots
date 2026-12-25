/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDFREYASTATE_H
#define PLAYERBOTS_ULDFREYASTATE_H

#include <unordered_map>

#include "Define.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidObs.h"

class Player;
class PlayerbotAI;

namespace UldFreya
{
struct FreyaArmyState
{
    uint32 ghoulMark = 0;
    uint32 scanMs = 0;
};

struct FreyaTankHealState
{
    std::unordered_map<ObjectGuid, uint32> lasherMs;
    RaidObs::ObsGuidMap<ObjectGuid> healers{"freya.healreach"};
    uint32 scanMs = 0;
};

struct FreyaBurnState
{
    RaidObs::ObsValue<uint32> stacks{"freya.stacks"};
    RaidObs::ObsValue<bool> burning{"freya.burn"};
    RaidObs::ObsValue<Position> spore{"freya.burnspore"};
    RaidObs::ObsValue<bool> apart{"freya.burnapart"};
    uint32 sporeMs = 0;
    uint32 scanMs = 0;
};

struct FreyaState
{
    FreyaArmyState army;
    FreyaTankHealState heal;
    FreyaBurnState burn;
};

FreyaArmyState const* ArmyStateOf(Player* bot);
FreyaTankHealState const* TankHealStateOf(Player* bot);
FreyaBurnState const* BurnStateOf(Player* bot);

struct FreyaHop
{
    Position spot;
    Position origin;
    uint32 sinceMs = 0;
    uint32 retryMs = 0;
};

class FreyaScan
{
public:
    explicit FreyaScan(PlayerbotAI* /*botAI*/) {}

    FreyaHop bomb;
    FreyaHop tankBomb;
    FreyaHop sunBeam;
    FreyaHop sunbeam;
    FreyaHop fury;
    FreyaHop kite;
    FreyaHop blast;
    FreyaHop campBlast;
    FreyaHop heldPack;
    FreyaHop gift;
    FreyaHop tankHeal;
    FreyaHop army;
    FreyaHop home;

    ObjectGuid seenGift;
    uint32 giftSeenMs = 0;
    ObjectGuid filledGift;
    ObjectGuid walkCutGift;

    ObjectGuid seenSnaplasher;
    uint32 snaplasherSeenMs = 0;
    bool snaplasherShed = false;

    ObjectGuid parkedSpore;
    Position burnSpore;
    Position burnStand;
};

FreyaScan& MemoryOf(Player* bot);
void TickFreya(PlayerbotAI* botAI);
}

#endif
