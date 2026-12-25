/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_YOGGSARONARMY_H
#define PLAYERBOTS_YOGGSARONARMY_H

#include <vector>

#include "Define.h"
#include "YoggSaronArmyTurn.h"

class Player;
class PlayerbotAI;
class Unit;

namespace UldYoggSaron
{
struct YoggSaronEncounterState;

void YoggSaronElectArmy(YoggSaronEncounterState& state, std::vector<Player*> const& members,
                        YoggSaronArmyTurn::Moment moment);

bool YoggSaronArmyElected(Player* bot);
bool YoggSaronArmyAhead(PlayerbotAI* botAI);
char const* YoggSaronArmySpell(PlayerbotAI* botAI);

bool YoggSaronSpendsRunes(uint32 spellId);
bool YoggSaronArmyHolds(Unit* guardian);
}

#endif
