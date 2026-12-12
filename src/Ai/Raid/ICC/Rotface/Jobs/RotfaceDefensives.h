/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCROTFACEDEFENSIVES_H
#define PLAYERBOTS_ICCROTFACEDEFENSIVES_H

#include "Define.h"
#include "RotfaceState.h"

namespace IccRotface
{
void CallHumanTank(RfState& st, Player* sender, Creature* boss, uint32 now);
uint32 GetRfTankDefensive(PlayerbotAI* botAI, char const* noteKind);
uint32 GetRfInfectedDefensive(PlayerbotAI* botAI);
bool IsRfRunicPowerHeld(PlayerbotAI* botAI, uint32 spellId);
bool IsRfTankDefensiveHeld(PlayerbotAI* botAI);
}

#endif
