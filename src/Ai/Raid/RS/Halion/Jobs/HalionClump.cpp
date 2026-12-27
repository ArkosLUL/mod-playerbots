/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionClump.h"

#include <algorithm>
#include <cmath>

#include "HalionBall.h"
#include "HalionCarriers.h"
#include "HalionCommon.h"
#include "HalionHoming.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
using RsHalionPlan::Bearing;
using RsHalionPlan::ClumpPlace;
using RsHalionPlan::ClumpRow;
using RsHalionPlan::ClumpRules;
using RsHalionPlan::DEG;
using RsHalionPlan::Distance;
using RsHalionPlan::Polar;
using RsHalionPlan::TankWalk;
using RsHalionPlan::Volley;

constexpr float TANK_OUT = 16.0f;
constexpr float TANK_NEAREST = 14.0f;
constexpr float TANK_FARTHEST = 19.0f;
constexpr float TANK_IN_FRONT = 8.0f;
constexpr float TANK_EARLY = 4.0f;
constexpr float TANK_AHEAD = 1.0f;
constexpr float HOME_PLAY = 4.0f;
constexpr float FACE_STEP = 10.0f;
constexpr float BEAM_KEEP = 4.0f;
constexpr float BEAM_AHEAD = 1.0f;
constexpr float CARRIER_APART = 13.0f;
constexpr float SPREE_BEFORE = 6.0f;
constexpr uint32 SPREE_AFTER_MS = 10000;

ClumpRow RowOf(Player* player)
{
    if (IsShooter(player))
        return ClumpRow::Shooter;

    return PlayerbotAI::IsMelee(player) && !IsHealer(player) ? ClumpRow::Melee : ClumpRow::Ranged;
}

HalionPlaces const& PlacesOf(HalionClump const& clump, ClumpRow row)
{
    return row == ClumpRow::Melee ? clump.melee : row == ClumpRow::Shooter ? clump.shooters : clump.ranged;
}

std::vector<Circle> ClumpHazards(HalionState const& state, Player* bot, uint32 now)
{
    std::vector<Circle> hazards = FiresIn(state, HalionRealm::Twilight, now);
    for (auto const& [guid, carrier] : state.carriers)
    {
        Player* player = carrier.realm == HalionRealm::Twilight && IsOverdueCarrier(carrier, now) ? PlayerOf(bot, guid)
                                                                                                  : nullptr;
        if (player)
            hazards.push_back({At(player), CARRIER_APART});
    }

    return hazards;
}

bool WalksVolley(Volley const& volley) { return volley.startsIn <= TANK_EARLY && volley.endsIn > 0.0f; }

bool HoldsByPlan(HalionState const& state, Player* tank)
{
    return IsDutyBot(tank) && DutyOf(state, tank) == Duty::TwilightTank && RealmOf(tank) == HalionRealm::Twilight;
}

void PlaceTank(HalionState& state, Player* bot, uint32 now)
{
    HalionClump& clump = state.clump;
    HalionDragon& dragon = state.twilight;
    Volley const volley = VolleyOf(state, now);
    Player* holder = HolderOf(state, bot, Duty::TwilightTank);
    bool const waits = !WalksVolley(volley);
    if (waits && HoldsByPlan(state, holder))
        SteerDragon(dragon, holder, HOME_PLAY, volley.startsIn - TANK_EARLY, clump.hazards, nullptr, now);
    else
        ReleaseDragon(dragon);

    clump.dragon = clump.known ? AnchorBy(clump.dragon, dragon, now) : dragon.at;
    if (!waits)
        return;

    Player* tank = PlayerOf(bot, dragon.victim);
    if (dragon.homing.leads)
        clump.tankBearing = Bearing(HALION_HOME, dragon.homing.to);
    else if (IsTankPlayer(tank) && !HoldsByPlan(state, tank))
    {
        if (Distance(At(tank), clump.dragon) >= TANK_IN_FRONT)
            clump.tankBearing = Bearing(clump.dragon, At(tank));
    }
    else if (!holder || IsDutyBot(holder))
        clump.tankBearing = RsHalionPlan::TankWaitBearing(CutterNow(state, now), volley, clump.dragon,
                                                          clump.tankBearing, TANK_OUT, TANK_EARLY);
}

float FacingAhead(HalionState const& state, Player* bot, uint32 now)
{
    HalionClump const& clump = state.clump;
    Player* tank = PlayerOf(bot, state.twilight.victim);
    if (!IsTankPlayer(tank) || state.twilight.homing.leads)
        return clump.tankBearing;

    Volley const volley = VolleyOf(state, now);
    bool const waits = !WalksVolley(volley);
    bool const planned = HoldsByPlan(state, tank);
    if ((waits && !planned) || (!waits && Distance(At(tank), clump.dragon) < TANK_IN_FRONT))
        return clump.tankBearing;

    Point const from = waits ? Polar(clump.dragon, clump.tankBearing, TANK_OUT) : At(tank);
    return RsHalionPlan::TankBearingAtStart(CutterNow(state, now), volley, clump.dragon, from);
}

uint32 InSteps(float bearing)
{
    uint32 const steps = static_cast<uint32>(std::lround(RsHalionPlan::Turn(bearing, 2.0f * RsHalionPlan::PI) /
                                                         (FACE_STEP * DEG)));
    return steps * static_cast<uint32>(FACE_STEP) % 360;
}

