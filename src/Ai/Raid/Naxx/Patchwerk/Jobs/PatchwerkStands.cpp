/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PatchwerkStands.h"
#include "Creature.h"
#include "Map.h"
#include "ObjectDefines.h"
#include "PatchwerkSoakers.h"
#include "PatchwerkState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include <algorithm>

namespace NaxxPatchwerk
{
namespace
{
constexpr float MOVED_YARDS = 3.0f;
constexpr float MELEE_TOLERANCE = 3.0f;

constexpr float CAMP_YARDS[] = {20.0f, 22.0f, 24.0f};
constexpr float CAMP_STEP_DEGREES = 15.0f;
constexpr int CAMP_STEPS = 24;
constexpr float CAMP_RING = 3.0f;
constexpr float SLOT_TOLERANCE = 1.0f;

constexpr float DRY_STEP_YARDS = 3.0f;
constexpr float FLOOR_STEP_YARDS = 1.5f;
constexpr float LOOK_FROM_YARDS = 2.0f;
constexpr int RING_CHECKS = 6;

bool StepsBack(Player* bot) { return PatchwerkStateOf(bot).soakers.empty() && !PlayerbotAI::IsTank(bot); }

bool Dry(Player* bot, Point at, float floorZ)
{
    float const z = bot->GetMapHeight(at.x, at.y, floorZ + LOOK_FROM_YARDS);
    if (std::abs(z - floorZ) > FLOOR_STEP_YARDS)
        return false;

    LiquidStatus const liquid =
        bot->GetMap()->GetLiquidData(bot->GetPhaseMask(), at.x, at.y, z, bot->GetCollisionHeight(), {}).Status;
    return liquid == LIQUID_MAP_NO_WATER || liquid == LIQUID_MAP_ABOVE_WATER;
}

bool DryCamp(Player* bot, Point boss, Point camp, float floorZ)
{
    float const bearing = Bearing(boss, camp);
    float const reach = Distance(boss, camp);
    if (!ViewOf(bot).boss->IsWithinLOS(camp.x, camp.y, floorZ + LOOK_FROM_YARDS))
        return false;

    for (float yards = 0.0f; yards < reach; yards += DRY_STEP_YARDS)
        if (!Dry(bot, Ahead(boss, bearing, yards), floorZ))
            return false;

    for (int check = 0; check < RING_CHECKS; ++check)
        if (!Dry(bot, Ahead(camp, 2.0f * RAID_PI * check / RING_CHECKS, CAMP_RING), floorZ))
            return false;

    return true;
}

Point RangedMiddle(Player* bot, Point fallback)
{
    Point sum;
    float count = 0.0f;
    for (Player* member : LivingRaiders(bot))
        if (StandsOff(member))
        {
            sum = {sum.x + member->GetPositionX(), sum.y + member->GetPositionY()};
            ++count;
        }
    return count > 0.0f ? Point{sum.x / count, sum.y / count} : fallback;
}

std::optional<Point> FindCamp(Player* bot, Layout const& layout)
{
    std::vector<Point> camps;
    for (float const yards : CAMP_YARDS)
        for (int step = 0; step < CAMP_STEPS; ++step)
            camps.push_back(Ahead(layout.boss, layout.facing + step * Radians(CAMP_STEP_DEGREES), yards));

    Point const middle = RangedMiddle(bot, layout.boss);
    return CheapestStand(camps, [middle](Point camp) { return Distance(camp, middle); },
                         [&](Point camp) { return DryCamp(bot, layout.boss, camp, layout.floorZ); });
}

Point CampSlot(Player* bot, Point camp)
{
    std::vector<Player*> group = Raiders(bot);
    std::erase_if(group, [](Player* member) { return !StandsOff(member) && !StepsBack(member); });
    std::size_t const index = std::find(group.begin(), group.end(), bot) - group.begin();
    float const bearing = 2.0f * RAID_PI * static_cast<float>(index) / static_cast<float>(std::max<std::size_t>(group.size(), 1));
    return Ahead(camp, bearing, CAMP_RING);
}
}

std::optional<Stand> Place(Player* bot)
{
    std::optional<Layout> const& layout = PatchwerkStateOf(bot).layout;
    if (!Fighting(bot) || !layout || MainTank(bot) == bot)
        return std::nullopt;

    if (StandsOff(bot) || StepsBack(bot))
        return layout->camp ? std::optional<Stand>({CampSlot(bot, *layout->camp), SLOT_TOLERANCE, false, layout->floorZ})
                            : std::nullopt;

    float const reach = MeleeStandReach(bot, ViewOf(bot).boss);
    std::vector<ObjectGuid> const& soakers = PatchwerkStateOf(bot).soakers;
    if (IsSoaker(bot))
    {
        float const side = soakers.front() == bot->GetGUID() ? RAID_PI / 2.0f : -RAID_PI / 2.0f;
        return Stand{Ahead(layout->boss, layout->facing + side, reach), STAND_TOLERANCE, false, layout->floorZ};
    }

    return Stand{Ahead(layout->boss, layout->facing + RAID_PI, reach), MELEE_TOLERANCE, false, layout->floorZ};
}

bool HoldsPlace(Player* bot) { return Place(bot).has_value(); }

bool HoldsHim(Player* bot) { return Fighting(bot) && PatchwerkStateOf(bot).layout && MainTank(bot) == bot; }

void NoteDuty(Player* bot)
{
    if (!RaidObs::Active())
        return;

    char const* duty = "melee";
    if (MainTank(bot) == bot)
        duty = "main tank";
    else if (IsSoaker(bot))
        duty = PlayerbotAI::IsTank(bot) ? "soaker" : "stand in";
    else if (StepsBack(bot) && !StandsOff(bot))
        duty = "stepped back";
    else if (StandsOff(bot))
        duty = PlayerbotAI::IsHeal(bot) ? "healer" : "ranged";

    NoteDerived(bot, "patchwerk.duty", duty);
}

void UpdateLayout(PatchwerkEncounterState& state, Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    Player* holder = HeldBy(boss);
    bool const stands = holder && PlayerbotAI::IsTank(holder) && !boss->isMoving() && boss->IsWithinMeleeRange(holder);
    if (!stands || (state.layout && Distance(state.layout->boss, At(boss)) <= MOVED_YARDS))
        return;

    Layout layout;
    layout.boss = At(boss);
    layout.facing = Bearing(layout.boss, At(holder));
    layout.floorZ = boss->GetPositionZ();
    layout.camp = FindCamp(bot, layout);
    state.layout = layout;
    Point const camp = layout.camp.value_or(Point{});
    state.camp = Position(camp.x, camp.y, layout.camp ? layout.floorZ : 0.0f);
}
}
