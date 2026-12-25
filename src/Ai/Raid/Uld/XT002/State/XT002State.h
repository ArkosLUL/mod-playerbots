/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDXT002STATE_H
#define PLAYERBOTS_ULDXT002STATE_H

#include <unordered_map>

#include "Define.h"
#include "ObjectGuid.h"
#include "RaidObs.h"

class Player;
class PlayerbotAI;

namespace UldXT002
{
struct XT002BuffTankState
{
    RaidObs::ObsValue<ObjectGuid> tank{"xt002.buffs"};
    ObjectGuid candidate;
    uint32 candidateSinceMs = 0;
    uint32 lastAskedMs = 0;
};

struct XT002BombHealState
{
    RaidObs::ObsGuidMap<ObjectGuid> healers{"xt002.bombheal"};
    RaidObs::ObsGuidSet inReach{"xt002.bombnear"};
};

struct XT002Mine
{
    bool parked = false;
    uint32 bombSeenMs = 0;
    uint32 homePullRefusedMs = 0;
};

struct XT002State
{
    XT002BuffTankState buffTank;
    RaidObs::ObsGuidSet braked{"xt002.brake"};
    RaidObs::ObsGuidSet homeWalk{"xt002.homewalk"};
    XT002BombHealState bombHeal;
    std::unordered_map<ObjectGuid, XT002Mine> mine;
    uint32 refreshMs = 0;
};

using XT002Latch = RaidObs::ObsGuidSet XT002State::*;

XT002State const* StateOf(Player* bot);
XT002Mine& MineOf(Player* bot);
bool Latched(Player* bot, XT002Latch latch);
bool Relatch(Player* bot, XT002Latch latch, bool on);
void TickXT002(PlayerbotAI* botAI);
}

#endif
