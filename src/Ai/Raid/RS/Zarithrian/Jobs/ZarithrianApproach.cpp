/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ZarithrianApproach.h"

#include <algorithm>
#include <cmath>
#include <iterator>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Map.h"
#include "PathGenerator.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotTextMgr.h"
#include "Playerbots.h"
#include "RSMinibossRows.h"
#include "Timer.h"
#include "ZarithrianCommon.h"

using namespace RsMiniboss;

namespace RsZarithrian
{
namespace
{
constexpr float ROOM_RANGE = 130.0f;
constexpr float KEEP_OFF = 28.0f;
constexpr float NOTICE_RANGE = 60.0f;
constexpr float ARRIVED = 2.0f;
constexpr uint32 CHECK_MS = 500;

struct Lane
{
    ObjectGuid::LowType elites[2];
    Position points[3];
};

Lane const LANES[] = {
    {{202819, 202820},
     {Position(3045.7f, 456.8f, 85.4f), Position(3025.9f, 478.1f, 89.7f), Position(3003.8f, 501.3f, 89.4f)}},
    {{202821, 202822},
     {Position(3059.2f, 610.7f, 85.1f), Position(3034.5f, 583.2f, 88.9f), Position(3015.0f, 561.8f, 88.8f)}},
};

bool IsLaneOpen(Map* map, Lane const& lane)
{
    auto const& store = map->GetCreatureBySpawnIdStore();
    return std::none_of(std::begin(lane.elites), std::end(lane.elites),
                        [&store](ObjectGuid::LowType spawnId)
                        {
                            auto const range = store.equal_range(spawnId);
                            return std::any_of(range.first, range.second, [](auto const& entry)
                                               { return entry.second && entry.second->IsAlive(); });
                        });
}

float DistanceToLeg(Position const& point, float fromX, float fromY, float toX, float toY)
{
    float const dx = toX - fromX;
    float const dy = toY - fromY;
    float const length = dx * dx + dy * dy;
    float const along =
        length > 0.0f ? ((point.GetPositionX() - fromX) * dx + (point.GetPositionY() - fromY) * dy) / length : 0.0f;
    float const at = std::clamp(along, 0.0f, 1.0f);
    return std::hypot(point.GetPositionX() - fromX - at * dx, point.GetPositionY() - fromY - at * dy);
}

bool IsWayClear(Player* bot, Creature* boss, Position const& to)
{
    if (boss->GetExactDist2d(to) < KEEP_OFF)
        return false;

    PathGenerator path(bot);
    if (!path.CalculatePath(to.GetPositionX(), to.GetPositionY(), to.GetPositionZ()))
        return false;

    float const keep = std::min(KEEP_OFF, bot->GetExactDist2d(boss) - 0.5f);
    float x = bot->GetPositionX();
    float y = bot->GetPositionY();
    for (auto const& point : path.GetPath())
    {
        if (DistanceToLeg(boss->GetPosition(), x, y, point.x, point.y) < keep)
            return false;

        x = point.x;
        y = point.y;
    }

    return true;
}

bool IsOutside(Creature* boss, Position const& spot) { return spot.GetPositionX() > boss->GetPositionX(); }

bool IsOrderedOnZarithrian(PlayerbotAI* botAI, Creature* boss)
{
    return botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get() == boss;
}

bool PickLaneSpot(Player* bot, Creature* boss, Position const& to, Position& spot)
{
    bool const outward = IsOutside(boss, to);
    for (Lane const& lane : LANES)
    {
        if (!IsLaneOpen(bot->GetMap(), lane))
            continue;

        for (size_t i = 0; i < std::size(lane.points); ++i)
        {
            Position const& point = lane.points[outward ? i : std::size(lane.points) - 1 - i];
            if (!IsWayClear(bot, boss, point))
                continue;

            spot = point;
            return true;
        }
    }

    return false;
}
}

void UpdateZarithrianApproach(ZarithrianState& state, PlayerbotAI* botAI, Creature* boss, uint32 now)
{
    Player* bot = botAI->GetBot();
    Approach& approach = state.approaches[bot->GetGUID()];
    if (!Due(approach.checkedMs, now, CHECK_MS))
        return;

    approach.barred = false;
    approach.walking = false;
    if (!bot->IsAlive() || bot->IsInCombat() || !IsDutyBot(bot) || boss->IsImmuneToPC())
        return;

    bool const pulls = IsDutyTank(bot) && IsOrderedOnZarithrian(botAI, boss);
    Unit* leader = botAI->GetAiObjectContext()->GetValue<Unit*>("group leader")->Get();
    if (!pulls && (!leader || leader == bot || !leader->IsAlive() || !leader->IsInMap(bot)))
        return;

    Position const to = pulls ? ZAR_PLATFORM : leader->GetPosition();
    if (IsWayClear(bot, boss, to))
    {
        approach.barred = pulls;
        approach.spot = to;
        approach.walking = pulls && bot->GetExactDist2d(to) > ARRIVED;
        return;
    }

    approach.barred = true;
    approach.walking = IsOutside(boss, to) != IsOutside(boss, bot->GetPosition()) &&
                       PickLaneSpot(bot, boss, to, approach.spot) && bot->GetExactDist2d(approach.spot) > ARRIVED;
}

void TellZarithrianLane(ZarithrianState& state, PlayerbotAI* botAI, Creature* boss)
{
    Player* bot = botAI->GetBot();
    if (state.told || boss->IsImmuneToPC() || !EncounterHelpers::IsMechanicTrackerBot(bot, MAP_THE_RUBY_SANCTUM))
        return;

    std::vector<Player*> const players = botAI->GetRealPlayersInGroup();
    bool const atNorth = std::any_of(players.begin(), players.end(),
                                     [bot, boss](Player* player)
                                     {
                                         return player->IsAlive() && player->IsInMap(bot) &&
                                                player->GetExactDist2d(boss) <= NOTICE_RANGE &&
                                                IsOutside(boss, player->GetPosition());
                                     });
    if (!atNorth)
        return;

    std::string const text = PlayerbotTextMgr::instance().GetBotTextOrDefault(
        "rs_zarithrian_lane",
        "The fire walls shut as soon as Zarithrian is pulled. Go in through the east lane, past the two Elites, "
        "so nobody is locked out.",
        {});
    state.told = botAI->SayToRaid(text);
}

bool IsNearZarithrianRoom(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return bot && bot->GetMapId() == MAP_THE_RUBY_SANCTUM && bot->GetExactDist2d(ZAR_PLATFORM) <= ROOM_RANGE;
}

bool IsKeptOffZarithrian(PlayerbotAI* botAI)
{
    Approach const* approach = ApproachOf(botAI->GetBot());
    return approach && approach->barred;
}

bool WaitsForZarithrianPull(PlayerbotAI* botAI)
{
    Creature* boss = FindZarithrian(botAI);
    return boss && !boss->IsInCombat() && IsDutyBot(botAI->GetBot()) && IsOrderedOnZarithrian(botAI, boss);
}

bool GetZarithrianApproach(PlayerbotAI* botAI, Walk& walk)
{
    Approach const* approach = ApproachOf(botAI->GetBot());
    if (!approach || !approach->walking)
        return false;

    walk.spot = approach->spot;
    return true;
}

bool GetZarithrianPull(PlayerbotAI* botAI, RsCast& cast)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !IsDutyTank(bot) || bot->GetExactDist2d(ZAR_PLATFORM) > ARRIVED + 1.0f)
        return false;

    Creature* boss = FindZarithrian(botAI);
    if (!boss || boss->IsInCombat() || boss->IsImmuneToPC() || !IsOrderedOnZarithrian(botAI, boss) ||
        !TauntUsable(bot))
        return false;

    cast.target = boss;
    cast.spell = TauntName(bot);
    return true;
}
}
