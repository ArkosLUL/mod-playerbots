/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FlameLeviathanFuel.h"

#include <algorithm>
#include <tuple>

#include "FlameLeviathanCatapult.h"
#include "Group.h"
#include "Player.h"
#include "Playerbots.h"
#include "Timer.h"
#include "Unit.h"
#include "Vehicle.h"

namespace UldFlameLeviathan
{
namespace
{
uint32 FlameLeviathanEnergyDue(FlameLeviathanState const& state, Unit* demolisher)
{
    uint32 const energy = demolisher->GetPower(POWER_ENERGY);
    auto const crate = state.crateFlights.find(demolisher->GetGUID());
    return crate != state.crateFlights.end() && crate->second.Flying() ? energy + ULDUAR_FL_CRATE_CREDIT : energy;
}

uint32 FlameLeviathanThrowEnergy(Unit* demolisher)
{
    uint32 const pool = demolisher->GetMaxPower(POWER_ENERGY);
    return pool - std::min(pool, ULDUAR_FL_CATAPULT_FUEL_SLACK);
}

std::tuple<bool, uint32, ObjectGuid> FlameLeviathanCrateRank(FlameLeviathanState const& state, Player* gunner,
                                                              Unit* demolisher)
{
    return {!FlameLeviathanNextToThrow(state, gunner), FlameLeviathanEnergyDue(state, demolisher),
            demolisher->GetGUID()};
}

Player* FlameLeviathanGunnerOf(Unit* demolisher)
{
    Vehicle* kit = demolisher->GetVehicleKit();
    return kit ? FlameLeviathanSeatedPlayer(kit->GetPassenger(ULDUAR_FL_DEMOLISHER_GUNNER_SEAT), 0) : nullptr;
}
}

bool FlameLeviathanFuelledForThrow(Unit* demolisher)
{
    return demolisher && demolisher->GetPower(POWER_ENERGY) >= FlameLeviathanThrowEnergy(demolisher);
}

bool FlameLeviathanHasCrateRoom(FlameLeviathanState const& state, Player* gunner, Unit* demolisher)
{
    uint32 const due = FlameLeviathanEnergyDue(state, demolisher);
    if (due + ULDUAR_FL_CRATE_CREDIT <= demolisher->GetMaxPower(POWER_ENERGY))
        return true;

    bool const throwNear = state.shutdown.Get() || state.catapultSlots.Get();
    return throwNear && due < FlameLeviathanThrowEnergy(demolisher) && FlameLeviathanNextToThrow(state, gunner);
}

bool FlameLeviathanWantsCrateDetour(Player* bot, Unit* demolisher)
{
    if (demolisher->GetPower(POWER_ENERGY) < ULDUAR_FL_CRATE_DETOUR_ENERGY)
        return true;

    FlameLeviathanState const* state = FlameLeviathanStateOf(bot);
    Player* gunner = state && state->catapultSlots.Get() ? FlameLeviathanGunnerOf(demolisher) : nullptr;
    return gunner && FlameLeviathanNextToThrow(*state, gunner) && FlameLeviathanHasCrateRoom(*state, gunner, demolisher);
}

std::vector<Player*> FlameLeviathanCratesOwedTo(FlameLeviathanState const& state, Player* bot, Unit* demolisher)
{
    std::vector<Player*> owed;
    Group* group = bot->GetGroup();
    if (!group)
        return owed;

    auto const mine = FlameLeviathanCrateRank(state, bot, demolisher);
    for (GroupReference* gref = group->GetFirstMember(); gref; gref = gref->next())
    {
        Player* member = gref->GetSource();
        if (!member || member == bot || !GET_PLAYERBOT_AI(member) ||
            FlameLeviathanSeatOf(member) != FlameLeviathanSeat::DemolisherGunner || !FlameLeviathanCrewUsable(member))
            continue;

        Unit* hull = FlameLeviathanRiddenVehicle(member);
        if (hull && hull->IsAlive() && FlameLeviathanHasCrateRoom(state, member, hull) &&
            FlameLeviathanCrateRank(state, member, hull) < mine)
            owed.push_back(member);
    }

    return owed;
}

uint32 FlameLeviathanPyriteReserve(Unit* demolisher, Unit* boss)
{
    if (FlameLeviathanShutdown(boss))
        return 0;

    return FlameLeviathanGunnerless(demolisher) ? ULDUAR_FL_PYRITE_REFRESH_RESERVE : ULDUAR_FL_PYRITE_GUNNER_RESERVE;
}
}
