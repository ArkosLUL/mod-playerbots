/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SARTHARIONREALM_H
#define _PLAYERBOT_SARTHARIONREALM_H

#include "SartharionCommon.h"

namespace OsSartharion
{
struct SartharionEncounterState;

bool TwilightRealmWorthEntering(Player* bot);
bool PortalSquadMember(Player* bot);
bool PlatformHealer(Player* member);
bool LastPlatformHealer(Player* bot);
bool TwilightAddsAlive(Player* bot);
bool TwilightRealmWaveWait(Player* bot);

void ElectPortalSquad(SartharionEncounterState& state, Player* bot);
}

#endif
