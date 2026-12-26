/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GROBBULUSSLIMES_H
#define _PLAYERBOT_GROBBULUSSLIMES_H

#include "GrobbulusFight.h"

namespace NaxxGrobbulus
{
Unit* GrobbulusTarget(Player* bot);
bool PicksTarget(Player* bot);
bool HoldsSlime(Player* bot);
bool LeavesTaunts(Player* bot);

uint32 SprayButton(Player* bot, char const* note);
}

#endif
