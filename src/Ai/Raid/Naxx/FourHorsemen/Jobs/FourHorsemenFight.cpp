/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenFight.h"
#include "Creature.h"
#include "Player.h"
#include <algorithm>
#include <cmath>
#include <iterator>

namespace NaxxFourHorsemen
{
namespace
{
struct Horseman
{
    uint32 entry;
    uint32 entryOf40;
    uint32 mark;
    Creature* FightView::*seat;
};

constexpr Horseman HORSEMEN[] = {{16064, 351039, 28832, &FightView::thane},
                                 {16065, 351040, 28833, &FightView::lady},
                                 {30549, 351037, 28834, &FightView::baron},
                                 {16063, 351038, 28835, &FightView::sir}};
constexpr uint32 NPC_VOID_ZONE = 16697;
std::vector<uint32> const EVERYONE = {16064, 351039, 16065, 351040, 30549, 351037, 16063, 351038, NPC_VOID_ZONE};

constexpr Point ROOM = {2526.0f, -2957.0f};
constexpr float LIST_YARDS = 100.0f;
constexpr float ROOM_YARDS = 75.0f;
constexpr float ROOM_HEIGHT = 10.0f;
constexpr float SHOT_YARDS = 45.0f;

RaidCreatureList creatures({ROOM.x, ROOM.y, FLOOR_Z, 0.0f}, LIST_YARDS, EVERYONE);
RaidTickViews<FightView> tickViews;

Horseman const* HorsemanOf(Unit const* unit)
{
    auto const found = std::find_if(std::begin(HORSEMEN), std::end(HORSEMEN), [unit](Horseman const& horseman)
                                    { return unit->GetEntry() == horseman.entry || unit->GetEntry() == horseman.entryOf40; });
    return found == std::end(HORSEMEN) ? nullptr : found;
}

FightView Look(Player* bot)
{
    FightView view;
    for (Creature* creature : creatures.All(bot, EVERYONE))
    {
        if (creature->GetEntry() == NPC_VOID_ZONE)
            view.zones.push_back(creature);
        else if (creature->IsInCombat())
            view.*HorsemanOf(creature)->seat = creature;
    }

    if (view.thane || view.baron)
        view.stage = Stage::Front;
    else if (view.lady || view.sir)
        view.stage = view.lady ? Stage::Lady : Stage::Zeliek;

    view.tanks = TanksOf(bot, nullptr);
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).stage != Stage::None; }

bool InStage(Player* bot, Stage stage) { return ViewOf(bot).stage == stage; }

bool InRoom(Player* bot)
{
    return Distance(ROOM, At(bot)) <= ROOM_YARDS && std::abs(bot->GetPositionZ() - FLOOR_Z) <= ROOM_HEIGHT;
}

bool IsFightUnit(Unit* unit) { return HorsemanOf(unit); }

uint32 MarksOf(Player const* player, Creature const* boss)
{
    return boss ? player->GetAuraCount(HorsemanOf(boss)->mark) : 0;
}

bool IsMarked(Player const* player)
{
    return std::any_of(std::begin(HORSEMEN), std::end(HORSEMEN),
                       [player](Horseman const& horseman) { return player->HasAura(horseman.mark); });
}

bool InShotReach(Player* player, Creature* boss)
{
    return player->IsAlive() && Distance(At(player), At(boss)) <= SHOT_YARDS;
}

Stand OnFloor(Point at, float tolerance, bool forced) { return Stand{at, tolerance, forced, FLOOR_Z}; }

Stand InTheMiddle() { return Stand{MIDDLE, STAND_TOLERANCE, false, MIDDLE_Z}; }
}
