/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FlameLeviathanFuel.h"

#include <algorithm>
#include <tuple>

#include "CharmInfo.h"
#include "FlameLeviathanCatapult.h"
#include "FlameLeviathanRam.h"
#include "Group.h"
#include "Player.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellMgr.h"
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
        if (!member || member == bot || FlameLeviathanSeatOf(member) != FlameLeviathanSeat::DemolisherGunner ||
            !FlameLeviathanCrewUsable(member))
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

Aura* FlameLeviathanTrackBarrels(Player* driver, Unit* demolisher, Unit* boss)
{
    FlameLeviathanBarrels& barrels = Mine(driver).barrels;
    std::vector<uint32>& inFlight = barrels.inFlight;
    Aura* own = boss->GetAura(SPELL_FL_BLUE_PYRITE_DOT, demolisher->GetGUID());
    uint8 const stacks = own ? own->GetStackAmount() : 0;
    int32 const duration = own ? own->GetDuration() : 0;
    uint32 const now = getMSTime();

    if (own && !inFlight.empty() &&
        (stacks > barrels.lastStacks || duration > barrels.lastDurationMs + ULDUAR_FL_PYRITE_LANDING_JUMP_MS))
    {
        barrels.leadMs = std::clamp<uint32>(getMSTimeDiff(inFlight.front(), now), ULDUAR_FL_PYRITE_FLIGHT_MIN_MS,
                                            ULDUAR_FL_PYRITE_FLIGHT_TIMEOUT_MS);
        size_t const landed = std::min<size_t>(std::max(int(stacks) - int(barrels.lastStacks), 1), inFlight.size());
        inFlight.erase(inFlight.begin(), inFlight.begin() + landed);
    }

    std::erase_if(inFlight,
                  [now](uint32 cast) { return getMSTimeDiff(cast, now) >= ULDUAR_FL_PYRITE_FLIGHT_TIMEOUT_MS; });

    barrels.lastStacks = stacks;
    barrels.lastDurationMs = duration;
    return own;
}

bool FlameLeviathanPyriteRunsOut(Player* driver, Aura* own)
{
    FlameLeviathanBarrels const& barrels = Mine(driver).barrels;
    return own && barrels.inFlight.empty() &&
           own->GetDuration() <= int32(barrels.leadMs + ULDUAR_FL_PYRITE_REFRESH_SLACK_MS);
}

bool FlameLeviathanBarrelReady(Unit* demolisher)
{
    SpellInfo const* barrel = sSpellMgr->GetSpellInfo(SPELL_FL_HURL_PYRITE_BARREL);
    SpellHistory* history = demolisher->GetSpellHistory();
    return barrel && !history->HasCooldown(SPELL_FL_HURL_PYRITE_BARREL) &&
           !(demolisher->GetCharmInfo() && history->HasGlobalCooldown(barrel));
}

bool FlameLeviathanBarrelCostsBoost(Player* driver, Unit* demolisher)
{
    Player* gunner = FlameLeviathanGunnerOf(demolisher);
    if (!gunner || !(FlameLeviathanIsPursued(driver) || FlameLeviathanIsRamTarget(driver)))
        return false;

    // a barrel drains the gunner's own bar too, and that one pays for the speed boost
    uint32 const energy = gunner->GetVehicleBase()->GetPower(POWER_ENERGY);
    return energy >= ULDUAR_FL_INCREASED_SPEED_COST &&
           energy < ULDUAR_FL_INCREASED_SPEED_COST + ULDUAR_FL_PYRITE_BARREL_COST;
}
}
