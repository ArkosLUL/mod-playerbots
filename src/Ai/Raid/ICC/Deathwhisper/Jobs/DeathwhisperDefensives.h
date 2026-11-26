/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERDEFENSIVES_H
#define PLAYERBOTS_ICCDEATHWHISPERDEFENSIVES_H

#include "DeathwhisperState.h"

namespace IccDeathwhisper
{
void CallHumanTanks(PlayerbotAI* botAI, Creature* boss, LdwState& state);
uint32 LdwTankDefensive(PlayerbotAI* botAI);
}

#endif
