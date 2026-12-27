/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LoathebOpening.h"
#include "Creature.h"
#include "LoathebSpores.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidWaitingGeometry.h"
#include "RaidWaitingPlaces.h"
#include <algorithm>
#include <array>
#include <map>
#include <tuple>

namespace NaxxLoatheb
{
namespace
{
constexpr float NORTH = RAID_PI / 2.0f;
constexpr float TANKS_TURN_DEGREES = 15.0f;
constexpr std::size_t EAST = 0;
constexpr std::size_t WEST = 1;
}

std::optional<Position> LoathebWaitingSpot(PlayerbotAI* botAI, Creature* boss)
{
    Player* bot = botAI->GetBot();
    if (!StandsOff(bot))
        return std::nullopt;

    LoathebEncounterState start;
    UpdateSeats(start, bot);
    auto const groupOf = [&start](Player* member)
    {
        auto const seat = start.seats.find(member->GetGUID());
        return seat == start.seats.end() ? SeatGroup::None : seat->second;
    };
    auto const fromMiddle = [&groupOf](Player* member)
    {
        SeatGroup const group = groupOf(member);
        return std::tuple(group != SeatGroup::C, group != SeatGroup::None, member->GetGUID());
    };
    std::vector<Player*> casters = LivingRaiders(bot);
    std::erase_if(casters, [](Player* member) { return !StandsOff(member); });
    std::ranges::sort(casters, {}, fromMiddle);

    float const radius = RaidWaitingPathClearance(boss, bot) + RaidWaitingGeometry::TANK_GAP;
    std::map<std::pair<SeatGroup, bool>, std::size_t> before;
    std::array<std::size_t, 2> seated{};
    for (Player* member : casters)
    {
        SeatGroup const group = groupOf(member);
        std::size_t const nth = before[{group, PlayerbotAI::IsHeal(member)}]++;
        std::size_t const side = group == SeatGroup::A ? EAST : group == SeatGroup::B ? WEST : nth % 2;
        std::size_t const seat = seated[side]++;
        if (member != bot)
            continue;

        float const turn =
            Radians(TANKS_TURN_DEGREES) + static_cast<float>(seat) * RaidWaitingGeometry::SEAT_SPACING / radius;
        Point const place = Ahead(At(boss), side == EAST ? NORTH - turn : NORTH + turn, radius);
        return Position(place.x, place.y, boss->GetPositionZ());
    }

    return std::nullopt;
}
}
