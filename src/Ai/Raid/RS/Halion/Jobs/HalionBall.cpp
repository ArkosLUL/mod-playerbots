/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionBall.h"

#include <algorithm>
#include <unordered_set>

#include "HalionCarriers.h"
#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
using RsHalionPlan::Arms;
using RsHalionPlan::BallPlace;
using RsHalionPlan::Bearing;
using RsHalionPlan::Clear;
using RsHalionPlan::DEG;
using RsHalionPlan::Distance;
using RsHalionPlan::OffAngle;
using RsHalionPlan::Polar;
using RsHalionPlan::Signed;

constexpr float BALL_OUT = 15.0f;
constexpr float BALL_ANGLE = 112.0f * DEG;
constexpr float BALL_RADIUS = 5.0f;
constexpr float BALL_NEAREST = 9.5f;
constexpr float BALL_FARTHEST = 20.0f;
constexpr float CROSS_WITHIN = 20.0f;
constexpr float ON_TANK_WITHIN = 12.0f;
constexpr float ARM_KEEP = 3.5f;
constexpr float TURN_PLAY = 20.0f * DEG;
constexpr uint32 TURN_AFTER_MS = 5000;
constexpr float DRAGON_PLAY = 2.0f;
constexpr uint32 ARRIVAL_MS = 8000;
constexpr uint32 METEOR_FALLS_MS = 6500;
constexpr uint32 ARMS_SPREAD_MS = 9000;
constexpr float LATE_CARRIER_WITHIN = 18.0f;
constexpr Point HOME{3156.0f, 533.811f};
constexpr Point TANK_PLACE{3141.05f, 532.55f};
constexpr float HOME_PLAY = 3.0f;
constexpr float PULL_BACK_OUT = 20.0f;
constexpr float METEOR_BLAST = 13.5f;
constexpr float FLAME_KEEP = 4.0f;
constexpr float PATCH_RADIUS = 6.0f;
constexpr float PATCH_GROWS = 0.1f;
constexpr float PATCH_KEEP = 1.0f;
constexpr float TANK_FAR_STEP = 14.0f;
constexpr float TANK_NEAR_STEP = 7.0f;
constexpr uint32 PLACES_LEAST = 8;
constexpr uint32 PLACES_STEP = 4;

uint32 PhaseBit(HalionRealm realm) { return realm == HalionRealm::Twilight ? 32 : 1; }

float SideOf(HalionFlank flank) { return flank == HalionFlank::Right ? -1.0f : 1.0f; }

HalionFlank FlankOf(HalionState const& state, Point point)
{
    float const off = Signed(Bearing(state.ballDragon, point) - state.ballFacing);
    return off < 0.0f ? HalionFlank::Right : HalionFlank::Left;
}

Arms const* ArmsAhead(HalionState const& state, uint32 now)
{
    HalionMeteor const& meteor = state.meteor;
    return meteor.guid && getMSTimeDiff(meteor.seenMs, now) < ARMS_SPREAD_MS ? &meteor.arms : nullptr;
}

void DealPlaces(HalionPlaces& places, std::vector<ObjectGuid> const& crew)
{
    std::unordered_set<ObjectGuid> const here(crew.begin(), crew.end());
    std::unordered_set<uint32> taken;
    for (auto itr = places.index.begin(); itr != places.index.end();)
    {
        if (!here.count(itr->first))
        {
            itr = places.index.erase(itr);
            continue;
        }

        taken.insert(itr->second);
        ++itr;
    }

    uint32 last = 0;
    uint32 next = 0;
    for (ObjectGuid const& guid : crew)
    {
        if (!places.index.count(guid))
        {
            while (taken.count(next))
                ++next;

            taken.insert(next);
            places.index[guid] = next;
        }

        last = std::max(last, places.index[guid]);
    }

    places.capacity = std::max(PLACES_LEAST, (last / PLACES_STEP + 1) * PLACES_STEP);
}

void Restamp(HalionState& state) { ++state.ballStamp; }

void FlipFlank(HalionState& state)
{
    state.flank = state.flank == HalionFlank::Right ? HalionFlank::Left : HalionFlank::Right;
    Restamp(state);
}

