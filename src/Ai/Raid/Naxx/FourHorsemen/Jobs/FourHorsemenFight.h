/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_FOURHORSEMENFIGHT_H
#define _PLAYERBOT_FOURHORSEMENFIGHT_H

#include "FourHorsemenState.h"
#include "NaxxFight.h"
#include <optional>
#include <vector>

namespace NaxxFourHorsemen
{
using namespace Naxxramas;

inline constexpr float FLOOR_Z = 241.3f;
inline constexpr float MIDDLE_Z = 245.6f;

enum class Stage : uint8
{
    None = 0,
    Front = 1,
    Lady = 2,
    Zeliek = 3
};

struct FightView
{
    Creature* thane = nullptr;
    Creature* baron = nullptr;
    Creature* lady = nullptr;
    Creature* sir = nullptr;
    Stage stage = Stage::None;
    std::vector<Creature*> zones;
    std::vector<Player*> tanks;
    std::optional<Unit*> pick;
    std::optional<std::optional<Stand>> place;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool InStage(Player* bot, Stage stage);
bool InRoom(Player* bot);
bool IsFightUnit(Unit* unit);

uint32 MarksOf(Player const* player, Creature const* boss);
bool IsMarked(Player const* player);
bool InShotReach(Player* player, Creature* boss);

Stand OnFloor(Point at, float tolerance = STAND_TOLERANCE, bool forced = false);
Stand InTheMiddle();
}

#endif
