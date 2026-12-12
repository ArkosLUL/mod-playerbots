/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESSTANDS_H
#define PLAYERBOTS_ICCBLOODPRINCESSTANDS_H

#include <vector>

#include "BloodPrincesState.h"

namespace IccBloodPrinces
{
void AssignSlots(BpcState& st, std::vector<Player*> const& members, Position const& anchor, uint8 phase);
void UpdateScatter(BpcState& st, std::vector<Player*> const& members, Creature* valanar, uint32 now);
void UpdateStand(BpcState& st, Player* bot);
void UpdateOpeningStand(BpcState& st, PlayerbotAI* botAI);
bool IsBpcOpeningStill(PlayerbotAI* botAI);
char const* GetBpcNitroWalk(PlayerbotAI* botAI);
bool IsBpcHoldingStand(PlayerbotAI* botAI);
bool IsBpcHoldingTankStand(PlayerbotAI* botAI);
bool GetBpcStandWalk(PlayerbotAI* botAI, Position& spot);
bool IsBpcScattering(PlayerbotAI* botAI);
bool IsBpcMovementOwned(PlayerbotAI* botAI);
bool IsBpcPrisonHeld(PlayerbotAI* botAI);
bool IsBpcPrisonResting(PlayerbotAI* botAI);
bool IsBpcStandInStaying(PlayerbotAI* botAI);
}

#endif
