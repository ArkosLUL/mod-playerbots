/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GOTHIKFIGHT_H
#define _PLAYERBOT_GOTHIKFIGHT_H

#include "GothikState.h"
#include "NaxxFight.h"
#include <optional>
#include <vector>

namespace NaxxGothik
{
using namespace Naxxramas;

inline constexpr float FLOOR_Z = 267.68f;
inline constexpr float GATE_Y = -3360.78f;

enum class AddKind : uint8
{
    Trainee = 0,
    Knight = 1,
    Rider = 2,
    Horse = 3
};

struct AddRow
{
    uint32 entry;
    uint32 entryOf40;
    AddKind kind;
    bool spectral;
    int32 priority;
};

struct FightView
{
    Creature* boss = nullptr;
    bool down = false;
    bool gateOpen = false;
    std::vector<Creature*> adds;
    std::vector<Creature*> livingKnights;
    std::vector<Player*> tanks;
    std::optional<std::optional<Stand>> place;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool InWaves(Player* bot);
bool IsDown(Player* bot);
bool IsFightUnit(Unit* unit);

AddRow const& RowOf(Creature const* add);
bool IsFightingAdd(Creature const* add);
bool OnDeadSide(WorldObject const* object);
uint32 FightMs(Player* bot);
Player* SideTank(FightView const& view, bool deadSide);

Stand OnFloor(Point at, float tolerance = STAND_TOLERANCE);
}

#endif
