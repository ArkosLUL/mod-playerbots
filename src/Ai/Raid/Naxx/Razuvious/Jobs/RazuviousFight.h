/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_RAZUVIOUSFIGHT_H
#define _PLAYERBOT_RAZUVIOUSFIGHT_H

#include "NaxxFight.h"
#include "RazuviousState.h"
#include <optional>
#include <vector>

namespace NaxxRazuvious
{
using namespace Naxxramas;

inline constexpr float FLOOR_Z = 267.685f;

struct Control
{
    Player* holder = nullptr;
    Creature* study = nullptr;
    uint32 leftMs = 0;
};

struct FightView
{
    Creature* boss = nullptr;
    Creature* guard = nullptr;
    uint32 tauntLeftMs = 0;
    std::vector<Creature*> studies;
    std::vector<Creature*> crystals;
    std::vector<Control> controls;
    std::vector<Player*> tanks;
    std::optional<Unit*> pick;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool ControlsStudies(Player* bot);
bool IsFightUnit(Unit* unit);
bool IsAtEntrance(Player* player);

bool IsFree(Creature* study);
Control const* ControlOf(Player* player);
Creature* StudyOf(Player* bot, ObjectGuid guid);
bool HoldsDamage(Player* bot);

Stand OnFloor(Point at, float tolerance = STAND_TOLERANCE, bool forced = false);
}

#endif
