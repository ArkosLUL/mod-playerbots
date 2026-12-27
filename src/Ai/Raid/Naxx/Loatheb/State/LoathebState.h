/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_LOATHEBSTATE_H
#define _PLAYERBOT_LOATHEBSTATE_H

#include "ObjectGuid.h"
#include "RaidGeometry.h"
#include "RaidObs.h"
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Player;
class PlayerbotAI;

namespace NaxxLoatheb
{
enum class SeatGroup : uint8
{
    None = 0,
    A = 1,
    B = 2,
    C = 3
};

struct SporeTrack
{
    ObjectGuid guid;
    SeatGroup due = SeatGroup::None;
    uint32 seenMs = 0;
    ObjectGuid leader;
    RaidRows::Point lead;
    bool open = false;
};

struct LoathebEncounterState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<ObjectGuid> holder{"loatheb.holder"};

    RaidObs::ObsValue<uint32> auras{"loatheb.auras"};
    uint32 auraMs = 0;
    RaidObs::ObsValue<uint32> coveredAura{"loatheb.covered"};

    RaidObs::ObsValue<uint32> dooms{"loatheb.dooms"};
    uint32 doomMs = 0;
    RaidObs::ObsValue<ObjectGuid> doomSaver{"loatheb.doom.saver"};
    uint32 savedDoom = 0;

    std::unordered_map<ObjectGuid, SeatGroup> seats;
    std::unordered_set<ObjectGuid> buffed;

    std::vector<SporeTrack> spores;
    std::unordered_map<SeatGroup, uint32> lastSpore;
    uint32 feeds = 0;
    RaidObs::ObsValue<uint32> sporeCount{"loatheb.spores"};
    RaidObs::ObsValue<SeatGroup> due{"loatheb.spore.due"};
    RaidObs::ObsValue<ObjectGuid> leader{"loatheb.spore.leader"};
    RaidObs::ObsValue<bool> open{"loatheb.spore.open"};

    RaidObs::ObsValue<bool> heroismFree{"loatheb.heroism.free"};
};

LoathebEncounterState const& LoathebStateOf(Player* bot);
uint32 FightMs(Player* bot);
SeatGroup SeatOf(Player* bot, Player* member);

void TickLoatheb(PlayerbotAI* botAI);
void ResetLoatheb(PlayerbotAI* botAI);
}

#endif
