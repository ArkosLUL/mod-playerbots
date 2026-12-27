/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_NAXXHOLD_H
#define _PLAYERBOT_NAXXHOLD_H

#include "RaidObs.h"
#include <functional>

class Action;
class Player;
class RaidSplashCache;
class SpellInfo;
class Unit;

namespace Naxxramas
{
SpellInfo const* SpellOf(Player* bot, Action* action, RaidSplashCache& splash);

void StopDamage(Player* bot, Unit* held);
bool DamagesHeld(Player* bot, Action* action, RaidSplashCache& splash, Unit* held);
bool HelpsLowAlly(Player* bot, Unit* patient);

bool OverThreat(Player* bot, Unit* target, Player* rival, bool braked);
void UpdateBraked(RaidObs::ObsGuidSet& braked, Player* bot, Unit* held, Player* rival,
                  std::function<bool(Player*)> const& brakes);
}

#endif
