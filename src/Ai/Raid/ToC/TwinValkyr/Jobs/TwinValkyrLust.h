/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRLUST_H
#define PLAYERBOTS_TOCTWINVALKYRLUST_H

#include "RaidBurstWindow.h"

class Player;

namespace ToCTwinValkyr
{
bool HoldsBurst(Player* bot);
bool LustAtHand(Player* bot);
}

RaidBurstWindow ToCTwinValkyrBurstWindow(PlayerbotAI* botAI);

#endif
