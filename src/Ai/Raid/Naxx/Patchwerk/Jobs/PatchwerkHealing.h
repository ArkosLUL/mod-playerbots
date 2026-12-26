/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_PATCHWERKHEALING_H
#define _PLAYERBOT_PATCHWERKHEALING_H

#include "PatchwerkFight.h"

namespace NaxxPatchwerk
{
struct PatchwerkEncounterState;

inline constexpr uint32 SPELL_BEACON_OF_LIGHT = 53563;

Player* TankOnDuty(Player* healer);
Player* LowTankOnDuty(Player* bot);
bool HealTankOnDuty(Player* bot);
Player* BeaconDue(Player* bot);
bool KeepsBeacon(Player* bot);
Player* ShieldDue(Player* bot);

bool SpikeHealDue(Player* bot);
bool CastSpikeHeal(Player* bot);
bool HealAheadDue(Player* bot);
bool CastHealAhead(Player* bot);

void UpdatePrediction(PatchwerkEncounterState& state, Player* bot);
}

#endif