void FollowDragon(HalionState& state, uint32 now)
{
    HalionDragon const& dragon = state.physical;
    if (state.flank == HalionFlank::None)
    {
        state.ballDragon = dragon.at;
        state.flank = HalionFlank::Left;
        Restamp(state);
    }

    if (!dragon.active)
        return;

    if (Distance(dragon.at, state.ballDragon) > DRAGON_PLAY)
    {
        state.ballDragon = dragon.at;
        Restamp(state);
    }

    bool const steady = !dragon.victim || state.meteor.onTank || OffAngle(dragon.facing, state.ballFacing) <= TURN_PLAY;
    if (steady)
    {
        state.ballOffMs = 0;
        return;
    }

    if (!state.ballOffMs)
        state.ballOffMs = now;

    if (getMSTimeDiff(state.ballOffMs, now) < TURN_AFTER_MS)
        return;

    state.ballFacing = dragon.facing;
    state.ballOffMs = 0;
    Restamp(state);
}

void FollowArrivals(HalionState& state, std::vector<Player*> const& crew, uint32 now)
{
    if (state.stage != HalionStage::Both || getMSTimeDiff(state.stageMs, now) > ARRIVAL_MS || state.meteor.guid)
        return;

    std::size_t const right = static_cast<std::size_t>(std::count_if(
        crew.begin(), crew.end(), [&](Player* member) { return FlankOf(state, At(member)) == HalionFlank::Right; }));
    std::size_t const here = state.flank == HalionFlank::Right ? right : crew.size() - right;
    if (crew.size() >= 2 && here * 2 < crew.size())
        FlipFlank(state);
}

void LeaveLateCarriers(HalionState& state, Player* bot, uint32 now)
{
    for (auto& [guid, carrier] : state.carriers)
    {
        Player* player = PlayerOf(bot, guid);
        if (!player || carrier.avoided || !IsLateCarrier(carrier, now) || carrier.realm != HalionRealm::Physical ||
            Distance(At(player), BallCentre(state)) > LATE_CARRIER_WITHIN)
            continue;

        carrier.avoided = true;
        FlipFlank(state);
        return;
    }
}
}

bool IsShooter(Player* player) { return player->getClass() == CLASS_HUNTER; }

std::vector<Circle> FiresIn(HalionState const& state, HalionRealm realm, uint32 now)
{
    std::vector<Circle> fires;
    for (auto const& [guid, sighting] : state.sightings)
    {
        if (!(sighting.phaseMask & PhaseBit(realm)))
            continue;

        switch (sighting.entry)
        {
            case NPC_LIVING_INFERNO:
            case NPC_LIVING_EMBER:
                break;
            case NPC_METEOR_STRIKE_MARK:
            {
                bool const falling = getMSTimeDiff(sighting.firstMs, now) < METEOR_FALLS_MS;
                fires.push_back({sighting.at, falling ? METEOR_BLAST : FLAME_KEEP});
                break;
            }
            case NPC_COMBUSTION:
            case NPC_CONSUMPTION:
            {
                float const grown = 1.0f + PATCH_GROWS * static_cast<float>(sighting.stacks);
                fires.push_back({sighting.at, PATCH_RADIUS * grown + PATCH_KEEP});
                break;
            }
            default:
                fires.push_back({sighting.at, FLAME_KEEP});
                break;
        }
    }

    return fires;
}

Point BallCentre(HalionState const& state)
{
    return Polar(state.ballDragon, state.ballFacing + SideOf(state.flank) * BALL_ANGLE, BALL_OUT);
}

bool MeteorPending(HalionState const& state, uint32 now)
{
    return state.meteor.guid && getMSTimeDiff(state.meteor.seenMs, now) < METEOR_FALLS_MS;
}

