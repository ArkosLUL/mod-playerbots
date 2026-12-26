/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRTARGETS_H
#define PLAYERBOTS_TOCTWINVALKYRTARGETS_H

#include "TwinValkyrCommon.h"

namespace ToCTwinValkyr
{
Unit* DpsTargetOf(Player* bot);
inline Unit* GetTwinDpsTarget(PlayerbotAI* botAI) { return DpsTargetOf(botAI->GetBot()); }
Unit* DpsPick(Player* bot);
Player* RedirectTank(Player* bot);
bool RedirectsThreat(Player* bot);
}

#endif
