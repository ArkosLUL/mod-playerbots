/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_KELTHUZADTARGETS_H
#define _PLAYERBOT_KELTHUZADTARGETS_H

#include "KelthuzadFight.h"
#include <optional>
#include <string>

namespace NaxxKelthuzad
{
extern std::vector<std::string> const ADDS_PHASE_STOPS;
extern std::vector<std::string> const GUARDIAN_AREA_STOPS;

bool PicksTarget(Player* bot);
Unit* KelthuzadTarget(Player* bot);
std::optional<Point> TauntSpot(Player* bot);
bool TargetDue(Player* bot);
bool TakeTarget(RaidTankAction& action, Player* bot);

bool PetsAstray(Player* bot);
bool RecallPets(Player* bot);

bool HoldsDots(Player* bot);
bool SparesGuardians(Player* bot);
bool VetoBurst(Player* bot, Action* action, RaidSplashCache& splash);

void DealAbominations(KelthuzadEncounterState& state, Player* bot);
void PickGuardianTank(KelthuzadEncounterState& state, Player* bot);
}

#endif
