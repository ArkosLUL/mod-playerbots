/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_ANUBREKHANFIGHT_H
#define _PLAYERBOT_ANUBREKHANFIGHT_H

#include "NaxxFight.h"

#include <optional>
#include <vector>

namespace NaxxAnubrekhan
{
using namespace Naxxramas;

inline constexpr Point ROOM_CENTRE = {3272.49f, -3476.27f};
inline constexpr float FLOOR_Z = 287.08f;

struct FightView
{
    Creature* boss = nullptr;
    std::vector<Creature*> guards;
    std::vector<Creature*> scarabs;
    std::vector<Player*> tanks;
    bool casting = false;
    bool swarming = false;
    float swarmReach = 0.0f;
    std::optional<Unit*> pick;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool IsBossTank(Player* bot);
bool IsGuardTank(Player* bot);
bool StandsOff(Player* player);
bool HoldsSlot(Player* bot);
bool IsFreeMelee(Player* bot);

bool IsGuard(Unit const* unit);
bool IsFightUnit(Unit* unit);
bool IsSmallRaid(Player* bot);
}

#endif
