/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSADRAKESTANKS_H
#define PLAYERBOTS_ICCSINDRAGOSADRAKESTANKS_H

#include <vector>

#include "ICCSindragosaDrakesState.h"

namespace IccSindragosa
{
void AssignTanks(DrakeState& st, Player* bot, std::vector<Player*> const& members);
void UpdateBrake(DrakeState& st, PlayerbotAI* botAI);
void CallDrakeHumanTank(DrakeState& st, Player* sender, uint32 now);

bool IsSgDrakeBraked(PlayerbotAI* botAI);
Creature* GetSgDrakeBrakeTarget(PlayerbotAI* botAI);
bool IsSgDrakeTauntHeld(PlayerbotAI* botAI);

uint32 GetSgDrakeTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsSgDrakeTankDefensiveHeld(PlayerbotAI* botAI);
}

#endif
