/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESPLACES_H
#define PLAYERBOTS_ICCBLOODPRINCESPLACES_H

#include <vector>

#include "BloodPrincesState.h"

namespace IccBloodPrinces
{
bool OnSideDuty(BpcState const& st, Player* bot);
PlaceWalk PlaceWalkOf(BpcState const& st, Player* member);
void UpdateScatter(BpcState& st, std::vector<Player*> const& members, Creature* valanar, uint32 now);
void UpdatePlaces(BpcState& st, std::vector<Player*> const& members, Creature* empowered, uint32 now);
bool PlaceStand(BpcState const& st, Player* bot, Position& spot);
void NotePlace(BpcState const& st, Player* bot);
bool IsBpcUrgentWalk(PlayerbotAI* botAI);
bool IsBpcPlaceWalkOver(PlayerbotAI* botAI);
}

#endif
