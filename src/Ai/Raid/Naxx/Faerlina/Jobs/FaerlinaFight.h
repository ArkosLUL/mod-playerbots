/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_FAERLINAFIGHT_H
#define _PLAYERBOT_FAERLINAFIGHT_H

#include "NaxxFight.h"

#include <optional>
#include <vector>

namespace NaxxFaerlina
{
using namespace Naxxramas;

inline constexpr Point SPAWN = {3353.25f, -3620.1f};
inline constexpr float FLOOR_Z = 261.0f;
inline constexpr float RANGED_FLOOR_Z = 259.1f;

struct FightView
{
    Creature* boss = nullptr;
    std::vector<Creature*> worshippers;
    std::vector<Creature*> followers;
    std::vector<Player*> tanks;
    bool frenzied = false;
    bool playerControls = false;
    std::optional<uint32> embracedForMs;
    std::optional<Unit*> pick;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool IsBossTank(Player* bot);
bool IsWorshipperTank(Player* bot);
bool IsFollowerTank(Player* bot);
bool StandsOff(Player* player);

bool IsWorshipper(Unit const* unit);
bool IsFightUnit(Unit* unit);
bool CharmsWorshippers(Player* bot);
bool WaitsForFrenzy(Player* bot);
}

#endif
