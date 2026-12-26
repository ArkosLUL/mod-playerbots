/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_THADDIUSCHARGES_H
#define _PLAYERBOT_THADDIUSCHARGES_H

#include "ThaddiusFight.h"

class Action;
class RaidSplashCache;

namespace NaxxThaddius
{
struct ThaddiusEncounterState;

std::optional<Stand> ChargeCamp(Player* bot);
bool HoldsCamp(Player* bot);
void NoteCamp(Player* bot);

bool VetoLateCast(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoEarlyBurst(Player* bot, Action* action, RaidSplashCache& splash);

void UpdateCharges(ThaddiusEncounterState& state, Player* bot);
}

#endif
