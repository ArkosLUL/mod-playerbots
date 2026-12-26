/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_PATCHWERKSOAKERS_H
#define _PLAYERBOT_PATCHWERKSOAKERS_H

#include "PatchwerkFight.h"

namespace NaxxPatchwerk
{
struct PatchwerkEncounterState;

Player* MainTank(Player* bot);
std::vector<Player*> Soakers(Player* bot);
bool IsSoaker(Player* bot);

uint32 SoakerButton(Player* bot, char const* note);
bool SavesButtons(Player* bot);
bool HealthstoneDue(Player* bot);
bool UseHealthstone(Player* bot);
Player* FrenzySave(Player* bot);
bool CastFrenzySave(Player* bot);

void UpdateSoakers(PatchwerkEncounterState& state, Player* bot);
}

#endif
