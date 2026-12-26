/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GROBBULUSFIGHT_H
#define _PLAYERBOT_GROBBULUSFIGHT_H

#include "NaxxFight.h"
#include <optional>
#include <vector>

namespace NaxxGrobbulus
{
using namespace Naxxramas;

inline constexpr Point ROOM_CENTER = {3281.23f, -3310.38f};
inline constexpr float FLOOR_Z = 292.595f;

struct FightView
{
    Creature* boss = nullptr;
    std::vector<Creature*> clouds;
    std::vector<Creature*> slimes;
    std::optional<Unit*> pick;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool Injected(Player* member);
bool IsFightUnit(Unit* unit);

Player* MainTank(Player* bot);
float HisBearing(Player* bot);
bool InCloud(Player* bot, Point at, float margin);
}

#endif
