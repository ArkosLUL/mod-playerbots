/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_NOTHBLINK_H
#define _PLAYERBOT_NOTHBLINK_H

#include "NothFight.h"
#include "NothState.h"

class Action;
class RaidSplashCache;

namespace NaxxNoth
{
bool HoldsFire(Player* bot);
bool VetoBossHit(Player* bot, Action* action, RaidSplashCache& splash);

uint32 BlinkTaunt(Player* bot);
bool TauntBack(Player* bot);

bool RedirectDue(Player* bot);
Unit* RedirectDump(Player* bot);

bool Crippled(Player* player);
Player* MassDispelCenter(Player* bot);
Player* TankToCleanse(Player* bot);

void StartBlinkClock(NothEncounterState& state, Creature* boss, uint32 now);
void UpdateBlink(NothEncounterState& state, Player* bot, uint32 now);

inline constexpr uint32 SPELL_MASS_DISPEL = 32375;
inline constexpr uint32 SPELL_CLEANSE = 4987;
}

#endif
