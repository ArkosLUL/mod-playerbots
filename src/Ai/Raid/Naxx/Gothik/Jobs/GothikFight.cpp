/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GothikFight.h"
#include "Creature.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Player.h"
#include "Timer.h"
#include <algorithm>
#include <iterator>

namespace NaxxGothik
{
namespace
{
constexpr uint32 NPC_GOTHIK = 16060;
constexpr uint32 NPC_GOTHIK_40 = 351035;
constexpr uint32 DATA_INNER_GATE = 204;

constexpr AddRow ADDS[] = {{16150, 351052, AddKind::Rider, true, 70},   {16126, 351045, AddKind::Rider, false, 60},
                           {16148, 351050, AddKind::Knight, true, 50},  {16149, 351051, AddKind::Horse, true, 40},
                           {16125, 351044, AddKind::Knight, false, 30}, {16127, 351046, AddKind::Trainee, true, 20},
                           {16124, 351043, AddKind::Trainee, false, 10}};

constexpr float LIST_YARDS = 120.0f;
constexpr float BALCONY_Z = 280.0f;

std::vector<uint32> Entries()
{
    std::vector<uint32> entries = {NPC_GOTHIK, NPC_GOTHIK_40};
    for (AddRow const& row : ADDS)
        entries.insert(entries.end(), {row.entry, row.entryOf40});

    return entries;
}

std::vector<uint32> const EVERYONE = Entries();
RaidCreatureList creatures({2692.0f, GATE_Y, FLOOR_Z, 0.0f}, LIST_YARDS, EVERYONE);
RaidTickViews<FightView> tickViews;

AddRow const* FindRow(Unit const* unit)
{
    auto const found = std::find_if(std::begin(ADDS), std::end(ADDS), [unit](AddRow const& row)
                                    { return unit->GetEntry() == row.entry || unit->GetEntry() == row.entryOf40; });
    return found == std::end(ADDS) ? nullptr : found;
}

FightView Look(Player* bot)
{
    FightView view;
    for (Creature* creature : creatures.All(bot, EVERYONE))
    {
        AddRow const* row = FindRow(creature);
        if (!row)
        {
            view.boss = creature->IsInCombat() ? creature : view.boss;
            continue;
        }

        view.adds.push_back(creature);
        if (row->kind == AddKind::Knight && !row->spectral)
            view.livingKnights.push_back(creature);
    }

    view.down = view.boss && !view.boss->HasUnitFlag(UNIT_FLAG_DISABLE_MOVE) && view.boss->GetPositionZ() < BALCONY_Z;
    InstanceScript* script = bot->GetInstanceScript();
    GameObject const* gate = script ? script->GetGameObject(DATA_INNER_GATE) : nullptr;
    view.gateOpen = gate && gate->GetGoState() == GO_STATE_ACTIVE;
    view.tanks = TanksOf(bot, nullptr);
    std::erase_if(view.tanks, [](Player* tank) { return !tank->IsAlive(); });
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).boss != nullptr; }

bool InWaves(Player* bot) { return Fighting(bot) && !ViewOf(bot).down; }

bool IsDown(Player* bot) { return ViewOf(bot).down; }

bool IsFightUnit(Unit* unit)
{
    return unit->GetEntry() == NPC_GOTHIK || unit->GetEntry() == NPC_GOTHIK_40 || FindRow(unit);
}

AddRow const& RowOf(Creature const* add) { return *FindRow(add); }

bool IsFightingAdd(Creature const* add) { return add->IsInCombat() && add->GetVictim(); }

bool OnDeadSide(WorldObject const* object) { return object->GetPositionY() > GATE_Y; }

uint32 FightMs(Player* bot)
{
    uint32 const startMs = GothikStateOf(bot).fightStartMs;
    return startMs ? getMSTimeDiff(startMs, getMSTime()) : 0;
}

Player* SideTank(FightView const& view, bool deadSide)
{
    Player* second = deadSide ? TankAt(view.tanks, 1) : nullptr;
    return second ? second : TankAt(view.tanks, 0);
}

Stand OnFloor(Point at, float tolerance) { return Stand{at, tolerance, false, FLOOR_Z}; }
}
