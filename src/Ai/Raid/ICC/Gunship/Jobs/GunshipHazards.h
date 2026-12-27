/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCGUNSHIPHAZARDS_H
#define PLAYERBOTS_ICCGUNSHIPHAZARDS_H

#include <vector>

#include "GunshipState.h"

namespace IccGunship
{
bool ClearOf(std::vector<EncounterHelpers::HazardCircle> const& hazards, float x, float y, float margin);
bool SweepDeck(Player* bot, GsbDeck deck, std::vector<EncounterHelpers::HazardCircle> const& hazards, float margin,
               Position const& prefer, Position& spot);
bool SpotCovered(PlayerbotAI* botAI, Position const& spot);
bool SpotUnderRocket(PlayerbotAI* botAI, Position const& spot);
bool GsbWalkLeg(PlayerbotAI* botAI, Position const& end, Position const* inFlight, Position& leg);

std::vector<EncounterHelpers::HazardCircle> GsbHazards(PlayerbotAI* botAI, bool withCasts);
bool GsbDodging(PlayerbotAI* botAI);
bool GsbNearHazard(PlayerbotAI* botAI);
bool GsbOnDeck(Player* bot, GsbDeck deck, float x, float y, float z);
void NoteArtilleryCasts(GsbState& state, Player* bot);
}

#endif
