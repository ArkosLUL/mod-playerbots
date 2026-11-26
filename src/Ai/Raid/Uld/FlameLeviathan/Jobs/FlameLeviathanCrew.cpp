/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FlameLeviathanCrew.h"

#include <algorithm>
#include <vector>

#include "Creature.h"
#include "Group.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Timer.h"
#include "UldScripts.h"
#include "Unit.h"
#include "Vehicle.h"

namespace UldFlameLeviathan
{
namespace
{
bool FlameLeviathanOnFootInArena(Player* member)
{
    return FlameLeviathanSeatOf(member) == FlameLeviathanSeat::OnFoot && !member->HasAura(SPELL_FL_HOOKSHOT_AURA) &&
           FlameLeviathanInArena(member->GetPosition(), ULDUAR_FL_ON_FOOT_ARENA_MARGIN);
}

bool FlameLeviathanPickupValid(Player* bot, ObjectGuid chopperGuid, Creature*& hull)
{
    hull = bot->GetMap() ? bot->GetMap()->GetCreature(chopperGuid) : nullptr;
    if (!hull || !hull->IsAlive() || hull->GetEntry() != NPC_VEHICLE_CHOPPER)
        return false;

    Player* driver = FlameLeviathanSeatedPlayer(hull, 0);
    Vehicle* kit = hull->GetVehicleKit();
    return driver && kit && FlameLeviathanCrewUsable(driver) && !kit->GetPassenger(ULDUAR_FL_CHOPPER_REAR_SEAT);
}

ObjectGuid FlameLeviathanGunSeatHolder(Unit* demolisher)
{
    Vehicle* kit = demolisher->GetVehicleKit();
    Unit* seat = kit ? kit->GetPassenger(ULDUAR_FL_DEMOLISHER_GUNNER_SEAT) : nullptr;
    Vehicle* seatKit = seat ? seat->GetVehicleKit() : nullptr;
    if (!seatKit)
        return demolisher->GetGUID();

    if (Unit* gunner = seatKit->GetPassenger(0))
        return gunner->GetGUID();

    Unit* loaded = kit->GetPassenger(ULDUAR_FL_DEMOLISHER_CATAPULT_SEAT);
    return loaded ? loaded->GetGUID() : ObjectGuid::Empty;
}
}

void TickSeats(FlameLeviathanState& state, Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return;

    uint32 const now = getMSTime();
    std::vector<Player*> onFoot;
    std::vector<Unit*> choppers;
    std::vector<Unit*> gunnerless;
    std::vector<ObjectGuid> driven;

    for (GroupReference* gref = group->GetFirstMember(); gref; gref = gref->next())
    {
        Player* member = gref->GetSource();
        if (!member)
            continue;

        ObjectGuid const guid = member->GetGUID();
        FlameLeviathanSeat const kind = FlameLeviathanSeatOf(member);
        if (kind == FlameLeviathanSeat::None)
            state.seats.erase(guid);
        else
            state.seats.Set(guid, static_cast<uint32>(kind));

        if (kind == FlameLeviathanSeat::Catapult)
            if (Unit* demolisher = member->GetVehicleBase())
                state.origin.Set(guid, demolisher->GetGUID());

        if (kind == FlameLeviathanSeat::ChopperDriver && FlameLeviathanCrewUsable(member))
            choppers.push_back(member->GetVehicleBase());

        if (kind == FlameLeviathanSeat::DemolisherDriver)
            if (Unit* demolisher = member->GetVehicleBase())
            {
                driven.push_back(demolisher->GetGUID());
                state.gunSeats.Set(demolisher->GetGUID(), FlameLeviathanGunSeatHolder(demolisher));
                if (FlameLeviathanGunnerless(demolisher))
                    gunnerless.push_back(demolisher);
            }

        if (state.seatClaims.count(guid))
        {
            uint32 const age = getMSTimeDiff(state.claimMs[guid], now);
            bool const flying = kind == FlameLeviathanSeat::OnFoot && member->HasAura(SPELL_FL_HOOKSHOT_AURA);
            bool const keep =
                kind == FlameLeviathanSeat::Catapult || flying || age < ULDUAR_FL_SEAT_CLAIM_GRACE_MS;
            if (!keep || age >= ULDUAR_FL_SEAT_CLAIM_MS)
            {
                state.seatClaims.erase(guid);
                state.claimMs.erase(guid);
            }
        }

        if (kind == FlameLeviathanSeat::Catapult && !state.seatClaims.count(guid))
        {
            state.seatClaims.insert(guid);
            state.claimMs[guid] = now;
        }

        if (FlameLeviathanOnFootInArena(member) && !state.seatClaims.count(guid))
            onFoot.push_back(member);
        else if (state.pickup.count(guid))
        {
            state.pickup.erase(guid);
            state.pickupMs.erase(guid);
        }
    }

    std::vector<ObjectGuid> undriven;
    for (auto const& seat : state.gunSeats)
        if (std::find(driven.begin(), driven.end(), seat.first) == driven.end())
            undriven.push_back(seat.first);

    for (ObjectGuid const& demolisher : undriven)
        state.gunSeats.erase(demolisher);

    std::sort(onFoot.begin(), onFoot.end(),
              [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); });

