/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_LOATHEBFIGHT_H
#define _PLAYERBOT_LOATHEBFIGHT_H

#include "NaxxFight.h"
#include <optional>
#include <vector>

namespace NaxxLoatheb
{
using namespace Naxxramas;

struct FightView
{
    Creature* boss = nullptr;
    std::vector<Creature*> spores;
    std::vector<Player*> tanks;
    std::optional<Unit*> pick;
    std::optional<std::optional<Stand>> place;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool IsFightUnit(Unit* unit);

Player* HolderTank(Player* bot);
Player* BossTank(Player* bot);
Player* FreeTank(Player* bot);

std::optional<uint32> AuraSince(Unit* unit, std::vector<uint32> const& spells, uint32 now);
}

#endif
