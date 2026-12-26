/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubrekhanStands.h"

#include "AnubrekhanState.h"
#include "AnubrekhanSwarm.h"
#include "AnubrekhanTargets.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"

#include <algorithm>

namespace NaxxAnubrekhan
{
namespace
{
constexpr float ROOM_RADIUS = 52.0f;

constexpr float SPAWN_TANK_YARDS = 9.0f;
constexpr float SPAWN_TANK_DEGREES = 45.0f;
constexpr float TANK_TOLERANCE = 3.0f;

constexpr float SLOT_ARC_DEGREES = 240.0f;
constexpr float DEALER_YARDS = 22.0f;
constexpr float HEALER_YARDS = 26.0f;
constexpr float SLOT_TOLERANCE = 3.0f;
constexpr float SLOT_DRIFT = 8.0f;

constexpr float STACK_RING_10 = 4.0f;
constexpr float STACK_RING = 2.0f;
constexpr float STACK_TOLERANCE = 1.5f;
constexpr float PACK_YARDS = 3.5f;
constexpr float PACK_TOLERANCE = 1.0f;

constexpr float GUARD_YARDS = 10.0f;
constexpr float GUARD_DEGREES = 45.0f;
constexpr float GUARD_WALL_RADIUS = 35.0f;
constexpr float WALL_TOLERANCE = 5.0f;

struct Turn
{
    std::size_t index = 0;
    std::size_t count = 1;
};

Point InsideRoom(Point point)
{
    float const out = Distance(ROOM_CENTRE, point);
    return out <= ROOM_RADIUS ? point : Ahead(ROOM_CENTRE, Bearing(ROOM_CENTRE, point), ROOM_RADIUS);
}

Turn TurnInRing(Player* bot)
{
    std::vector<Player*> ring = LivingRaiders(bot);
    std::erase_if(ring, [](Player* member) { return !StandsOff(member); });
    std::sort(ring.begin(), ring.end(), [](Player* lhs, Player* rhs) { return lhs->GetGUID() < rhs->GetGUID(); });
    auto const own = std::find(ring.begin(), ring.end(), bot);
    return own == ring.end() ? Turn{} : Turn{static_cast<std::size_t>(own - ring.begin()), ring.size()};
}

Point WallPlace(Player* bot) { return Ahead(ROOM_CENTRE, GuardWallBearing(bot), GUARD_WALL_RADIUS); }

Stand StackStand(Player* bot)
{
    Player* tank = TankAt(ViewOf(bot).tanks, 0);
    if (CarriesPack(bot) && tank)
        return {Ahead(ROOM_CENTRE, Bearing(ROOM_CENTRE, At(tank)), PACK_YARDS), PACK_TOLERANCE, true, FLOOR_Z};

    Turn const turn = TurnInRing(bot);
    float const bearing = 2.0f * RAID_PI * turn.index / turn.count;
    float const yards = IsSmallRaid(bot) ? STACK_RING_10 : STACK_RING;
    return {Ahead(ROOM_CENTRE, bearing, yards), STACK_TOLERANCE, true, FLOOR_Z};
}

std::optional<Stand> SpawnTankStand(Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    if (AnubrekhanStateOf(bot).swarms.Get() || HeldBy(boss) != bot)
        return std::nullopt;

    Position const home = boss->GetHomePosition();
    Point const spawn = {home.GetPositionX(), home.GetPositionY()};
    float const bearing = Bearing(ROOM_CENTRE, spawn) + Radians(SPAWN_TANK_DEGREES);
    return Stand{InsideRoom(Ahead(spawn, bearing, SPAWN_TANK_YARDS)), TANK_TOLERANCE, false, FLOOR_Z};
}
}

std::optional<Stand> SwarmStand(Player* bot)
{
    if (IsBossTank(bot))
        return KiteStand(bot);

    if (HoldsSlot(bot))
        return RaidGathers(bot) ? std::optional<Stand>(StackStand(bot)) : std::nullopt;

    return WaitsAtWall(bot) ? std::optional<Stand>({WallPlace(bot), WALL_TOLERANCE, true, FLOOR_Z}) : std::nullopt;
}

std::optional<Stand> GuardStand(Player* bot)
{
    if (!IsGuardTank(bot) || LooseGuard(bot))
        return std::nullopt;

    if (SwarmLive(bot))
        return Stand{WallPlace(bot), TANK_TOLERANCE, true, FLOOR_Z};

    FightView const& view = ViewOf(bot);
    if (view.guards.empty())
        return std::nullopt;

    float const outward = Bearing(ROOM_CENTRE, At(view.boss));
    float const bearing = outward - AnubrekhanStateOf(bot).swarmTurn * Radians(GUARD_DEGREES);
    return Stand{InsideRoom(Ahead(At(view.boss), bearing, GUARD_YARDS)), TANK_TOLERANCE, false, FLOOR_Z};
}

std::optional<Stand> Place(Player* bot)
{
    if (IsBossTank(bot))
        return SwarmLive(bot) ? std::nullopt : SpawnTankStand(bot);

    auto const& slots = AnubrekhanStateOf(bot).slots;
    auto const slot = HoldsSlot(bot) ? slots.find(bot->GetGUID()) : slots.end();
    return slot == slots.end() ? std::nullopt
                               : std::optional<Stand>({slot->second.at, SLOT_TOLERANCE, false, FLOOR_Z});
}

bool WaitsAtWall(Player* bot) { return IsFreeMelee(bot) && SwarmLive(bot) && !RekhanTarget(bot); }

bool HoldsGuards(Player* bot) { return GuardStand(bot).has_value(); }

bool PlacedInSwarm(Player* bot)
{
    return SwarmLive(bot) && (IsBossTank(bot) || HoldsSlot(bot) || WaitsAtWall(bot) || HoldsGuards(bot));
}

void UpdateSlot(AnubrekhanEncounterState& state, Player* bot)
{
    if (!HoldsSlot(bot) || RaidGathers(bot))
    {
        state.slots.erase(bot->GetGUID());
        return;
    }

    Point const boss = At(ViewOf(bot).boss);
    auto const [known, fresh] = state.slots.try_emplace(bot->GetGUID());
    RangedSlot& slot = known->second;
    if (fresh)
    {
        Turn const turn = TurnInRing(bot);
        float const share = (static_cast<float>(turn.index) + 0.5f) / static_cast<float>(turn.count) - 0.5f;
        slot.bearing = Bearing(boss, ROOM_CENTRE) + share * Radians(SLOT_ARC_DEGREES);
        slot.yards = PlayerbotAI::IsHeal(bot) ? HEALER_YARDS : DEALER_YARDS;
    }

    Point const want = InsideRoom(Ahead(boss, slot.bearing, slot.yards));
    if (fresh || Distance(slot.at, want) > SLOT_DRIFT)
        slot.at = want;
}

void NoteDuty(Player* bot)
{
    if (!RaidObs::Active())
        return;

    char const* duty = "free";
    if (Kites(bot))
        duty = KiteStand(bot) ? "kite" : "ahead";
    else if (IsBossTank(bot))
        duty = "boss";
    else if (HoldsGuards(bot))
        duty = SwarmLive(bot) ? "guard wall" : "guard";
    else if (CarriesPack(bot))
        duty = "pack";
    else if (WaitsAtWall(bot))
        duty = "wall";
    else if (HoldsSlot(bot))
        duty = RaidGathers(bot) ? "stack" : "slot";

    NoteDerived(bot, "rekhan.duty", duty);
}
}
