/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NothStands.h"
#include "Creature.h"
#include "NothTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include <algorithm>

namespace NaxxNoth
{
namespace
{
constexpr Point ROOM_MIDDLE = {2684.94f, -3502.53f};
constexpr float ROOM_YARDS = 42.0f;
constexpr float FLOOR_Z = 261.8f;

constexpr float FETCH_YARDS = 5.0f;
constexpr float HEALER_YARDS = 25.0f;
constexpr float HEALER_YARDS_CHAMPION = 33.0f;
constexpr float HEALER_BAND = 5.0f;
constexpr float CLEAVE_YARDS = 5.0f;
constexpr float CLEAVE_BAND = 2.0f;
constexpr float CLEAVE_TOLERANCE = 0.5f;

constexpr float HANDOVER_YARDS = 10.0f;
constexpr float SHOCK_YARDS = 26.0f;
constexpr float CLEAR_YARDS = 27.0f;
constexpr float CLEAR_TOLERANCE = 0.5f;
constexpr int BEARINGS = 16;
constexpr float MELEE_WALK_YARDS = 10.0f;

bool InRoom(Point point) { return Distance(point, ROOM_MIDDLE) <= ROOM_YARDS; }

Stand Inside(Point point, float tolerance)
{
    Point const inside = InRoom(point) ? point : Ahead(ROOM_MIDDLE, Bearing(ROOM_MIDDLE, point), ROOM_YARDS);
    return {inside, tolerance, false, FLOOR_Z};
}

Stand Beside(Unit* unit) { return {At(unit), FETCH_YARDS, false, unit->GetPositionZ()}; }

Stand StepBack(Player* bot, Player* from, float yards, float tolerance)
{
    return Inside(Ahead(At(from), Bearing(At(from), At(bot)), yards), tolerance);
}

bool IsAdd(Unit* unit, Player* bot) { return unit && unit != ViewOf(bot).boss; }

std::optional<Stand> AddTankPlace(Player* bot)
{
    Unit* target = NothTarget(bot);
    if (!IsAdd(target, bot))
        return std::nullopt;
    if (!HeldByTank(target))
        return Distance(At(bot), At(target)) > FETCH_YARDS ? std::optional(Beside(target)) : std::nullopt;
    if (HeldBy(target) != bot)
        return std::nullopt;

    FightView const& view = ViewOf(bot);
    std::vector<Player*> const raid = LivingRaiders(bot);
    auto const mine = [bot](Creature* add) { return HeldBy(add) == bot; };
    bool const champion = std::any_of(view.adds[CHAMPIONS].begin(), view.adds[CHAMPIONS].end(), mine);
    float const leash = champion ? HEALER_YARDS_CHAMPION : HEALER_YARDS;
    Player* healer =
        NearestTo(bot, raid, [bot](Player* member) { return member != bot && PlayerbotAI::IsHeal(member); });
    if (healer && Distance(At(bot), At(healer)) > leash + HEALER_BAND)
        return StepBack(bot, healer, leash, STAND_TOLERANCE);

    if (std::none_of(view.adds[WARRIORS].begin(), view.adds[WARRIORS].end(), mine))
        return std::nullopt;

    Player* crowded = NearestTo(bot, raid, [bot](Player* member) { return member != bot; });
    return crowded && Distance(At(bot), At(crowded)) < CLEAVE_YARDS - CLEAVE_BAND
               ? std::optional(StepBack(bot, crowded, CLEAVE_YARDS, CLEAVE_TOLERANCE))
               : std::nullopt;
}

bool ChampionChases(Player* bot)
{
    std::vector<Creature*> const& champions = ViewOf(bot).adds[CHAMPIONS];
    return std::any_of(champions.begin(), champions.end(),
                       [bot](Creature* champion) { return HeldBy(champion) == bot; });
}

Stand Handover(Player* bot)
{
    Player* tank = AddTank(bot);
    if (tank && Distance(At(bot), At(tank)) > HANDOVER_YARDS)
        return StepBack(bot, tank, HANDOVER_YARDS, STAND_TOLERANCE);

    return {At(bot), STAND_TOLERANCE, false, bot->GetPositionZ()};
}

std::optional<Stand> ClearOfChampions(Player* bot)
{
    std::vector<Creature*> champions = ViewOf(bot).adds[CHAMPIONS];
    std::erase_if(champions, [](Creature* champion) { return !HeldByTank(champion); });
    auto const clear = [&champions](Point point)
    {
        return std::none_of(champions.begin(), champions.end(),
                            [point](Creature* champion) { return Distance(point, At(champion)) < SHOCK_YARDS; });
    };
    if (clear(At(bot)))
        return std::nullopt;

    std::vector<Point> stands;
    for (Creature* champion : champions)
        for (int bearing = 0; bearing < BEARINGS; ++bearing)
            stands.push_back(Ahead(At(champion), 2.0f * RAID_PI * bearing / BEARINGS, CLEAR_YARDS));

    std::optional<Point> const best =
        CheapestStand(stands, [bot](Point point) { return Distance(At(bot), point); },
                      [&clear](Point point) { return InRoom(point) && clear(point); });
    return best ? std::optional(Inside(*best, CLEAR_TOLERANCE)) : std::nullopt;
}

std::optional<Stand> MeleeWalk(Player* bot)
{
    Unit* target = ViewOf(bot).balcony ? NothTarget(bot) : nullptr;
    return IsAdd(target, bot) && Distance(At(bot), At(target)) > MELEE_WALK_YARDS ? std::optional(Beside(target))
                                                                                  : std::nullopt;
}

std::optional<Stand> FindPlace(Player* bot)
{
    if (PlayerbotAI::IsTank(bot))
        return OwnsAdds(bot) ? AddTankPlace(bot) : std::nullopt;
    if (ChampionChases(bot))
        return Handover(bot);

    return StandsOff(bot) ? ClearOfChampions(bot) : MeleeWalk(bot);
}
}

std::optional<Stand> Place(Player* bot)
{
    return Fighting(bot) ? Once(ViewOf(bot).place, [bot] { return FindPlace(bot); }) : std::nullopt;
}

bool HasPlace(Player* bot) { return Place(bot).has_value(); }

void NoteJob(Player* bot)
{
    if (!RaidObs::Active())
        return;

    char const* job = "melee";
    if (PlayerbotAI::IsTank(bot))
        job = bot != BossTank(bot) ? "add tank" : OwnsAdds(bot) ? "boss and add tank" : "boss tank";
    else if (ChampionChases(bot))
        job = "brings champion";
    else if (PlayerbotAI::IsHeal(bot))
        job = "healer";
    else if (StandsOff(bot))
        job = "ranged";

    NoteDerived(bot, "noth.job", job);
}
}
