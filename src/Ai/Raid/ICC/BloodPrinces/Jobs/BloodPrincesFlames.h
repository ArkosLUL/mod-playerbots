/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESFLAMES_H
#define PLAYERBOTS_ICCBLOODPRINCESFLAMES_H

#include <vector>

#include "BloodPrincesState.h"

namespace IccBloodPrinces
{
void AssignSoak(BpcState& st, Player* bot, std::vector<Player*> const& members);
Creature* InfernoBall(BpcState const& st, Player* bot, Unit*& chased);
Creature* BallChasing(BpcState const& st, Player* bot);
bool IsBpcBallChased(PlayerbotAI* botAI);
bool IsBpcBallWaitHeld(PlayerbotAI* botAI);
Creature* GetBpcBallWaitStop(PlayerbotAI* botAI);
bool GetBpcBallWalk(PlayerbotAI* botAI, Position& spot);
bool GetBpcSoakWalk(PlayerbotAI* botAI, Position& spot);
bool IsBpcSoakHeld(PlayerbotAI* botAI);
}

#endif
