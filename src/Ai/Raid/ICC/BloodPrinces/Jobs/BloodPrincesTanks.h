/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESTANKS_H
#define PLAYERBOTS_ICCBLOODPRINCESTANKS_H

#include <vector>

#include "BloodPrincesState.h"

namespace IccBloodPrinces
{
void AssignTanks(BpcState& st, std::vector<Player*> const& members, bool heroic);
Creature* OwnedPick(PlayerbotAI* botAI, uint8 owned);
Unit* GetBpcPrinceToTaunt(PlayerbotAI* botAI);
}

#endif
