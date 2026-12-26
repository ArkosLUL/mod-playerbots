/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKSTANDS_H
#define PLAYERBOTS_TOCANUBARAKSTANDS_H

#include "AnubarakWalks.h"

namespace ToCAnubarak
{
struct AnubarakBurrowerLead
{
    Player* tank = nullptr;
    bool walk = false;
    Position to;

    explicit operator bool() const { return tank != nullptr; }
};

AnubarakBurrowerLead GetAnubarakBurrowerLead(Player* bot);
bool AnubarakBurrowerLeadDue(Player* bot);
bool LeadAnubarakBurrower(RaidWalkAction& legs, Player* bot);

bool AnubarakPermafrostStepDue(Player* bot);
bool LeaveAnubarakPermafrost(RaidWalkAction& legs, Player* bot);
bool AnubarakStepBehindOnIce(Player* bot);
Position GetAnubarakPatchSafeLeg(Player* bot, Position const& to);

bool AnubarakScarabKiteDue(Player* bot);
bool KiteAnubarakScarab(RaidWalkAction& legs, Player* bot);

bool GetAnubarakGatherSpot(Player* bot, Position& out);
bool AnubarakGathers(Player* bot);
bool AnubarakGatherDue(Player* bot);
bool GatherForAnubarak(RaidWalkAction& legs, Player* bot);

bool GetAnubarakHealerStand(Player* bot, Position& out);
bool AnubarakHealerStandApplies(Player* bot);
bool AnubarakHealerStandDue(Player* bot);
bool WalkToAnubarakHealerStand(RaidWalkAction& legs, Player* bot);
bool AnubarakRangedStandApplies(Player* bot);
bool AnubarakRangedStandDue(Player* bot);
bool WalkToAnubarakRangedStand(RaidWalkAction& legs, Player* bot);
void RefreshBehind(Player* bot, AnubarakState& state);
}

#endif