void UpdateMeteor(HalionState& state, Player* bot, uint32 now)
{
    ObjectGuid newest;
    HalionSighting const* mark = nullptr;
    for (auto const& [guid, sighting] : state.sightings)
        if (sighting.entry == NPC_METEOR_STRIKE_MARK &&
            (!mark || getMSTimeDiff(sighting.firstMs, now) < getMSTimeDiff(mark->firstMs, now)))
        {
            newest = guid;
            mark = &sighting;
        }

    if (!mark)
    {
        state.meteor = HalionMeteor{};
        state.meteorOn = HalionMark::None;
        return;
    }

    if (state.meteor.guid == newest)
        return;

    state.meteor = HalionMeteor{};
    state.meteor.guid = newest;
    state.meteor.arms = {mark->at, mark->facing};
    state.meteor.seenMs = mark->firstMs;

    Player* tank = HolderOf(state, bot, Duty::PhysicalTank);
    if (tank && state.physical.active && Distance(mark->at, At(tank)) <= ON_TANK_WITHIN)
    {
        Point const ball = BallCentre(state);
        state.meteor.onTank = true;
        state.meteor.tankFar =
            RsHalionPlan::TankStep(state.meteor.arms, state.physical.at, ball, At(tank), TANK_FAR_STEP);
        state.meteor.tankNear = RsHalionPlan::TankStep(state.meteor.arms, state.physical.at, ball,
                                                       state.meteor.tankFar, TANK_NEAR_STEP);
        state.meteorOn = HalionMark::Tank;
        return;
    }

    if (Distance(mark->at, BallCentre(state)) > CROSS_WITHIN)
    {
        state.meteorOn = HalionMark::Elsewhere;
        return;
    }

    state.meteorOn = HalionMark::Ball;
    FlipFlank(state);
}

void UpdateBall(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    FollowDragon(state, now);
    LeaveLateCarriers(state, bot, now);

    std::vector<Player*> crew;
    std::vector<ObjectGuid> guids;
    for (Player* member : LivingIn(members, HalionRealm::Physical))
        if (DutyOf(state, member) != Duty::PhysicalTank && !IsShooter(member))
        {
            crew.push_back(member);
            guids.push_back(member->GetGUID());
        }

    std::sort(guids.begin(), guids.end());
    DealPlaces(state.ballPlaces, guids);
    FollowArrivals(state, crew, now);
}

Point BallSlotOf(HalionState& state, Player* bot, uint32 now)
{
    HalionMine& mine = state.mine[bot->GetGUID()];
    std::vector<Circle> const fires = FiresIn(state, HalionRealm::Physical, now);
    Arms const* arms = ArmsAhead(state, now);
    auto const place = state.ballPlaces.index.find(bot->GetGUID());
    uint32 const index = place != state.ballPlaces.index.end() ? place->second : 0;
    uint32 const key = state.ballStamp * 4096 + index * 64 + state.ballPlaces.capacity;
    bool const offArms = !arms || RsHalionPlan::ArmOffset(*arms, mine.slot) >= ARM_KEEP;
    if (mine.slotSet && mine.slotKey == key && offArms && Clear(mine.slot, fires))
        return mine.slot;

    if (IsShooter(bot))
    {
        if (mine.shotFlank == HalionFlank::None)
            mine.shotFlank = state.flank;

        mine.slot = RsHalionPlan::ShooterSlot(state.ballDragon, state.ballFacing, SideOf(mine.shotFlank),
                                              mine.slotSet ? mine.slot : At(bot), fires, arms, ARM_KEEP);
        mine.shotFlank = FlankOf(state, mine.slot);
    }
    else
    {
        BallPlace const ball{BallCentre(state), state.ballDragon, BALL_NEAREST, BALL_FARTHEST};
        bool const melee = PlayerbotAI::IsMelee(bot) && !IsHealer(bot);
        mine.slot = RsHalionPlan::BallSlot(ball, index, state.ballPlaces.capacity, melee, BALL_RADIUS, fires, arms,
                                           ARM_KEEP);
    }

    mine.slotKey = key;
    mine.slotSet = true;
    return mine.slot;
}

Point TankStandOf(HalionState const& state, uint32 now)
{
    HalionMeteor const& meteor = state.meteor;
    if (meteor.onTank)
        return MeteorPending(state, now) ? meteor.tankFar : meteor.tankNear;

    bool const strayed = state.physical.active && Distance(state.physical.at, HOME) > HOME_PLAY;
    Point const stand = strayed ? Polar(HOME, Bearing(state.physical.at, HOME), PULL_BACK_OUT) : TANK_PLACE;
    return RsHalionPlan::ShiftStand(HOME, stand, FiresIn(state, HalionRealm::Physical, now), ArmsAhead(state, now),
                                    ARM_KEEP);
}
}
