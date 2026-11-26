/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODQUEENMINDCONTROL_H
#define PLAYERBOTS_ICCBLOODQUEENMINDCONTROL_H

#include <vector>

#include "BloodQueenState.h"

namespace IccBloodQueen
{
void AssignCc(BqlState& st, Player* bot, std::vector<Player*> const& members, uint32 now);
Player* KillTarget(BqlState const& st, Player* bot);
Unit* GetBqlFrenzyCc(PlayerbotAI* botAI, uint32& spellId);
bool IsBqlVampireInSplash(PlayerbotAI* botAI, float range);
}

#endif
