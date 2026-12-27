/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_NAXXLEAD_H
#define _PLAYERBOT_NAXXLEAD_H

#include "ObjectGuid.h"
#include "RaidObs.h"
#include <vector>

class Action;
class Player;
class RaidSplashCache;
class Unit;

namespace Naxxramas
{
struct TankLead
{
    TankLead(char const* openedProbe, char const* brakedProbe) : opened(openedProbe), braked(brakedProbe) {}

    std::vector<ObjectGuid> tanks;
    uint32 heldSinceMs = 0;
    bool early = false;
    RaidObs::ObsValue<bool> opened;
    RaidObs::ObsGuidSet braked;
};

bool HasGrip(Player* tank, Unit* boss);

void UpdateLead(TankLead& lead, Player* bot, Unit* boss, std::vector<Player*> const& tanks, uint32 fightMs);
void UpdateLead(TankLead& lead, Player* bot, Unit* boss, Player* tank, uint32 fightMs);

bool AwaitsLead(TankLead const& lead, Player* bot);
void KeepLead(TankLead const& lead, Player* bot, Unit* boss);
bool BreaksLead(TankLead const& lead, Player* bot, Action* action, RaidSplashCache& splash, Unit* boss);
bool HealsEarly(TankLead const& lead, Player* bot, Action* action, RaidSplashCache& splash, Unit* boss);
}

#endif
