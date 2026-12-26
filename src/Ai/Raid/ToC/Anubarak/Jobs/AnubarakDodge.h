/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKDODGE_H
#define PLAYERBOTS_TOCANUBARAKDODGE_H

#include "AnubarakWalks.h"

namespace ToCAnubarak
{
struct SpikeDodgeReach
{
    float danger;
    float clearance;
    float lane;
    float laneClearance;
};

bool AnubarakSpikeLaneCrosses(Player* bot, Position const& spot);
bool AnubarakSpikeReachesFirst(Player* bot, Position const& spot, bool backwards = false);

bool AnubarakSpikeDangerAt(Player* bot, Position const& at);
bool AnubarakSpikeNearby(Player* bot);
bool AvoidAnubarakSpike(RaidWalkAction& legs, Player* bot);
DodgeHold const* GetAnubarakDodgeHold(Player* bot);
bool IsAnubarakDodgeHeld(Player* bot);
bool AnubarakWalkClearOfSpike(Player* bot, Position const& to);

SpikeDodgeReach DodgeReach(Player* bot, Creature* spike);
Position DodgeHome(Player* bot);
}

#endif
