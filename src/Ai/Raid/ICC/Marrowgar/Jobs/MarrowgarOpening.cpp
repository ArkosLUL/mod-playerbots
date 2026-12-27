/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MarrowgarOpening.h"
#include "Creature.h"
#include "MarrowgarState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidWaitingGeometry.h"
#include "RaidWaitingPlaces.h"
#include <algorithm>
#include <vector>

namespace IccMarrowgar
{
namespace
{
constexpr float WAITING_TANK_BEARING = 120.0f * DEG;

bool Holds(std::vector<Player*> const& members, Player* player)
{
    return std::find(members.begin(), members.end(), player) != members.end();
}

std::optional<Position> TankPlace(Player* bot, Creature* boss, std::size_t seat)
{
    using namespace RaidWaitingGeometry;

    KeepOut const keepOut{{boss->GetPositionX(), boss->GetPositionY()}, RaidWaitingPathClearance(boss, bot)};
    Point const place = DefaultPlace(keepOut, WAITING_TANK_BEARING, 0.0f, Seat::Tank, seat);
    return Position(place.x, place.y, boss->GetPositionZ());
}
}

std::optional<Position> LmWaitingSpot(PlayerbotAI* botAI, Creature* boss)
{
    Player* bot = botAI->GetBot();
    LmRoster const roster = ReadLmRoster(bot);
    if (bot == roster.mainTank)
        return TankPlace(bot, boss, 0);

    if (auto const tank = std::find(roster.tanks.begin(), roster.tanks.end(), bot); tank != roster.tanks.end())
        return TankPlace(bot, boss, static_cast<std::size_t>(tank - roster.tanks.begin()) + 1);

    if (auto const bait = std::find(roster.baits.begin(), roster.baits.end(), bot); bait != roster.baits.end())
        return BaitSlot(ICC_LM_BOSS_SPOT, static_cast<size_t>(bait - roster.baits.begin()));

    return RaidWaitingRowPlace(bot, boss, LM_WAITING_RAID_BEARING, 0.0f,
                               [&roster](Player* member) -> std::optional<uint8>
                               {
                                   if (member == roster.mainTank || Holds(roster.tanks, member) ||
                                       Holds(roster.baits, member) || RaidWaitsWithArmy(member))
                                       return std::nullopt;

                                   return PlayerbotAI::IsHeal(member) ? 0 : PlayerbotAI::IsRanged(member) ? 2 : 1;
                               });
}
}
