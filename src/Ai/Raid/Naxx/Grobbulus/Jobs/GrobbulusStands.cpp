/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GrobbulusStands.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "GrobbulusInjections.h"
#include "GrobbulusSlimes.h"
#include "GrobbulusState.h"
#include "NaxxHold.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include <cmath>

namespace NaxxGrobbulus
{
namespace
{
constexpr uint32 STOPS = 12;
constexpr float STOP_DEGREES = 360.0f / STOPS;
constexpr float STOP_YARDS = 35.0f;
constexpr float HE_ARRIVED_YARDS = 12.0f;
constexpr float OUTSIDE_YARDS = 5.0f;
constexpr float UNDER_HIM_YARDS = 8.0f;

constexpr float CAMP_TOLERANCE = 5.0f;
constexpr float CLOUD_MARGIN = 2.0f;
constexpr float MELEE_TOLERANCE = 2.5f;

constexpr float SLIME_YARDS = 22.0f;
constexpr float SLIME_TOLERANCE = 4.0f;

constexpr uint32 BURST_LATEST_MS = 15000;

Point StopAt(uint32 stop) { return Ahead(ROOM_CENTER, Radians(STOP_DEGREES * stop), STOP_YARDS); }

uint32 NearestStop(Player* bot)
{
    long const stop = std::lround(HisBearing(bot) / Radians(STOP_DEGREES));
    return static_cast<uint32>(stop + STOPS) % STOPS;
}

bool AtStop(Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    return !boss->isMoving() && Distance(At(boss), StopAt(GrobbulusStateOf(bot).stop.Get())) <= HE_ARRIVED_YARDS;
}

std::optional<Stand> OnFloor(std::optional<Point> const& at, float tolerance)
{
    return at ? std::optional<Stand>({*at, tolerance, false, FLOOR_Z}) : std::nullopt;
}

std::optional<Point> DryPoint(Player* bot, Point from, float bearing, float yards, std::vector<float> const& turns,
                              float margin)
{
    std::vector<Point> points;
    for (float const degrees : turns)
        points.push_back(Ahead(from, bearing + Radians(degrees), yards));

    return FirstStand(points, [=](Point at) { return !InCloud(bot, at, margin); });
}

std::optional<Stand> MeleePlace(Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    if (boss->isMoving() || CurrentTargetOf(bot) != boss)
        return std::nullopt;

    return OnFloor(DryPoint(bot, At(boss), Bearing(At(boss), ROOM_CENTER), MeleeStandReach(bot, boss),
                            {0.0f, 30.0f, -30.0f, 60.0f, -60.0f, 90.0f, -90.0f}, CLOUD_MARGIN + MELEE_TOLERANCE),
                   MELEE_TOLERANCE);
}

bool Braked(Player* bot) { return Fighting(bot) && GrobbulusStateOf(bot).braked.count(bot->GetGUID()); }

bool Brakes(Player* member) { return IsRaidDpsBot(member) && !StandsOff(member); }
}

std::optional<Stand> TankPlace(Player* bot)
{
    if (!Fighting(bot) || MainTank(bot) != bot || HeldBy(ViewOf(bot).boss) != bot)
        return std::nullopt;

    return AtStop(bot) ? Stand{Ahead(At(ViewOf(bot).boss), HisBearing(bot), OUTSIDE_YARDS), STAND_TOLERANCE, false, FLOOR_Z}
                       : Stand{StopAt(GrobbulusStateOf(bot).stop.Get()), STAND_TOLERANCE, false, FLOOR_Z};
}

std::optional<Stand> CampPlace(Player* bot)
{
    if (!Fighting(bot) || !StandsOff(bot) || SpotOf(bot))
        return std::nullopt;

    std::vector<Point> camps = {ROOM_CENTER};
    for (float const yards : {5.0f, 10.0f, 15.0f})
        for (uint32 turn = 0; turn < STOPS; ++turn)
            camps.push_back(Ahead(ROOM_CENTER, Radians(STOP_DEGREES * turn), yards));

    return OnFloor(FirstStand(camps, [bot](Point at) { return !InCloud(bot, at, CAMP_TOLERANCE + CLOUD_MARGIN); }),
                   CAMP_TOLERANCE);
}

std::optional<Stand> FightPlace(Player* bot)
{
    if (!Fighting(bot) || StandsOff(bot) || SpotOf(bot) || MainTank(bot) == bot)
        return std::nullopt;

    return HoldsSlime(bot) ? OnFloor(DryPoint(bot, ROOM_CENTER, HisBearing(bot), SLIME_YARDS,
                                              {40.0f, -40.0f, 60.0f, -60.0f, 90.0f, -90.0f}, CLOUD_MARGIN + SLIME_TOLERANCE),
                                     SLIME_TOLERANCE)
                           : MeleePlace(bot);
}

bool HoldsPlace(Player* bot) { return SpotOf(bot) || TankPlace(bot) || CampPlace(bot) || FightPlace(bot); }

bool VetoEarlyBurst(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    return Fighting(bot) && !GrobbulusStateOf(bot).burst.Get() && EncounterHelpers::IsDpsCooldownAction(bot, action);
}

bool VetoThreat(Player* bot, Action* action, RaidSplashCache& splash)
{
    return Braked(bot) && DamagesHeld(bot, action, splash, ViewOf(bot).boss);
}

void KeepBrake(Player* bot)
{
    if (Braked(bot))
        EncounterHelpers::StopAttackingTarget(bot, ViewOf(bot).boss);
}

void UpdateBrake(GrobbulusEncounterState& state, Player* bot)
{
    UpdateBraked(state.braked, bot, ViewOf(bot).boss, MainTank(bot), &Brakes);
}

void UpdateStop(GrobbulusEncounterState& state, Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    Player* holder = HeldBy(boss);
    if (!holder || !PlayerbotAI::IsTank(holder))
    {
        state.burst = state.burst.Get() || FightMs(bot) >= BURST_LATEST_MS;
        return;
    }

    if (!state.onCircle)
        state.stop = NearestStop(bot);
    state.onCircle = true;

    for (Creature* cloud : ViewOf(bot).clouds)
        if (state.countedClouds.insert(cloud->GetGUID()).second && Distance(At(cloud), At(boss)) <= UNDER_HIM_YARDS)
            state.stop = (state.stop.Get() + 1) % STOPS;

    state.burst = state.burst.Get() || AtStop(bot) || FightMs(bot) >= BURST_LATEST_MS;
}
}
