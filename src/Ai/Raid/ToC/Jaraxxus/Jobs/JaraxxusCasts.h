/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJARAXXUSCASTS_H
#define PLAYERBOTS_TOCJARAXXUSCASTS_H

#include "JaraxxusCommon.h"

namespace ToCJaraxxus
{
bool InterruptsFelFireball(Player* bot);
bool InterruptFelFireball(Player* bot);

uint32 NetherPowerStacks(Player* bot);
bool RemovesNetherPower(Player* bot);
bool RemoveNetherPower(Player* bot);

uint32 AbsorbLeft(Unit* target);
Player* IncinerateTarget(Player* bot);
bool CanHealIncinerate(Player* bot);
bool HealIncinerate(Player* bot);
}

#endif
