/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKSIDETANKS_H
#define PLAYERBOTS_TOCANUBARAKSIDETANKS_H

#include "AnubarakWalks.h"

namespace ToCAnubarak
{
void TrackNearHolds(Player* bot, AnubarakState& state, uint32 now);
Position GetAnubarakSideTankHold(Player* bot, uint8 side);
Position GetAnubarakSideTankRest(Player* bot, uint8 side);

bool AnubarakSideTankAoeDue(Player* bot);
bool CastAnubarakSideTankAoe(Player* bot);
bool AnubarakSideTankAreaAllowed(Player* bot, std::string const& spell, Unit* target, bool area);

bool AnubarakSideTankHolds(Player* bot);
bool AnubarakSideTankDefensiveDue(Player* bot);
bool AnubarakSideTankKeepsLongDefensives(Player* bot);
bool AnubarakSideTankKeepsDefensive(Player* bot, uint32 spellId);
bool AnubarakSideTankBusy(Player* player);
bool AnubarakSideTankSwarmLeash(Player* bot);

bool AnubarakBurrowerPickupDue(Player* bot);
bool HoldAnubarakBurrowers(AnubarakHoldAction& act, Player* bot);
bool AnubarakSideTankReadyDue(Player* bot);
bool ReadyAnubarakSideTank(AnubarakHoldAction& act, Player* bot);
bool AnubarakScarabPickupDue(Player* bot);
bool PickUpAnubarakScarab(RaidRows::RaidTankAction& act, Player* bot);
}

#endif
