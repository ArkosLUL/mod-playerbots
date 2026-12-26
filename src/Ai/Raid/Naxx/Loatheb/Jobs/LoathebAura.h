/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_LOATHEBAURA_H
#define _PLAYERBOT_LOATHEBAURA_H

#include "LoathebFight.h"
#include <string>
#include <vector>

class Action;
class RaidSplashCache;

namespace NaxxLoatheb
{
struct LoathebEncounterState;

extern std::vector<std::string> const WINDOW_ONLY;

bool HealsNothing(Player* bot);
bool VetoLostHeal(Player* bot, Action* action, RaidSplashCache& splash);

Player* WindowPatient(Player* bot);
bool HealInWindow(Player* bot);
Player* TankToShield(Player* bot);
uint32 HealerHit(Player* bot);
bool HitAsHealer(Player* bot);

uint32 TankButton(Player* bot, char const* note);
uint32 TankSaveDue(Player* bot);
bool SaveTank(Player* bot);
bool SavesTankButtons(Player* bot);
void CallHumanTank(Player* bot);

void UpdateAura(LoathebEncounterState& state, Player* bot, uint32 now);
}

#endif
