/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_HEIGANFIGHT_H
#define _PLAYERBOT_HEIGANFIGHT_H

#include "NaxxFight.h"
#include <optional>
#include <vector>

namespace NaxxHeigan
{
using namespace Naxxramas;

struct FightView
{
    Creature* boss = nullptr;
    std::vector<Player*> tanks;
    std::optional<std::optional<Stand>> place;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);
bool Fighting(Player* bot);
Player* BossTank(Player* bot);

bool PicksTarget(Player* bot);
Unit* HeiganTarget(Player* bot);
}

#endif
