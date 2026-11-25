/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSADRAKESSTANDS_H
#define PLAYERBOTS_ICCSINDRAGOSADRAKESSTANDS_H

#include <vector>

#include "ICCSindragosaDrakesState.h"

namespace IccSindragosa
{
void AssignHealers(DrakeState& st, Player* bot, std::vector<Player*> const& members);
void UpdateStand(DrakeState& st, PlayerbotAI* botAI, uint32 now);

bool IsSgDrakeHoldingStand(PlayerbotAI* botAI);
bool GetSgDrakeStandWalk(PlayerbotAI* botAI, Position& spot);
bool IsSgDrakeMovementOwned(PlayerbotAI* botAI);
}

#endif
