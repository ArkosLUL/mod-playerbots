/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCFROSTGIANTPLAGUE_H
#define PLAYERBOTS_ICCFROSTGIANTPLAGUE_H

#include <vector>

#include "EncounterHelpers.h"
#include "FrostGiantCommon.h"
#include "Position.h"

namespace IccFrostGiant
{
struct RfgWalk
{
    Player* mate = nullptr;
    Position spot;
    bool toSpot = false;

    explicit operator bool() const { return mate || toSpot; }
};
RfgWalk RfgPairWalk(PlayerbotAI* botAI);
std::vector<EncounterHelpers::HazardCircle> RfgCarrierHazards(PlayerbotAI* botAI);
bool RfgPlagueDuty(PlayerbotAI* botAI);
bool RfgNearCarrier(PlayerbotAI* botAI);
Position RfgDodgeSpot(Player* bot, std::vector<EncounterHelpers::HazardCircle> const& carriers, Unit* target);
}

#endif
