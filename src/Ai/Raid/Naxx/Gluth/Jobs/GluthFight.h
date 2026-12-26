/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GLUTHFIGHT_H
#define _PLAYERBOT_GLUTHFIGHT_H

#include "NaxxFight.h"
#include <optional>
#include <vector>

namespace NaxxGluth
{
using namespace Naxxramas;

struct FightView
{
    Creature* boss = nullptr;
    std::vector<Creature*> healthy;
    std::vector<Creature*> low;
    std::optional<Unit*> pick;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool Enraged(Player* bot);
bool Decimating(Player* bot);
bool AlmostDown(Player* bot);
bool IsFightUnit(Unit* unit);
}

#endif
