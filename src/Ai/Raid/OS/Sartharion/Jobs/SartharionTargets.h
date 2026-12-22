/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SARTHARIONTARGETS_H
#define _PLAYERBOT_SARTHARIONTARGETS_H

#include "SartharionCommon.h"

namespace OsSartharion
{
struct SartharionEncounterState;

Unit* GetSartharionTarget(PlayerbotAI* botAI);
bool SartharionTargetPicks(PlayerbotAI* botAI);

Unit* PriorityTarget(Player* bot);
bool WhelpSplashHeld(Player* bot);
bool LooseWhelpNear(Player* bot, Unit* aimed);
Unit* TranquilizeTargetFor(Player* bot);

Player* RedirectTarget(Player* bot);
Player* BlazeTankFor(Player* bot);
Player* RedirectTankFor(Player* bot);
Unit* RedirectDumpTarget(Player* bot);
bool TricksKeptForTanks(PlayerbotAI* botAI);

void UpdateLooseBlazes(SartharionEncounterState& state, Player* bot);
void UpdateSartharionThreatBrake(SartharionEncounterState& state, Player* bot);
void UpdateDrakeThreatBrake(SartharionEncounterState& state, Player* bot);
bool SartharionThreatBraked(Player* bot);
Unit* BrakedDrake(Player* bot);
void HoldSwingsWhenBraked(Player* bot, Unit* target);
}

#endif
