/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDEDODGE_H
#define PLAYERBOTS_ICCPUTRICIDEDODGE_H

#include <string>
#include <vector>

#include "PutricideState.h"

namespace IccPutricide
{
void FloorHazards(PpState const& st, uint32 now, std::vector<Hazard>& out);
std::vector<Hazard> const& HazardsFor(PlayerbotAI* botAI, PpState const& st);
bool Covered(std::vector<Hazard> const& hazards, Position const& at, float margin);
bool InEruptionReach(PpState const& st, Player* bot);

char const* GetPpHazardKind(PlayerbotAI* botAI);
bool FindPpDodgeSpot(PlayerbotAI* botAI, Position& spot, bool& interrupt, std::string& branch);
bool IsPpDodgeSpotClear(PlayerbotAI* botAI, Position const& spot);
}

#endif
