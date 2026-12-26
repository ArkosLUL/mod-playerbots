/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GOTHIKSTATE_H
#define _PLAYERBOT_GOTHIKSTATE_H

#include "ObjectGuid.h"
#include "RaidObs.h"
#include "RaidRows.h"
#include <unordered_map>
#include <unordered_set>

class Player;
class PlayerbotAI;

namespace NaxxGothik
{
enum class Phase : uint8
{
    None = 0,
    Waves = 1,
    Down = 2
};

struct GothikState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<Phase> phase{"gothik.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"gothik.holder"};

    RaidObs::ObsValue<bool> gateOpen{"gothik.gate"};
    uint32 gateOpenMs = 0;
    RaidObs::ObsValue<bool> pile{"gothik.pile"};

    RaidRows::Point bossAt;
    RaidObs::ObsValue<uint32> landings{"gothik.landings"};
    uint32 landedMs = 0;
    RaidObs::ObsValue<bool> deadSide{"gothik.deadside"};
    RaidObs::ObsValue<bool> north{"gothik.north"};
    RaidObs::ObsValue<bool> addsFirst{"gothik.addsfirst"};

    RaidObs::ObsValue<ObjectGuid> kicker{"gothik.kicker"};
    uint32 askedMs = 0;
    std::unordered_set<ObjectGuid> asked;

    std::unordered_map<ObjectGuid, ObjectGuid> picks;
};

GothikState const& GothikStateOf(Player* bot);

void TickGothik(PlayerbotAI* botAI);
void ResetGothik(PlayerbotAI* botAI);
}

#endif
