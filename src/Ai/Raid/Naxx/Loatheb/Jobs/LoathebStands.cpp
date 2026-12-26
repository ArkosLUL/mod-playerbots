/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LoathebStands.h"
#include "Creature.h"
#include "LoathebSpores.h"
#include "LoathebState.h"
#include "LoathebTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include <algorithm>
#include <array>

namespace NaxxLoatheb
{
namespace
{
constexpr Point TANK_PLACE = {2910.2f, -4010.0f};
constexpr Point BOSS_PLACE = {2910.0f, -4002.0f};
constexpr std::array<Point, 2> CORNERS = {{{2924.0f, -3981.0f}, {2894.0f, -3981.0f}}};

constexpr float HUNTER_YARDS = 14.0f;
constexpr float HUNTER_TOLERANCE = 1.0f;
constexpr float CORNER_TOLERANCE = 3.0f;
constexpr float SPORE_TOLERANCE = 4.0f;
constexpr float MELEE_TOLERANCE = 1.5f;
constexpr float MELEE_IN_YARDS = 3.0f;

bool InCorner(Player* bot, Player* member)
{
    return StandsOff(member) && (PlayerbotAI::IsHeal(member) || SeatOf(bot, member) == SeatGroup::None);
}

Stand CornerStand(Player* bot)
{
    std::vector<Player*> const raid = Raiders(bot);
    std::ptrdiff_t const before =
        std::count_if(raid.begin(), raid.end(), [bot](Player* member)
                      {
                          return PlayerbotAI::IsHeal(member) == PlayerbotAI::IsHeal(bot) && InCorner(bot, member) &&
                                 member->GetGUID() < bot->GetGUID();
                      });
    return {CORNERS[before % CORNERS.size()], CORNER_TOLERANCE, false, FLOOR_Z};
}

Stand GroupStand(Player* bot)
{
    SeatGroup const group = SeatOf(bot, bot);
    Point const place = GroupPlace(group);
    if (bot->getClass() == CLASS_HUNTER && group != SeatGroup::C)
        return {Ahead(BOSS_PLACE, Bearing(BOSS_PLACE, place), HUNTER_YARDS), HUNTER_TOLERANCE, false, FLOOR_Z};
    if (StandsOff(bot))
        return {place, STAND_TOLERANCE, false, FLOOR_Z};

    Creature* boss = ViewOf(bot).boss;
    float const missing = Distance(place, At(boss)) - MeleeStandReach(bot, boss);
    return {Ahead(place, Bearing(place, At(boss)), std::clamp(missing, 0.0f, MELEE_IN_YARDS)), MELEE_TOLERANCE, false,
            FLOOR_Z};
}

std::optional<Stand> TankStand(Player* bot)
{
    if (BossTank(bot) == bot && HolderTank(bot) != bot)
        return std::nullopt;

    std::optional<Stand> const lead = LeadStand(bot);
    return lead ? lead : Stand{TANK_PLACE, STAND_TOLERANCE, false, FLOOR_Z};
}

std::optional<Stand> FindPlace(Player* bot)
{
    if (PlayerbotAI::IsTank(bot))
        return TankStand(bot);
    if (OpenSporeOf(bot) && LoathebTarget(bot) == OpenSporeOf(bot))
        return std::nullopt;
    if (Creature* spore = SporeToMeet(bot))
        return Stand{At(spore), SPORE_TOLERANCE, false, FLOOR_Z};

    return InCorner(bot, bot) ? CornerStand(bot) : GroupStand(bot);
}
}

std::optional<Stand> Place(Player* bot)
{
    return Fighting(bot) ? Once(ViewOf(bot).place, [bot] { return FindPlace(bot); }) : std::nullopt;
}

bool HoldsPlace(Player* bot) { return Place(bot).has_value(); }

void NoteJob(Player* bot)
{
    if (!RaidObs::Active())
        return;

    char const* job = "melee over the seats";
    if (PlayerbotAI::IsTank(bot))
        job = BossTank(bot) == bot ? "boss tank" : "spore tank";
    else if (PlayerbotAI::IsHeal(bot))
        job = "healer";
    else if (SeatGroup const group = SeatOf(bot, bot); group != SeatGroup::None)
        job = group == SeatGroup::A ? "group A" : group == SeatGroup::B ? "group B" : "group C";
    else if (StandsOff(bot))
        job = "spare";

    NoteDerived(bot, "loatheb.job", job);
}
}
