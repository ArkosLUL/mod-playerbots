/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_YOGGSARONAREATAUNT_H
#define PLAYERBOTS_YOGGSARONAREATAUNT_H

#include "Define.h"

class Player;
class PlayerbotAI;
class Unit;

namespace UldYoggSaron
{
struct YoggSaronEncounterState;

void YoggSaronTickAreaTaunt(YoggSaronEncounterState& state, PlayerbotAI* botAI);

bool YoggSaronAreaTauntRunning(PlayerbotAI* botAI);
bool YoggSaronAreaTaunted(Unit* guardian);
bool YoggSaronAreaTauntHolder(Player* player);
uint32 YoggSaronAreaTauntedCount(Player* holder);
Player* YoggSaronAreaTauntOwner(Unit* guardian);
bool YoggSaronTankLeavesAreaTaunt(Player* bot, Unit* target);

bool YoggSaronAreaTauntStarting(Player* tank);

bool YoggSaronAreaTauntElected(Player* bot);
bool YoggSaronAreaTauntReserves(Player* paladin);
bool YoggSaronAreaTauntFormHeld(PlayerbotAI* botAI);

bool YoggSaronAreaTauntStageOff(PlayerbotAI* botAI);
Player* YoggSaronAreaCoverTarget(PlayerbotAI* botAI);
char const* YoggSaronAreaShoutSpell(PlayerbotAI* botAI);
void YoggSaronEndAreaTauntBefore(Player* taunter);
}

#endif
