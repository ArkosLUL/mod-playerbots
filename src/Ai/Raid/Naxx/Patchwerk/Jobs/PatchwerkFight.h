/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_PATCHWERKFIGHT_H
#define _PLAYERBOT_PATCHWERKFIGHT_H

#include "NaxxFight.h"
#include <optional>
#include <vector>

namespace NaxxPatchwerk
{
using namespace Naxxramas;

struct FightView
{
    Creature* boss = nullptr;
    std::optional<Unit*> pick;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool InFrenzy(Player* bot);
bool IsFightUnit(Unit* unit);
}

#endif
