/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERWAVES_H
#define PLAYERBOTS_ICCDEATHWHISPERWAVES_H

#include "DeathwhisperState.h"

namespace IccDeathwhisper
{
void LdwUpdateWaves(Player* bot, Creature* boss, LdwState& state);
bool LdwIsAdherent(Unit* add);
bool LdwWaveAdd(LdwState const& state, Unit* add);
bool LdwLeavesWaveAdd(Player* bot, LdwState const& state, Creature* add);
int32 LdwNextWaveMs(LdwState const& state);
bool LdwTwoFanaticsDue(LdwState const& state, int32 withinMs);
Unit* LdwSecondTaunt(PlayerbotAI* botAI, char const*& spell);
}

#endif
