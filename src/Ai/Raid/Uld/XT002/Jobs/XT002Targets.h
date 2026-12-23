/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDXT002TARGETS_H
#define PLAYERBOTS_ULDXT002TARGETS_H

#include "XT002State.h"

class Player;
class PlayerbotAI;
class Unit;

namespace UldXT002
{
void WatchXT002Sparks(XT002SparkState& state, PlayerbotAI* botAI, Player* bot);

Unit* GetXT002DpsTarget(PlayerbotAI* botAI, Player* bot, Unit* currentTarget);

bool IsXT002DpsPriorityDue(PlayerbotAI* botAI);
}

#endif