    std::vector<ObjectGuid> taken;
    std::vector<Player*> unassigned;
    for (Player* member : onFoot)
    {
        ObjectGuid const guid = member->GetGUID();
        bool const regun = std::any_of(gunnerless.begin(), gunnerless.end(), [member](Unit* demolisher)
                                       { return member->GetExactDist2d(demolisher) <= ULDUAR_FL_REGUN_RADIUS; });

        auto const it = state.pickup.find(guid);
        Creature* hull = nullptr;
        bool const keep = !regun && it != state.pickup.end() && FlameLeviathanPickupValid(member, it->second, hull) &&
                          std::find(taken.begin(), taken.end(), it->second) == taken.end() &&
                          getMSTimeDiff(state.pickupMs[guid], now) < ULDUAR_FL_PICKUP_TIMEOUT_MS;
        if (keep)
        {
            taken.push_back(it->second);
            continue;
        }

        if (it != state.pickup.end())
        {
            state.pickup.erase(guid);
            state.pickupMs.erase(guid);
        }

        if (!regun)
            unassigned.push_back(member);
    }

    for (Player* member : unassigned)
    {
        Unit* best = nullptr;
        for (Unit* chopper : choppers)
        {
            if (!chopper || std::find(taken.begin(), taken.end(), chopper->GetGUID()) != taken.end())
                continue;

            Creature* hull = nullptr;
            if (!FlameLeviathanPickupValid(member, chopper->GetGUID(), hull))
                continue;

            if (!best || member->GetExactDist2d(chopper) < member->GetExactDist2d(best))
                best = chopper;
        }

        if (!best)
            continue;

        taken.push_back(best->GetGUID());
        state.pickup.Set(member->GetGUID(), best->GetGUID());
        state.pickupMs[member->GetGUID()] = now;
    }
}

Unit* FlameLeviathanPickupChopper(PlayerbotAI* /*botAI*/, Player* member)
{
    if (!member)
        return nullptr;

    FlameLeviathanState const* state = FlameLeviathanStateOf(member);
    if (!state)
        return nullptr;

    auto const it = state->pickup.find(member->GetGUID());
    if (it == state->pickup.end())
        return nullptr;

    Creature* hull = nullptr;
    return FlameLeviathanPickupValid(member, it->second, hull) ? hull : nullptr;
}

Player* FlameLeviathanPickupFor(Player* driver)
{
    Unit* chopper = driver && FlameLeviathanIsDriver(driver) ? driver->GetVehicleBase() : nullptr;
    if (!chopper || chopper->GetEntry() != NPC_VEHICLE_CHOPPER)
        return nullptr;

    FlameLeviathanState const* state = FlameLeviathanStateOf(driver);
    if (!state)
        return nullptr;

    for (auto const& [member, hull] : state->pickup)
    {
        if (hull != chopper->GetGUID())
            continue;

        Player* player = ObjectAccessor::GetPlayer(*driver, member);
        if (player && FlameLeviathanSeatOf(player) == FlameLeviathanSeat::OnFoot)
            return player;
    }

    return nullptr;
}

Unit* FlameLeviathanFerryTarget(PlayerbotAI* /*botAI*/, Player* passenger, Unit* from)
{
    if (!passenger || !from)
        return nullptr;

    if (FlameLeviathanState const* state = FlameLeviathanStateOf(passenger))
        if (auto const it = state->origin.find(passenger->GetGUID()); it != state->origin.end())
            if (Creature* own = passenger->GetMap()->GetCreature(it->second); own && FlameLeviathanGunnerless(own))
                return own;

    Group* group = passenger->GetGroup();
    if (!group)
        return nullptr;

    Unit* best = nullptr;
    for (GroupReference* gref = group->GetFirstMember(); gref; gref = gref->next())
    {
        Player* member = gref->GetSource();
        if (!member || FlameLeviathanSeatOf(member) != FlameLeviathanSeat::DemolisherDriver)
            continue;

        Unit* demolisher = member->GetVehicleBase();
        if (!FlameLeviathanGunnerless(demolisher))
            continue;

        if (!best || from->GetExactDist2d(demolisher) < from->GetExactDist2d(best))
            best = demolisher;
    }

    return best;
}
}
