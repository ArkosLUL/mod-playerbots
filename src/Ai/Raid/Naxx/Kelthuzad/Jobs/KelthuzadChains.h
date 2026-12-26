/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_KELTHUZADCHAINS_H
#define _PLAYERBOT_KELTHUZADCHAINS_H

#include "KelthuzadFight.h"

namespace NaxxKelthuzad
{
bool Controls(Player* bot);
bool ServesHim(Player* bot);
Unit* ControlDue(Player* bot);
bool ControlChained(Player* bot);
std::optional<Stand> ControlStand(Player* bot);
bool VetoFriendlyFire(Player* bot, Action* action, RaidSplashCache& splash);

void UpdateChainsClock(KelthuzadEncounterState& state, Player* bot, uint32 now);
void UpdateControl(KelthuzadEncounterState& state, Player* bot, uint32 now);
}

#endif