void DealRows(HalionClump& clump, HalionState const& state, std::vector<Player*> const& members)
{
    std::vector<ObjectGuid> melee;
    std::vector<ObjectGuid> ranged;
    std::vector<ObjectGuid> shooters;
    for (Player* member : LivingIn(members, HalionRealm::Twilight))
        if (DutyOf(state, member) != Duty::TwilightTank)
        {
            ClumpRow const row = RowOf(member);
            std::vector<ObjectGuid>& crew =
                row == ClumpRow::Melee ? melee : row == ClumpRow::Shooter ? shooters : ranged;
            crew.push_back(member->GetGUID());
        }

    for (std::vector<ObjectGuid>* crew : {&melee, &ranged, &shooters})
        std::sort(crew->begin(), crew->end());

    DealPlaces(clump.melee, melee);
    DealPlaces(clump.ranged, ranged);
    DealPlaces(clump.shooters, shooters);
}
}

void UpdateClump(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    HalionClump& clump = state.clump;
    if (!state.twilight.active)
    {
        clump = HalionClump{};
        return;
    }

    clump.hazards = ClumpHazards(state, bot, now);
    PlaceTank(state, bot, now);
    clump.facing = FacingAhead(state, bot, now);
    state.clumpFace = InSteps(clump.facing);

    Cutter const cutter = CutterNow(state, now);
    Volley const volley = VolleyOf(state, now);
    ClumpRules rules;
    rules.flank = RsHalionPlan::ClumpFlank(cutter, volley, clump.dragon, clump.facing, rules, clump.hazards);
    state.clumpFlank = static_cast<uint32>(std::lround(rules.flank / DEG));
    clump.bearing =
        clump.known
            ? RsHalionPlan::ClumpBearing(cutter, volley, clump.dragon, clump.facing, clump.bearing, rules)
            : RsHalionPlan::Signed(clump.facing + rules.flank);
    clump.known = true;
    DealRows(clump, state, members);
}

float BeamHoldsOff(HalionState const& state, Point at, uint32 now)
{
    return RsHalionPlan::GapLasts(CutterNow(state, now), VolleyOf(state, now), at, BEAM_KEEP, BEAM_AHEAD);
}

bool VolleyRuns(HalionState const& state, uint32 now)
{
    Volley const volley = VolleyOf(state, now);
    return volley.startsIn <= BEAM_AHEAD && volley.endsIn > 0.0f;
}

Point ClumpPlaceOf(HalionState const& state, Player* bot, uint32 now, bool& urgent)
{
    HalionClump const& clump = state.clump;
    ClumpRow const row = RowOf(bot);
    HalionPlaces const& places = PlacesOf(clump, row);
    auto const mine = places.index.find(bot->GetGUID());
    ClumpPlace const place = RsHalionPlan::PlaceInClump(row, mine != places.index.end() ? mine->second : 0);
    Cutter const cutter = CutterNow(state, now);
    Volley const volley = VolleyOf(state, now);
    Point const spot = RsHalionPlan::ClumpShift(cutter, volley, clump.dragon, clump.facing,
                                                Polar(clump.dragon, clump.bearing + place.off, place.out),
                                                ClumpRules{}, clump.hazards);

    Point const from = At(bot);
    urgent = BeamHoldsOff(state, from, now) < BEAM_AHEAD;
    return RsHalionPlan::ClumpStep(cutter, volley, from, spot, RunSpeed(bot));
}

Point TwilightTankPlaceOf(HalionState& state, Player* bot, uint32 now, bool& urgent)
{
    HalionClump& clump = state.clump;
    Cutter const cutter = CutterNow(state, now);
    Volley const volley = VolleyOf(state, now);
    Point const from = At(bot);
    float const out = Distance(from, clump.dragon);
    urgent = WalksVolley(volley);
    if (urgent)
    {
        if (out >= TANK_IN_FRONT)
        {
            TankWalk const walk =
                RsHalionPlan::FollowGap(cutter, volley, clump.dragon, from, TANK_OUT, TANK_EARLY, TANK_AHEAD);
            clump.tankBearing = walk.bearing;
            if (!walk.moves && out >= TANK_NEAREST && out <= TANK_FARTHEST)
                return from;
        }

        return RsHalionPlan::ClumpStep(cutter, volley, from, Polar(clump.dragon, clump.tankBearing, TANK_OUT),
                                       RunSpeed(bot));
    }

    HalionDragon const& dragon = state.twilight;
    if (dragon.homing.leads && dragon.victim == bot->GetGUID())
        return dragon.homing.to;

    return RsHalionPlan::ShiftStand(clump.dragon, Polar(clump.dragon, clump.tankBearing, TANK_OUT), clump.hazards,
                                    nullptr, 0.0f);
}

Point TwilightLurePlaceOf(HalionState const& state, Player* bot, uint32 now)
{
    HalionClump const& clump = state.clump;
    Point const stand = RsHalionPlan::ShiftStand(
        clump.dragon, Polar(clump.dragon, clump.tankBearing, TANK_OUT), clump.hazards, nullptr, 0.0f);
    return RsHalionPlan::ClumpStep(CutterNow(state, now), VolleyOf(state, now), At(bot), stand, RunSpeed(bot));
}

bool IsHalionSpreeHeld(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    if (!state || RealmOf(botAI->GetBot()) != HalionRealm::Twilight)
        return false;

    uint32 const now = getMSTime();
    uint32 const shotMs = state->cutter.shotMs;
    return VolleyOf(*state, now).startsIn <= SPREE_BEFORE || (shotMs && getMSTimeDiff(shotMs, now) < SPREE_AFTER_MS);
}
}
