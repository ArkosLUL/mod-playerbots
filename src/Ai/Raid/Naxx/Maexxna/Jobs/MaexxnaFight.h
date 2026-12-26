/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_MAEXXNAFIGHT_H
#define _PLAYERBOT_MAEXXNAFIGHT_H

#include "NaxxFight.h"

#include <optional>
#include <vector>

namespace NaxxMaexxna
{
using namespace Naxxramas;

inline constexpr Point BOSS_TANK_PLACE = {3507.0f, -3933.0f};
inline constexpr Point MELEE_PLACE = {3513.0f, -3910.0f};
inline constexpr float MELEE_FLOOR_Z = 296.4f;
inline constexpr Point RANGED_PLACE = {3521.6f, -3878.6f};

struct FightView
{
    Creature* boss = nullptr;
    std::vector<Creature*> spiderlings;
    std::vector<Creature*> cocoons;
    std::vector<Player*> tanks;
    std::optional<Unit*> pick;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool IsBossTank(Player* bot);
bool IsSpiderTank(Player* bot);
Player* HoldingTank(Player* bot);

bool Wrapped(Player const* player);
bool AtHerSpawn(Creature const* boss);
bool IsFightUnit(Unit* unit);
}

#endif
