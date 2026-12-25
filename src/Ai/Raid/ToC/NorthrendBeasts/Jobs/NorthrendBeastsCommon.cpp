/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NorthrendBeastsCommon.h"

#include <algorithm>

#include "NorthrendBeastsState.h"
#include "RaidTankDefensive.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr float SWEEP_DISTANCE_STEP = 2.0f;
constexpr float SWEEP_ANGLE_STEP = RAID_PI / 8.0f;

RaidTickViews<BeastsView> tickViews;

BeastsView Look(Player* bot)
{
    BeastsView view;
    view.tank = IsBeastsTank(bot);
    view.heal = PlayerbotAI::IsHeal(bot);
    view.ranged = PlayerbotAI::IsRanged(bot);
    if (BeastsState const* state = FreshPart(bot, &BeastsFight::beasts))
    {
        for (std::size_t beast = 0; beast < BEAST_COUNT; ++beast)
            view.engaged[beast] = EngagedCreature(bot, state->beasts[beast]);

        view.dreadscaleCame = bot->GetMap()->GetCreature(state->beasts[DREADSCALE]);
    }
    return view;
}
}

bool RefreshStamp::Claim()
{
    uint32 const now = getMSTime();
    if (read && readMs == now)
        return false;

    readMs = now;
    read = true;
    return true;
}

BeastsView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

Creature* EngagedBeast(Player* bot, NorthrendBeast beast) { return ViewOf(bot).engaged[beast]; }

Creature* EngagedCreature(Player* bot, ObjectGuid const& guid)
{
    Creature* creature = bot->GetMap()->GetCreature(guid);
    return creature && creature->IsAlive() && creature->IsInCombat() ? creature : nullptr;
}

bool HoldsAnyBeast(Player* bot, Unit* holder)
{
    return std::ranges::any_of(ViewOf(bot).engaged,
                               [holder](Creature* beast) { return beast && beast->GetVictim() == holder; });
}

bool IsBeastsTank(Player* player)
{
    return player && (PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true));
}

std::vector<Player*> Fighters(Player* bot)
{
    return bot->GetGroup() || !bot->IsAlive() ? LivingRaiders(bot) : std::vector<Player*>{bot};
}

Player* Among(std::vector<Player*> const& players, ObjectGuid const& guid)
{
    auto const found = std::ranges::find_if(players, [&guid](Player* player) { return player->GetGUID() == guid; });
    return found != players.end() ? *found : nullptr;
}

uint32 TankDefensive(Player* bot, char const* note) { return NextTankDefensive(AiOf(bot), bot, note); }

Position Offset(Position const& from, float bearing, float yards)
{
    return {from.GetPositionX() + yards * std::cos(bearing), from.GetPositionY() + yards * std::sin(bearing),
            from.GetPositionZ()};
}

bool ClearOf(Circles const& circles, Position const& at)
{
    return std::ranges::none_of(circles, [&at](HazardCircle const& circle)
                                { return circle.first.GetExactDist2d(at) < circle.second; });
}

void AddCircles(Circles& circles, std::vector<Position> const& centres, float radius)
{
    for (Position const& centre : centres)
        circles.emplace_back(centre, radius);
}

std::optional<Position> ClearSpot(Player* bot, Circles const& circles, float radius, Position const* preferNear,
                                  SpotTest const& accept, HazardSweepCache& sweep)
{
    Position const spot = EncounterHelpers::FindNearestPositionClearOfHazards(
        bot, circles, radius, SWEEP_DISTANCE_STEP, SWEEP_ANGLE_STEP, preferNear, accept, &sweep);
    return spot != Position() ? std::optional(spot) : std::nullopt;
}

std::string Yards(float distance) { return std::to_string(static_cast<int32>(std::lround(distance))); }
}
