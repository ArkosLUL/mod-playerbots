/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCROTFACESTANDS_H
#define PLAYERBOTS_ICCROTFACESTANDS_H

#include <vector>

#include "EncounterHelpers.h"
#include "RotfaceState.h"

namespace IccRotface
{
void AssignSlots(RfState& st, Player* bot, Creature* boss, std::vector<Player*> const& members);
void UpdateStand(RfState& st, Player* bot, Creature* boss);
Stand const* HeldStand(PlayerbotAI* botAI);
EncounterHelpers::HazardCircle VileGasPickCircle(Player* bot, Creature* boss);
float VileGasKeepIn(Player* bot, Creature* boss);
bool KeepsOutOfVileGasPick(PlayerbotAI* botAI, Creature* boss);
bool IsRfHoldingStand(PlayerbotAI* botAI);
bool GetRfStandWalk(PlayerbotAI* botAI, Position& spot);
bool IsRfMovementOwned(PlayerbotAI* botAI);
}

#endif
