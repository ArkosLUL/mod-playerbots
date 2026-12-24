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
#include "Player.h"
#include "PlayerbotAI.h"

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

constexpr float DRAGON_PLAY = 2.0f;
constexpr float TANK_OUT = 16.0f;
constexpr float TANK_NEAREST = 14.0f;
constexpr float TANK_FARTHEST = 19.0f;
constexpr float TANK_IN_FRONT = 8.0f;
constexpr float TANK_EARLY = 4.0f;
constexpr float TANK_AHEAD = 1.0f;
constexpr float HOME_PLAY = 3.0f;
constexpr float PULL_BACK_OUT = 20.0f;
constexpr float PULL_BACK_CALM = 6.0f;
constexpr float BEAM_KEEP = 4.0f;
constexpr float BEAM_AHEAD = 1.0f;
constexpr float CARRIER_APART = 13.0f;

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

float FacingAhead(HalionState const& state, Player* bot, uint32 now)
{
    HalionClump const& clump = state.clump;
    Player* tank = PlayerOf(bot, state.twilight.victim);
    if (!tank || !IsTankPlayer(tank) || Distance(At(tank), clump.dragon) < TANK_IN_FRONT)
        return clump.tankBearing;

    return RsHalionPlan::TankBearingAtStart(CutterNow(state, now), VolleyOf(state, now), clump.dragon, At(tank),
                                            TANK_EARLY);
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

    if (!clump.known || Distance(state.twilight.at, clump.dragon) > DRAGON_PLAY)
        clump.dragon = state.twilight.at;

    clump.facing = FacingAhead(state, bot, now);
    clump.hazards = ClumpHazards(state, bot, now);

    ClumpRules rules;
    rules.flank = RsHalionPlan::ClumpFlank(clump.dragon, clump.facing, rules, clump.hazards);
    state.clumpFlank = static_cast<uint32>(std::lround(rules.flank / DEG));
    clump.bearing = clump.known ? RsHalionPlan::ClumpBearing(CutterNow(state, now), VolleyOf(state, now), clump.dragon,
                                                             clump.facing, clump.bearing, rules)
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
    Point const spot = RsHalionPlan::ClumpShift(
        clump.dragon, clump.facing, Polar(clump.dragon, clump.bearing + place.off, place.out), clump.hazards);

    Point const from = At(bot);
    urgent = BeamHoldsOff(state, from, now) < BEAM_AHEAD;
    return RsHalionPlan::ClumpStep(CutterNow(state, now), VolleyOf(state, now), from, spot, RunSpeed(bot));
}

Point TwilightTankPlaceOf(HalionState& state, Player* bot, uint32 now, bool& urgent)
{
    HalionClump& clump = state.clump;
    Cutter const cutter = CutterNow(state, now);
    Volley const volley = VolleyOf(state, now);
    Point const from = At(bot);
    float const out = Distance(from, clump.dragon);
    urgent = volley.startsIn <= TANK_EARLY && volley.endsIn > 0.0f;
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

    bool const strayed = state.twilight.victim == bot->GetGUID() && volley.startsIn > PULL_BACK_CALM &&
                         Distance(clump.dragon, HALION_HOME) > HOME_PLAY;
    if (strayed)
    {
        clump.tankBearing = Bearing(clump.dragon, HALION_HOME);
        return Polar(HALION_HOME, clump.tankBearing, PULL_BACK_OUT);
    }

    return RsHalionPlan::ShiftStand(clump.dragon, Polar(clump.dragon, clump.tankBearing, TANK_OUT), clump.hazards,
                                    nullptr, 0.0f);
}
}
