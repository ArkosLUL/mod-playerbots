/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_NAXXFIGHT_H
#define _PLAYERBOT_NAXXFIGHT_H

#include "RaidFight.h"
#include "RaidRows.h"

#include <algorithm>
#include <vector>

class Creature;
class Player;
class Unit;

namespace Naxxramas
{
using namespace RaidRows;

std::vector<Player*> TanksOf(Player* bot, Unit* boss);
Player* TankAt(std::vector<Player*> const& tanks, std::size_t place);
bool TenPlayers(Player* bot);
bool StandsOff(Player* player);
bool InSpellRange(Player* bot, Unit* target);

template <class Units, class Keep>
typename Units::value_type NearestOrCurrent(Player* bot, Units const& units, Keep const& keep)
{
    constexpr float SWITCH_MARGIN = 5.0f;

    auto const nearest = NearestTo(bot, units, keep);
    Unit* current = nearest ? CurrentTargetOf(bot) : nullptr;
    auto const kept = std::find(units.begin(), units.end(), current);
    bool const stays = kept != units.end() && keep(*kept) &&
                       Distance(At(bot), At(*kept)) <= Distance(At(bot), At(nearest)) + SWITCH_MARGIN;
    return stays ? *kept : nearest;
}
}

#endif
