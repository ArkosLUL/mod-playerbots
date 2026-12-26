/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_KELTHUZADINTERRUPTS_H
#define _PLAYERBOT_KELTHUZADINTERRUPTS_H

#include "KelthuzadFight.h"
#include <string>

namespace NaxxKelthuzad
{
extern std::vector<std::string> const CLASS_INTERRUPTS;

uint32 InterruptDue(Player* bot);
bool Interrupt(Player* bot);

void UpdateInterrupter(KelthuzadEncounterState& state, Player* bot, uint32 now);
}

#endif
