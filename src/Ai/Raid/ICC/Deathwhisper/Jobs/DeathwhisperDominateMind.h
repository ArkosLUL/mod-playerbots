/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERDOMINATEMIND_H
#define PLAYERBOTS_ICCDEATHWHISPERDOMINATEMIND_H

#include <vector>

#include "DeathwhisperState.h"

namespace IccDeathwhisper
{
struct LdwSplashVictim
{
    Position pos;
    uint32 cycloneMs;
};

void LdwUpdateCcDuties(PlayerbotAI* botAI, LdwState& state);
Unit* LdwCcDuty(PlayerbotAI* botAI, char const*& spell, bool& waiting);
void LdwLeaveFormFor(PlayerbotAI* botAI, char const* spell);
std::vector<LdwSplashVictim> LdwSplashVictims(PlayerbotAI* botAI);
char const* LdwSplashStopDue(PlayerbotAI* botAI);
bool LdwStopSplash(PlayerbotAI* botAI);
}

#endif
