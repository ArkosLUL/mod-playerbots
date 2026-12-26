/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_RAZUVIOUSSTATE_H
#define _PLAYERBOT_RAZUVIOUSSTATE_H

#include "ObjectGuid.h"
#include "RaidObs.h"

class Player;
class PlayerbotAI;

namespace NaxxRazuvious
{
inline constexpr std::size_t SEATS = 2;

struct RazuviousState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<ObjectGuid> holder{"razuvious.holder"};
    RaidObs::ObsValue<bool> opened{"razuvious.opened"};

    RaidObs::ObsValue<ObjectGuid> first{"razuvious.first"};
    RaidObs::ObsValue<ObjectGuid> second{"razuvious.second"};
    RaidObs::ObsValue<ObjectGuid> firstStudy{"razuvious.firststudy"};
    RaidObs::ObsValue<ObjectGuid> secondStudy{"razuvious.secondstudy"};
    RaidObs::ObsValue<ObjectGuid> turn{"razuvious.turn"};
    RaidObs::ObsValue<uint32> playerSeats{"razuvious.playerseats"};
    uint32 playerSeatsMs = 0;

    RaidObs::ObsGuidSet studyHealers{"razuvious.studyhealer"};
    RaidObs::ObsValue<ObjectGuid> knifeHealer{"razuvious.knifehealer"};

    RaidObs::ObsValue<ObjectGuid>& Controller(std::size_t seat) { return seat ? second : first; }
    RaidObs::ObsValue<ObjectGuid> const& Controller(std::size_t seat) const { return seat ? second : first; }
    RaidObs::ObsValue<ObjectGuid>& Study(std::size_t seat) { return seat ? secondStudy : firstStudy; }
    RaidObs::ObsValue<ObjectGuid> const& Study(std::size_t seat) const { return seat ? secondStudy : firstStudy; }
};

RazuviousState const& RazuviousStateOf(Player* bot);

void TickRazuvious(PlayerbotAI* botAI);
void ResetRazuvious(PlayerbotAI* botAI);
}

#endif
