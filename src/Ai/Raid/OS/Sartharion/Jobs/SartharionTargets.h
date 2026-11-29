/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SARTHARIONTARGETS_H
#define _PLAYERBOT_SARTHARIONTARGETS_H

#include "SartharionCommon.h"

namespace OsSartharion
{
Unit* GetSartharionTarget(PlayerbotAI* botAI);
bool SartharionTargetPicks(PlayerbotAI* botAI);

Unit* PriorityTarget(Player* bot);
Unit* TranquilizeTargetFor(Player* bot);

Player* RedirectTarget(Player* bot);
Player* RedirectTankFor(Player* bot);
}

#endif
