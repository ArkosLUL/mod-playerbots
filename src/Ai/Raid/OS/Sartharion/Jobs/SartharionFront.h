/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SARTHARIONFRONT_H
#define _PLAYERBOT_SARTHARIONFRONT_H

#include "SartharionCommon.h"

namespace OsSartharion
{
bool InPullFront(Player* bot, Position const& point);
bool StepsOutOfPullFront(Player* bot);
bool PullFrontKeepsOffLine(Player* bot);
bool PullFrontExit(Player* bot, Position& stand);

bool DrakeLeadsIntoHisFront(PlayerbotAI* botAI);
bool DrakeFrontExit(Player* bot, Position& stand);
}

#endif
