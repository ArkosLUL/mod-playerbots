/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FlameLeviathanBoarding.h"

#include <algorithm>
#include <array>
#include <limits>

#include "FlameLeviathanCrew.h"
#include "MotionMaster.h"
#include "RaidDifficulty.h"
#include "UldScripts.h"
#include "Vehicle.h"
#include "WorldPacket.h"
#include "WorldSession.h"

namespace UldFlameLeviathan
{
namespace
{
constexpr uint32 ULDUAR_FL_PLAN_CACHE_MS = 1000;

constexpr std::array BOARDING_SEATS = {Seat::SiegeDriver, Seat::DemolisherDriver, Seat::ChopperDriver,
                                       Seat::DemolisherGunner, Seat::SiegeGunner};

enum class SeatRole : uint8
{
    Tank,
    Heal,
    RangedDps,
    Hunter,
    MeleeDps
};

constexpr std::pair<Seat, SeatRole> FIRST_PICKS[] = {
    {Seat::DemolisherGunner, SeatRole::RangedDps}, {Seat::DemolisherGunner, SeatRole::Hunter},
    {Seat::SiegeDriver, SeatRole::Tank},           {Seat::SiegeDriver, SeatRole::MeleeDps},
    {Seat::DemolisherDriver, SeatRole::Heal},      {Seat::ChopperDriver, SeatRole::Heal},
    {Seat::SiegeGunner, SeatRole::MeleeDps}};

struct Candidate
{
    ObjectGuid guid;
    SeatRole role;
    Seat seat = Seat::None;
};

SeatRole RoleOf(Player* member)
{
    if (PlayerbotAI::IsTank(member, true))
        return SeatRole::Tank;

    if (PlayerbotAI::IsHeal(member, true))
        return SeatRole::Heal;

    if (PlayerbotAI::IsRangedDps(member, true))
        return member->getClass() == CLASS_HUNTER ? SeatRole::Hunter : SeatRole::RangedDps;

    return SeatRole::MeleeDps;
}

std::unordered_map<ObjectGuid, Seat> SeatPlan(Player* bot)
{
    std::unordered_map<Seat, int32> open;
    for (Seat const seat : BOARDING_SEATS)
        open[seat] = IsRaid25Man(bot) ? 5 : 2;

    std::vector<Candidate> onFoot;
    for (Player* member : Raiders(bot))
    {
        Seat const seat = SeatOf(member);
        if (open.contains(seat))
            --open[seat];
        else if (seat == Seat::OnFoot && AiOf(member))
            onFoot.push_back({member->GetGUID(), RoleOf(member)});
    }
    std::ranges::sort(onFoot, {}, [](Candidate const& each) { return each.guid.GetRawValue(); });

    auto const deal = [&](Seat seat, std::optional<SeatRole> role)
    {
        for (Candidate& each : onFoot)
            if (open[seat] > 0 && each.seat == Seat::None && (!role || each.role == *role))
            {
                each.seat = seat;
                --open[seat];
            }
    };
    for (auto const& [seat, role] : FIRST_PICKS)
        deal(seat, role);
    for (Seat const seat : BOARDING_SEATS)
        deal(seat, std::nullopt);

    std::unordered_map<ObjectGuid, Seat> plan;
    for (Candidate const& each : onFoot)
        plan[each.guid] = each.seat;

    return plan;
}

Seat PlannedSeat(Player* bot)
{
    FlameLeviathanState const* state = StateOf(bot);
    if (!state)
        return Seat::None;

    auto const it = state->plan.find(bot->GetGUID());
    return it != state->plan.end() ? it->second : Seat::None;
}

bool IsOpenFor(Unit* hull, Seat seat, bool& waiting)
{
    Vehicle* kit = hull->GetVehicleKit();
    if (!kit || (!kit->IsVehicleInUse() && !hull->HasNpcFlag(UNIT_NPC_FLAG_SPELLCLICK)))
        return false;

    uint32 const entry = hull->GetEntry();
    bool const driven = kit->GetPassenger(0) != nullptr;
    switch (seat)
    {
        case Seat::SiegeDriver:
            return entry == NPC_SALVAGED_SIEGE_ENGINE && !driven;
        case Seat::DemolisherDriver:
            return entry == NPC_SALVAGED_DEMOLISHER && !driven;
        case Seat::ChopperDriver:
            return entry == NPC_VEHICLE_CHOPPER && !driven;
        case Seat::SiegeGunner:
        {
            Unit* turret = entry == NPC_SALVAGED_SIEGE_ENGINE ? kit->GetPassenger(7) : nullptr;
            if (!turret || !turret->GetVehicleKit() || turret->GetVehicleKit()->IsVehicleInUse())
                return false;
            break;
        }
        default:
        {
            Unit* gun = entry == NPC_SALVAGED_DEMOLISHER ? GunOf(hull) : nullptr;
            if (!gun || PassengerOf(gun, 0) || PassengerOf(hull, ULDUAR_FL_DEMOLISHER_CATAPULT_SEAT))
                return false;
            break;
        }
    }

    waiting = waiting || !driven;
    return driven;
}
}

void DealSeats(FlameLeviathanState& state, Player* bot)
{
    if (SeatOf(bot) != Seat::OnFoot || Engaged(bot))
        return;

    uint32 const now = getMSTime();
    if (state.planMs && getMSTimeDiff(state.planMs, now) < ULDUAR_FL_PLAN_CACHE_MS &&
        state.plan.contains(bot->GetGUID()))
        return;

    state.plan = SeatPlan(bot);
    state.planMs = now;
}

Unit* VehicleToBoard(Player* bot)
{
    if (bot->GetMapId() != ULDUAR_MAP_ID || !bot->IsAlive() || bot->GetVehicle() ||
        bot->HasAura(SPELL_FL_HOOKSHOT_AURA) ||
        bot->GetMotionMaster()->GetCurrentMovementGeneratorType() == EFFECT_MOTION_TYPE)
        return nullptr;

    std::vector<Unit*> const hulls =
        Listed(bot, GuidsFrom(bot, "nearest vehicles far"),
               {NPC_SALVAGED_DEMOLISHER, NPC_SALVAGED_SIEGE_ENGINE, NPC_VEHICLE_CHOPPER});
    bool waiting = false;
    auto const nearest = [&](Seat seat, float maxDist = std::numeric_limits<float>::max())
    {
        return Lowest(
            hulls,
            [&](Unit* hull)
            {
                return hull->IsAlive() && !hull->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) &&
                       bot->GetExactDist(hull) <= maxDist && IsOpenFor(hull, seat, waiting) &&
                       !(seat == Seat::DemolisherGunner && IsBarredFromGun(bot, hull));
            },
            [bot](Unit* hull) { return bot->GetExactDist(hull); });
    };

    if (Engaged(bot))
    {
        if (Unit* hull = nearest(Seat::DemolisherGunner, ULDUAR_FL_REGUN_RADIUS))
            return hull;

        if (Unit* chopper = PickupChopper(bot))
            return chopper;
    }
    else if (Seat const planned = PlannedSeat(bot); planned != Seat::None)
    {
        Unit* hull = nearest(planned);
        if (hull || waiting)
            return hull;
    }

    for (Seat const seat : BOARDING_SEATS)
        if (Unit* hull = nearest(seat))
            return hull;

    return nullptr;
}

bool BoardVehicle(RaidWalkAction& act, Player* bot)
{
    Unit* hull = VehicleToBoard(bot);
    if (!hull)
        return false;

    if (bot->GetDistance(hull) > INTERACTION_DISTANCE)
        return act.MoveTo(hull, 0.0f,
                          Engaged(bot) ? MovementPriority::MOVEMENT_COMBAT : MovementPriority::MOVEMENT_NORMAL);

    AiOf(bot)->RemoveShapeshift();
    hull->HandleSpellClick(bot);
    if (!bot->GetVehicle())
        return false;

    WorldPacket packet;
    bot->GetSession()->HandleCancelMountAuraOpcode(packet);
    return true;
}
}
