/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakTanks.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "AnubarakBurrowers.h"
#include "AnubarakPhases.h"
#include "AnubarakSideTanks.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Group.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "RaidTankDefensive.h"
#include "Timer.h"

using namespace EncounterHelpers;
using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
namespace
{
constexpr float ANUBARAK_PUSH_DRAG_MARGIN_S = 2.0f;
constexpr uint32 ANUBARAK_PUSH_LIVE_MS = 3000;

constexpr float ANUBARAK_SUBMERGE_SPOT_SEARCH = 40.0f;
constexpr float ANUBARAK_SUBMERGE_SPOT_FLOOR = 40.0f;
constexpr int32 ANUBARAK_SUBMERGE_FAR_SEARCH_LEFT_MS = 40000;
constexpr float ANUBARAK_SUBMERGE_FAR_RINGS[] = {45.0f, 40.0f, 35.0f};
constexpr uint32 ANUBARAK_SUBMERGE_FAR_HEADINGS = 24;
constexpr float ANUBARAK_SUBMERGE_FAR_MIN = 50.0f;
constexpr float ANUBARAK_SUBMERGE_FAR_BAND = 5.0f;
constexpr float ANUBARAK_SUBMERGE_DRAG_SPEED = 3.0f;
constexpr float ANUBARAK_SUBMERGE_DRAG_MARGIN_S = 3.0f;
constexpr float ANUBARAK_SUBMERGE_DRAG_STUN_S = 3.0f;
constexpr float ANUBARAK_SUBMERGE_DRAG_LEAD_S = 18.0f;
constexpr float ANUBARAK_SUBMERGE_DRAG_REACH =
    (ANUBARAK_SUBMERGE_DRAG_LEAD_S - ANUBARAK_SUBMERGE_DRAG_MARGIN_S - ANUBARAK_SUBMERGE_DRAG_STUN_S) *
    ANUBARAK_SUBMERGE_DRAG_SPEED;
constexpr float ANUBARAK_SUBMERGE_CLEARANCES[] = {30.0f, 25.0f, ANUBARAK_SUBMERGE_PATCH_CLEARANCE,
                                                  ANUBARAK_SUBMERGE_PATCH_CLEARANCE_MIN};

constexpr float ANUBARAK_HUMAN_SIDE_REACH = 8.0f;
constexpr float ANUBARAK_HUMAN_SIDE_MARGIN = 4.0f;

constexpr float ANUBARAK_DRAG_STOP_LAG_S = 0.2f;
constexpr float ANUBARAK_DRAG_SPOT_ARRIVE = 1.0f;

constexpr float ANUBARAK_DRAG_DETOUR_TRIGGER = ANUBARAK_TANK_KEEPOUT + 3.0f;
constexpr float ANUBARAK_DRAG_DETOUR_STANDOFF = 12.0f;
constexpr float ANUBARAK_DRAG_STALL_RANGE = 8.0f;
constexpr uint32 ANUBARAK_DRAG_STALL_MS = 5000;

constexpr size_t ANUBARAK_SIDE_TANKS = 2;
constexpr uint8 ANUBARAK_SIDE_TANK_CLASSES[] = {CLASS_PALADIN, CLASS_DEATH_KNIGHT, CLASS_WARRIOR, CLASS_DRUID};

constexpr float ANUBARAK_SUBMERGE_RAID_CLEARANCE = 25.0f;

constexpr float ANUBARAK_DEMORALIZE_RADIUS = 10.0f;

char const* const CLASS_TAUNTS[] = {"taunt", "hand of reckoning", "dark command", "growl"};

bool BossStillFor(AnubarakState const& state, uint32 now, uint32 ms)
{
    return state.bossStillValid && getMSTimeDiff(state.bossStillMs, now) >= ms;
}

ObjectGuid FlaggedMainTank(Group* group)
{
    for (Group::MemberSlot const& slot : group->GetMemberSlots())
        if (slot.flags & MEMBER_FLAG_MAINTANK)
            return slot.guid;

    return ObjectGuid::Empty;
}

ObjectGuid StableMainTankGuid(Group* group)
{
    ObjectGuid const flagged = FlaggedMainTank(group);
    if (!flagged.IsEmpty())
        return flagged;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && IsAnubarakTankPlayer(member))
            return member->GetGUID();
    }

    return ObjectGuid::Empty;
}

uint8 SideTankClassRank(Player* member)
{
    uint8 rank = 0;
    for (uint8 tankClass : ANUBARAK_SIDE_TANK_CLASSES)
    {
        if (member->getClass() == tankClass)
            return rank;

        ++rank;
    }

    return rank;
}

using TankRank = std::pair<std::array<uint8, 4>, ObjectGuid>;

std::vector<ObjectGuid> SortedTanks(std::vector<TankRank>& ranked)
{
    std::stable_sort(ranked.begin(), ranked.end(),
                     [](TankRank const& a, TankRank const& b) { return a.first < b.first; });

    std::vector<ObjectGuid> tanks;
    for (TankRank const& rank : ranked)
        tanks.push_back(rank.second);

    return tanks;
}

bool StandsAtSpot(Player* player, Position const& spot, Position const& otherSpot)
{
    float const dist = Dist2d(player->GetPosition(), spot);
    return dist <= ANUBARAK_HUMAN_SIDE_REACH &&
           dist + ANUBARAK_HUMAN_SIDE_MARGIN <= Dist2d(player->GetPosition(), otherSpot);
}

bool TankWalkClear(Position const& from, Position const& to, std::vector<Position> const& patches)
{
    return !AnyWithin(patches, to, ANUBARAK_TANK_KEEPOUT) &&
           !AnyNearRoute(patches, from, to, ANUBARAK_PERMAFROST_SLOW_REACH);
}

bool AnubarakSideSpots(Player* bot, Position& spot0, Position& spot1)
{
    Creature* side0 = GetAnubarakTankPatch(bot, 0);
    Creature* side1 = GetAnubarakTankPatch(bot, 1);
    if (!side0 && !side1)
        return false;

    spot0 = side0 ? side0->GetPosition() : GetAnubarakTankSpot(bot, 0);
    spot1 = side1 ? side1->GetPosition() : GetAnubarakTankSpot(bot, 1);
    return true;
}

bool SubmergeSearchOpen(Player* bot, AnubarakState const& state, uint32 now)
{
    return state.phaseValue == AnubarakPhase::Surface &&
           SurfacedLeftMs(state, now) <=
               (AnubarakHeroic(bot) ? ANUBARAK_SUBMERGE_FAR_SEARCH_LEFT_MS : ANUBARAK_SUBMERGE_PREP_LEFT_MS);
}

bool FarSubmergeSpot(Player* bot, Creature* boss, AnubarakState const& state, std::vector<Position> const& patches,
                     Position& out, float& clearanceOut)
{
    if (!state.raidPointValid || !boss)
        return false;

    struct Candidate
    {
        Position pos;
        float fromRaid;
        float fromTank;
    };

    Position const& raid = state.raidPoint;
    std::vector<Candidate> ring;
    for (float radius : ANUBARAK_SUBMERGE_FAR_RINGS)
        for (uint32 i = 0; i < ANUBARAK_SUBMERGE_FAR_HEADINGS; ++i)
        {
            Position const pos = Offset(ANUBARAK_ROOM_CENTER,
                                        Heading(2.0f * static_cast<float>(M_PI) * static_cast<float>(i) /
                                                static_cast<float>(ANUBARAK_SUBMERGE_FAR_HEADINGS)),
                                        radius);
            if (Dist2d(pos, boss->GetPosition()) <= ANUBARAK_SUBMERGE_DRAG_REACH)
                ring.push_back({pos, Dist2d(pos, raid), Dist2d(pos, bot->GetPosition())});
        }

    std::sort(ring.begin(), ring.end(),
              [](Candidate const& a, Candidate const& b)
              {
                  int32 const bandA = static_cast<int32>(a.fromRaid / ANUBARAK_SUBMERGE_FAR_BAND);
                  int32 const bandB = static_cast<int32>(b.fromRaid / ANUBARAK_SUBMERGE_FAR_BAND);
                  return bandA != bandB ? bandA > bandB : a.fromTank < b.fromTank;
              });

    for (bool const farFirst : {true, false})
        for (float clearance : ANUBARAK_SUBMERGE_CLEARANCES)
            for (Candidate const& candidate : ring)
            {
                if (farFirst && candidate.fromRaid < ANUBARAK_SUBMERGE_FAR_MIN)
                    break;

                clearanceOut = clearance;
                if (!AnyWithin(patches, candidate.pos, clearance) &&
                    !AnyNearRoute(patches, candidate.pos, raid, ANUBARAK_SPIKE_ROUTE_CLEARANCE) &&
                    OnFloor(bot, candidate.pos, out))
                    return true;
            }

    return false;
}

bool PushHoldsDrag(Player* bot, AnubarakState const& state, Creature* boss, uint32 now)
{
    if (!state.push || !boss)
        return false;

    float const health = boss->GetHealthPct();
    uint32 const since = getMSTimeDiff(state.pushMs, now);
    float const perS =
        since >= ANUBARAK_PUSH_LIVE_MS ? (state.pushHpPct - health) * IN_MILLISECONDS / since : state.pushPerS;
    float const neededS = perS > 0.0f ? (health - ANUBARAK_PUSH_TARGET_PCT) / perS : -1.0f;
    float const leftS = SurfacedLeftS(state, now);
    if (health <= ANUBARAK_PUSH_TARGET_PCT || (neededS >= 0.0f && neededS + ANUBARAK_PUSH_DRAG_MARGIN_S <= leftS))
        return true;

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "anub.push",
                             "drag:" + (neededS >= 0.0f ? std::to_string(std::lround(neededS)) : std::string("-")) +
                                 ":" + std::to_string(std::lround(leftS)));
    return false;
}

constexpr float ANUBARAK_DRAG_PRESTEP_INSIDE[] = {3.0f, 2.0f, 1.0f};

bool DragPreStep(Player* bot, Creature* boss, Position const& spot, std::vector<Position> const& patches,
                 float chaseStart, Position& out)
{
    std::vector<float> radii;
    for (float inside : ANUBARAK_DRAG_PRESTEP_INSIDE)
        radii.push_back(chaseStart - inside);

    for (AnubarakPursuit::Point const& point :
         AnubarakPursuit::DragPreSteps(ToPoint(*boss), ToPoint(*bot), ToPoint(spot), ToPoints(patches), radii,
                                       ANUBARAK_TANK_KEEPOUT, ANUBARAK_PERMAFROST_SLOW_REACH))
        if (OnFloor(bot, Position(point.x, point.y, bot->GetPositionZ()), out) && Dist2d(out, *boss) < chaseStart &&
            TankWalkClear(*bot, out, patches) && TankWalkClear(out, spot, patches))
            return true;

    return false;
}
}

bool GetAnubarakDragAnchor(Player* bot, Position& out)
{
    Position spot0;
    Position spot1;
    if (!AnubarakSideSpots(bot, spot0, spot1))
        return false;

    out = Midpoint(spot0, spot1);
    return true;
}

ObjectGuid AnubarakMainTank(Player* bot, Group* group, ObjectGuid const& held)
{
    if (!AnubarakHeroic(bot))
        return StableMainTankGuid(group);

    ObjectGuid const flagged = FlaggedMainTank(group);
    Player* holder = ObjectAccessor::GetPlayer(*bot, flagged);
    if (holder && !AiOf(holder) && IsAnubarakTankPlayer(holder))
        return flagged;

    Player* kept = ObjectAccessor::GetPlayer(*bot, held);
    if (kept && AiOf(kept))
        return held;

    std::vector<TankRank> ranked;
    for (Player* member : BotsOf(bot))
        if (PlayerbotAI::IsTank(member))
            ranked.push_back(
                {{SideTankClassRank(member), !group->IsAssistant(member->GetGUID()), 0, 0}, member->GetGUID()});

    if (ranked.empty())
        return StableMainTankGuid(group);

    std::vector<ObjectGuid> const tanks = SortedTanks(ranked);
    return tanks[std::min(ANUBARAK_SIDE_TANKS, tanks.size() - 1)];
}

std::vector<ObjectGuid> RankSideTanks(Player* bot, Group* group, ObjectGuid const& mainTank)
{
    bool const byClass = AnubarakHeroic(bot);
    std::vector<TankRank> ranked;
    for (Player* member : MembersOf(bot))
    {
        if (!member->IsAlive() || member->GetGUID() == mainTank || !IsAnubarakTankPlayer(member))
            continue;

        PlayerbotAI* memberAI = AiOf(member);
        ranked.push_back({{!memberAI, byClass && memberAI && !PlayerbotAI::IsTank(member),
                           byClass ? SideTankClassRank(member) : uint8(0), !group->IsAssistant(member->GetGUID())},
                          member->GetGUID()});
    }

    return SortedTanks(ranked);
}

int8 AnubarakWeakerSide(Player* bot, AnubarakState const& state)
{
    Player* const tanks[2] = {UsableSideTank(bot, state, 0), UsableSideTank(bot, state, 1)};
    if (!tanks[0] || !tanks[1])
        return -1;

    uint8 const ranks[2] = {SideTankClassRank(tanks[0]), SideTankClassRank(tanks[1])};
    return ranks[0] == ranks[1] ? -1 : ranks[0] > ranks[1] ? 0 : 1;
}

static uint8 AnubarakSideHeld(Player* bot, AnubarakState const& state, uint8 side)
{
    Player* tank = UsableSideTank(bot, state, side);
    if (!tank)
        return 0;

    AliveCreatures const burrowers = UpBurrowers(bot, state);
    return static_cast<uint8>(std::count_if(
        burrowers.begin(), burrowers.end(), [tank](Creature* burrower)
        { return burrower->GetVictim() == tank && Dist2d(*tank, *burrower) <= ANUBARAK_SIDE_HELD_REACH; }));
}

AnubarakRangedSide GetAnubarakRangedSide(Player* bot, AnubarakState const& state)
{
    Player* const tanks[2] = {UsableSideTank(bot, state, 0), UsableSideTank(bot, state, 1)};
    uint8 const held[2] = {AnubarakSideHeld(bot, state, 0), AnubarakSideHeld(bot, state, 1)};
    AnubarakRangedSide out;
    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, state);
    for (Creature* burrower : UpBurrowers(bot, state))
        if (int8 const owner = SideIn(owners, burrower); owner >= 0)
            ++out.up[owner];

    for (uint8 side = 0; side < 2; ++side)
        out.last[side] = tanks[side] && held[side] < ANUBARAK_BURROWERS_PER_SIDE &&
                         state.waveCount[side] >= ANUBARAK_BURROWERS_PER_SIDE;

    out.more = held[0] != held[1];
    out.side = out.more ? static_cast<int8>(held[0] > held[1] ? 0 : 1) : AnubarakWeakerSide(bot, state);
    return out;
}

int8 HumanOnOtherSpot(Player* bot, ObjectGuid const sides[2], Position const spots[2])
{
    Player* const tanks[2] = {ObjectAccessor::GetPlayer(*bot, sides[0]), ObjectAccessor::GetPlayer(*bot, sides[1])};
    for (uint8 side = 0; side < 2; ++side)
    {
        Player* other = tanks[1 - side];
        if (tanks[side] && !AiOf(tanks[side]) && (!other || AiOf(other)) &&
            StandsAtSpot(tanks[side], spots[1 - side], spots[side]))
            return static_cast<int8>(side);
    }

    return -1;
}

Creature* GetAnubarakTankPatch(Player* bot, uint8 side)
{
    AnubarakState const* state = side < 2 ? StateOf(bot) : nullptr;
    return state ? LatchedTankPatch(bot, *state, side) : nullptr;
}

Position GetAnubarakTankSpot(Player* bot, uint8 side)
{
    AnubarakState const* state = bot && side < 2 ? LatchesOf(bot) : nullptr;
    if (!state)
        return GetAnubarakTankSidePoint(side > 1 ? 0 : side);

    ObjectGuid const held[2] = {state->patch0.Get(), state->patch1.Get()};
    return SideSpot(*state, ResolveSpheres(bot, *state), held, side);
}

Position GetAnubarakBossAnchor(Player* bot)
{
    Position anchor;
    return GetAnubarakDragAnchor(bot, anchor) ? anchor : ANUBARAK_ROOM_CENTER;
}

Position GetAnubarakPickupStand(Player* bot)
{
    Position anchor;
    if (!GetAnubarakDragAnchor(bot, anchor))
        anchor = Midpoint(GetAnubarakPrepullSideStand(bot, 0), GetAnubarakPrepullSideStand(bot, 1));

    return Offset(anchor, {-1.0f, 0.0f}, ANUBARAK_PICKUP_STAND_OFFSET);
}

Position GetAnubarakPrepullSideStand(Player* bot, uint8 side)
{
    if (!AnubarakHeroic(bot))
        return GetAnubarakTankSidePoint(side > 1 ? 0 : side);

    std::array<AnubarakPursuit::Point, 2> const spots = HeroicPairSpots();
    AnubarakPursuit::Point const& spot = spots[side > 1 ? 0 : side];
    return Position(spot.x, spot.y, ANUBARAK_ROOM_CENTER.GetPositionZ());
}

namespace
{
std::vector<Position> DragPoints(Player* bot, Creature* boss)
{
    Position spot0;
    Position spot1;
    AnubarakState const* state = StateOf(bot);
    AnubarakMine* mine = state ? Mine(bot) : nullptr;
    if (!mine || !AnubarakSideSpots(bot, spot0, spot1))
        return {};

    Position const anchor = Midpoint(spot0, spot1);
    std::vector<Position> points = {anchor};

    uint32 const now = getMSTime();
    if (Dist2d(boss->GetPosition(), anchor) <= ANUBARAK_DRAG_START)
    {
        mine->dragFreeValid = true;
        mine->dragFreeMs = now;
        return points;
    }

    if (Dist2d(spot0, spot1) >= 1.0f)
    {
        Vec2 const along = Toward(spot0, spot1);
        Vec2 normal = {-along.y, along.x};
        Vec2 const toBoss = Delta(anchor, boss->GetPosition());
        if (normal.x * toBoss.x + normal.y * toBoss.y < 0.0f)
            normal = {-normal.x, -normal.y};

        for (float offset : {4.0f, 7.5f})
            points.push_back(Offset(anchor, normal, offset));
    }

    std::vector<AnubarakPursuit::Point> const patches = ToPoints(PatchPositions(bot, *state));
    auto const add = [&](std::vector<AnubarakPursuit::Point> const& extra)
    {
        for (AnubarakPursuit::Point const& point : extra)
        {
            Position const pos(point.x, point.y, anchor.GetPositionZ());
            if (Dist2d(pos, ANUBARAK_ROOM_CENTER) <= ANUBARAK_SUBMERGE_SPOT_FLOOR)
                points.push_back(pos);
        }
    };

    AnubarakPursuit::Point const from = ToPoint(boss->GetPosition());
    add(AnubarakPursuit::DragDetours(from, ToPoint(anchor), patches, ANUBARAK_DRAG_DETOUR_TRIGGER,
                                     ANUBARAK_DRAG_DETOUR_STANDOFF, ANUBARAK_TANK_KEEPOUT));

    if (!mine->dragFreeValid || mine->drag.valid)
    {
        mine->dragFreeValid = true;
        mine->dragFreeMs = now;
    }
    else if (getMSTimeDiff(mine->dragFreeMs, now) >= ANUBARAK_DRAG_STALL_MS)
        add(AnubarakPursuit::RingPoints(ToPoint(anchor), ANUBARAK_DRAG_STALL_RANGE, from, patches,
                                        ANUBARAK_TANK_KEEPOUT));

    return points;
}

std::vector<Position> SubmergeDragPoints(Player* bot, Creature* boss, Position const& spot)
{
    std::vector<Position> points = {spot};
    AnubarakState const* state = StateOf(bot);
    if (!state)
        return points;

    std::vector<AnubarakPursuit::Point> const patches = ToPoints(PatchPositions(bot, *state));
    float const left = Dist2d(boss->GetPosition(), spot);
    for (AnubarakPursuit::Point const& point : AnubarakPursuit::DragDetours(
             ToPoint(boss->GetPosition()), ToPoint(spot), patches, ANUBARAK_DRAG_DETOUR_TRIGGER,
             ANUBARAK_DRAG_DETOUR_STANDOFF, ANUBARAK_TANK_KEEPOUT))
    {
        Position const pos(point.x, point.y, spot.GetPositionZ());
        if (Dist2d(pos, ANUBARAK_ROOM_CENTER) <= ANUBARAK_SUBMERGE_SPOT_FLOOR && Dist2d(pos, spot) < left)
            points.push_back(pos);
    }

    return points;
}

bool GetAnubarakSubmergeSpot(Player* bot, Position& out)
{
    AnubarakState const* state = StateOf(bot);
    if (!state || !SubmergeSearchOpen(bot, *state, getMSTime()) || PatchPositions(bot, *state).empty() ||
        !state->submergeSpotValid || (AnubarakHeroic(bot) && !state->submergeDragStarted))
        return false;

    out = state->submergeSpot;
    return true;
}
}

void RefreshSubmergeSpot(Player* bot, AnubarakState* state)
{
    bool const heroic = AnubarakHeroic(bot);
    uint32 const now = getMSTime();
    if (!SubmergeSearchOpen(bot, *state, now))
        return;

    std::vector<Position> const patches = PatchPositions(bot, *state);
    if (patches.empty())
        return;

    if (!state->submergeSpotValid || AnyWithin(patches, state->submergeSpot, state->submergeSpotClearance))
    {
        Position const raid = state->raidPoint;
        Position prefer = ANUBARAK_ROOM_CENTER;
        std::vector<Position> const tankPatches = LatchedTankSpots(bot, *state);
        if (!tankPatches.empty())
        {
            Position centroid(0.0f, 0.0f, 0.0f);
            for (Position const& patch : tankPatches)
                centroid.Relocate(centroid.GetPositionX() + patch.GetPositionX() / tankPatches.size(),
                                  centroid.GetPositionY() + patch.GetPositionY() / tankPatches.size());

            if (Dist2d(centroid, *bot) > 1.0f)
                prefer = Offset(*bot, Toward(centroid, *bot), ANUBARAK_SUBMERGE_SPOT_SEARCH);
        }

        state->submergeSpotValid = false;
        Position farSpot;
        float farClearance = 0.0f;
        if (heroic && FarSubmergeSpot(bot, GetAnubarak(bot), *state, patches, farSpot, farClearance))
        {
            state->submergeSpotValid = true;
            state->submergeSpot = farSpot;
            state->submergeSpotClearance = farClearance;
        }

        HazardSweepCache cache;
        for (bool const awayFromRaid : {true, false})
        {
            if (state->submergeSpotValid || (awayFromRaid && !state->raidPointValid))
                continue;

            auto const accept = [&patches, &raid, awayFromRaid](float x, float y)
            {
                Position const spot(x, y, raid.GetPositionZ());
                return Dist2d(ANUBARAK_ROOM_CENTER, spot) <= ANUBARAK_SUBMERGE_SPOT_FLOOR &&
                       (!awayFromRaid || (Dist2d(spot, raid) >= ANUBARAK_SUBMERGE_RAID_CLEARANCE &&
                                          !AnyNearRoute(patches, spot, raid, ANUBARAK_SPIKE_ROUTE_CLEARANCE)));
            };
            for (float clearance : ANUBARAK_SUBMERGE_CLEARANCES)
            {
                std::vector<HazardCircle> hazards;
                for (Position const& patch : patches)
                    hazards.emplace_back(patch, clearance);

                Position const spot =
                    FindNearestPositionClearOfHazards(bot, hazards, ANUBARAK_SUBMERGE_SPOT_SEARCH, 2.0f,
                                                      static_cast<float>(M_PI) / 8.0f, &prefer, accept, &cache);
                if (spot == Position())
                    continue;

                state->submergeSpotValid = true;
                state->submergeSpot = spot;
                state->submergeSpotClearance = clearance;
                break;
            }
        }

        if (RaidObs::Active())
            RaidObs::NoteDerived(bot, "anub.subspot",
                                 state->submergeSpotValid
                                     ? RaidObs::DescribeDerived(state->submergeSpot) + " r" +
                                           std::to_string(static_cast<int32>(std::lround(state->submergeSpotClearance)))
                                     : "none");
    }

    if (!state->submergeSpotValid)
        return;

    if (heroic && !state->submergeDragStarted)
    {
        Creature* boss = GetAnubarak(bot);
        float const walkS = boss ? Dist2d(boss->GetPosition(), state->submergeSpot) / ANUBARAK_SUBMERGE_DRAG_SPEED +
                                       ANUBARAK_SUBMERGE_DRAG_MARGIN_S + ANUBARAK_SUBMERGE_DRAG_STUN_S
                                 : 0.0f;
        if (SurfacedLeftS(*state, now) >= std::min(ANUBARAK_SUBMERGE_DRAG_LEAD_S, walkS) ||
            PushHoldsDrag(bot, *state, boss, now))
            return;

        state->submergeDragStarted = true;
    }
}

namespace
{
enum class DragStep : uint8
{
    None,
    Walk,
    Settle
};

struct DragLeg
{
    DragStep step = DragStep::None;
    Position tankSpot;
    bool preStep = false;
};

DragLeg NextDragLeg(Player* bot, Creature* boss, Position const& point, bool submerge)
{
    AnubarakState const* state = StateOf(bot);
    AnubarakMine* mine = state ? Mine(bot) : nullptr;
    if (!mine)
        return {};

    DragLegLatch& latch = mine->drag;
    if (latch.valid && latch.tank != bot->GetGUID())
        latch = DragLegLatch();

    if (boss->GetVictim() != bot || (latch.valid && Dist2d(*boss, latch.point) <= ANUBARAK_DRAG_DONE))
    {
        latch = DragLegLatch();
        return {};
    }

    uint32 const now = getMSTime();
    auto const toTankSpot = [&]
    {
        bool const onSpot = Dist2d(*bot, latch.tankSpot) <= ANUBARAK_DRAG_SPOT_ARRIVE;
        if (onSpot && !latch.arrived)
        {
            latch.arrived = true;
            latch.arrivedMs = now;
        }

        return DragLeg{onSpot ? DragStep::Settle : DragStep::Walk, latch.tankSpot};
    };

    if (latch.valid && latch.preStep)
    {
        if (latch.bossMoved || getMSTimeDiff(latch.plannedMs, now) >= ANUBARAK_DRAG_LEG_MS)
            latch = DragLegLatch();
        else if (Dist2d(*bot, latch.preStepSpot) > ANUBARAK_DRAG_SPOT_ARRIVE)
            return {DragStep::Walk, latch.preStepSpot, true};
        else
        {
            latch.preStep = false;
            latch.plannedMs = now;
        }
    }

    if (latch.valid)
    {
        DragLeg const leg = toTankSpot();
        bool const followed =
            latch.bossMoved || (latch.arrived && getMSTimeDiff(latch.arrivedMs, now) >= ANUBARAK_DRAG_SETTLE_MS);
        bool const settled = followed && BossStillFor(*state, now, ANUBARAK_DRAG_SETTLE_MS);
        if (!settled && getMSTimeDiff(latch.plannedMs, now) < ANUBARAK_DRAG_LEG_MS)
            return leg;

        latch = DragLegLatch();
    }

    float const start = submerge ? ANUBARAK_DRAG_DONE : ANUBARAK_DRAG_START;
    float const toPoint = Dist2d(boss->GetPosition(), point);
    if (toPoint <= start || !BossStillFor(*state, now, ANUBARAK_DRAG_SETTLE_MS))
        return {};

    float const bossSpeed = boss->GetSpeed(MOVE_RUN);
    float const botSpeed = bot->GetSpeed(MOVE_RUN_BACK);
    if (bossSpeed <= 0.0f || botSpeed <= 0.0f)
        return {};

    float const chaseStart = boss->GetCombatReach() + bot->GetCombatReach() + CONTACT_DISTANCE;
    float const speedRatio = bossSpeed / botSpeed;
    float const stopLag = bossSpeed * ANUBARAK_DRAG_STOP_LAG_S;
    float const lead = chaseStart + std::max(toPoint - stopLag, 0.0f) / speedRatio;

    Position const spot = ValidateFloorPoint(bot, StepToward(*boss, point, lead));
    if (Dist2d(spot, *boss) <= chaseStart)
        return {};

    std::vector<Position> const patches = PatchPositions(bot, *state);
    Position preStep;
    bool const cutOff = !TankWalkClear(*bot, spot, patches);
    if (AnyWithin(patches, spot, ANUBARAK_TANK_KEEPOUT) ||
        (cutOff && !DragPreStep(bot, boss, spot, patches, chaseStart, preStep)))
        return {};

    latch = DragLegLatch();
    latch.valid = true;
    latch.tank = bot->GetGUID();
    latch.point = point;
    latch.tankSpot = spot;
    latch.preStep = cutOff;
    latch.preStepSpot = preStep;
    latch.plannedMs = now;
    return cutOff ? DragLeg{DragStep::Walk, preStep, true} : toTankSpot();
}
}

bool IsAnubarakDragInFlight(Player* bot)
{
    AnubarakMine const* mine = MineOf(bot);
    if (!mine || !mine->drag.valid || mine->drag.tank != bot->GetGUID() ||
        getMSTimeDiff(mine->drag.plannedMs, getMSTime()) >= ANUBARAK_DRAG_LEG_MS)
        return false;

    Creature* boss = GetAnubarak(bot);
    return boss && boss->GetVictim() == bot && Dist2d(boss->GetPosition(), mine->drag.point) > ANUBARAK_DRAG_DONE;
}

namespace
{
bool TankStepOut(Player* bot, Creature* boss, Position& out)
{
    AnubarakState const* state = StateOf(bot);
    if (!state)
        return false;

    std::vector<Position> const patches = PatchPositions(bot, *state);
    if (!UnitOnPermafrost(bot) && !AnyWithin(patches, *bot, ANUBARAK_PERMAFROST_SLOW_REACH))
        return false;

    std::vector<HazardCircle> hazards;
    for (Position const& patch : patches)
        hazards.emplace_back(patch, ANUBARAK_TANK_KEEPOUT);

    Position const bossPos = boss->GetPosition();
    float const reach = boss->GetCombatReach() + bot->GetCombatReach();
    auto const nearHim = [&bossPos, reach](float x, float y) { return bossPos.GetExactDist2d(x, y) <= reach; };

    HazardSweepCache cache;
    out = FindNearestPositionClearOfHazards(bot, hazards, ANUBARAK_TANK_STEP_SEARCH, 1.5f,
                                            static_cast<float>(M_PI) / 8.0f, &bossPos, nearHim, &cache);
    if (out == Position())
        out = FindNearestPositionClearOfHazards(bot, hazards, ANUBARAK_TANK_STEP_SEARCH, 1.5f,
                                                static_cast<float>(M_PI) / 8.0f, &bossPos, {}, &cache);

    return !(out == Position());
}
}

bool AnubarakTauntWouldSteal(Player* bot)
{
    Creature* boss = AnubarakEngaged(bot) ? GetAnubarak(bot) : nullptr;
    Unit* victim = boss && CurrentTargetOf(bot) == boss ? boss->GetVictim() : nullptr;
    return victim && victim != bot && IsAnubarakTankPlayer(victim->ToPlayer());
}

AnubarakPrepullTanks GetAnubarakPrepullTanks(Player* bot)
{
    AnubarakPrepullTanks tanks;
    Group* group = bot ? bot->GetGroup() : nullptr;
    if (!group)
        return tanks;

    ObjectGuid const mainTank = AnubarakMainTank(bot, group, ObjectGuid::Empty);
    std::vector<ObjectGuid> const sides = RankSideTanks(bot, group, mainTank);
    for (size_t side = 0; side < 2 && side < sides.size(); ++side)
        tanks.side[side] = sides[side];

    Position const points[2] = {GetAnubarakTankSidePoint(0), GetAnubarakTankSidePoint(1)};
    if (HumanOnOtherSpot(bot, tanks.side, points) >= 0)
        std::swap(tanks.side[0], tanks.side[1]);

    tanks.pickup = LivingPlayer(bot, mainTank) ? mainTank : FirstBotSideTank(bot, tanks.side);
    return tanks;
}

bool AnubarakSwarmTankDefensiveDue(Player* bot)
{
    Creature* boss = AnubarakLeechingSwarmActive(bot) ? GetAnubarak(bot) : nullptr;
    return boss && boss->GetVictim() == bot && NextTankDefensive(AiOf(bot), bot, nullptr);
}

bool AnubarakSwarmTankDefensiveRunning(Player* bot)
{
    return AnubarakLeechingSwarmActive(bot) && IsAnubarakPickupTank(bot) &&
           bot->GetHealthPct() >= ANUBARAK_SIDE_DEFENSIVE_PCT && RunningTankDefensive(bot, false, 0);
}

bool AnubarakMainTankHoldsBoss(Player* bot) { return IsAnubarakSurfaced(PhaseOf(bot)) && IsAnubarakPickupTank(bot); }

bool AnubarakPickupTankStands(Player* bot)
{
    return AnubarakMainTankHoldsBoss(bot) && (GetAnubarakTankPatch(bot, 0) || GetAnubarakTankPatch(bot, 1));
}

bool AnubarakMainTankLeavesScarabs(Player* bot)
{
    return PhaseOf(bot) == AnubarakPhase::Submerged && AnubarakHeroic(bot) && IsAnubarakPickupTank(bot);
}

bool AnubarakMainTankEngaged(Player* bot)
{
    return AnubarakEngaged(bot) && IsAnubarakTankPlayer(bot) && GetAnubarakBurrowerTankSide(bot) < 0;
}

bool AnubarakMainTankKeepsLongDefensives(Player* bot)
{
    AnubarakPhase const phase = PhaseOf(bot);
    return (phase == AnubarakPhase::Surface || phase == AnubarakPhase::Submerged) && AnubarakHeroic(bot) &&
           IsAnubarakPickupTank(bot) && bot->GetHealthPct() >= ANUBARAK_SIDE_DEFENSIVE_PCT;
}

bool AnubarakTankHasJob(Player* bot)
{
    return AnubarakEngaged(bot) && (GetAnubarakBurrowerTankSide(bot) >= 0 || IsAnubarakPickupTank(bot));
}

bool CastAnubarakTankDefensive(Player* bot, bool physical)
{
    uint32 const defensive = NextTankDefensive(AiOf(bot), bot, "anub.defensive", physical);
    return defensive && AiOf(bot)->CastSpell(defensive, bot);
}

bool HoldAnubarak(AnubarakHoldAction& act, Player* bot)
{
    Creature* boss = GetAnubarak(bot);
    if (!boss || !Selectable(boss))
        return false;

    Unit* victim = boss->GetVictim();
    Player* victimPlayer = victim ? victim->ToPlayer() : nullptr;
    bool const onNonTank = victim && victim != bot && !IsAnubarakTankPlayer(victimPlayer);
    bool const onBotSideTank =
        victimPlayer && victimPlayer != bot && AiOf(victimPlayer) && GetAnubarakBurrowerTankSide(victimPlayer) >= 0;
    if ((onNonTank || onBotSideTank) && TryAnubarakTaunt(bot, boss))
    {
        RaidObs::NoteDerived(bot, "anub.pickup", "taunt");
        return true;
    }

    if (act.Attack(boss))
    {
        RaidObs::NoteDerived(bot, "anub.pickup", "attack");
        return true;
    }

    Position spot;
    if (TankStepOut(bot, boss, spot))
    {
        ClearAnubarakDrag(bot);
        RaidObs::NoteDerived(bot, "anub.pickup", "stepout");
        if (WalkInFlight(bot, spot))
            return false;

        DropForeignBooking(bot, spot);
        return Go(act, bot, spot);
    }

    bool const submerge = GetAnubarakSubmergeSpot(bot, spot);
    std::vector<Position> const points = submerge ? SubmergeDragPoints(bot, boss, spot) : DragPoints(bot, boss);
    if (points.empty())
        ClearAnubarakDrag(bot);

    DragLeg leg;
    for (Position const& point : points)
        if (leg.step == DragStep::None)
            leg = NextDragLeg(bot, boss, point, submerge);

    if (leg.step == DragStep::None)
    {
        RaidObs::NoteDerived(bot, "anub.pickup", submerge ? "subhold" : "hold");
        return false;
    }

    RaidObs::NoteDerived(bot, "anub.pickup", leg.preStep ? "prestep" : submerge ? "submerge" : "drag");
    if (leg.step != DragStep::Walk)
        return false;

    ReleaseStalledWalk(bot);
    if (BookedOn(BookedWalk(bot), leg.tankSpot))
        return false;

    DropForeignBooking(bot, leg.tankSpot);
    return Go(act, bot, leg.tankSpot, MovementPriority::MOVEMENT_COMBAT, true);
}

bool ReadyAnubarakTaunt(Player* bot, Unit* target)
{
    return std::any_of(std::begin(CLASS_TAUNTS), std::end(CLASS_TAUNTS),
                       [&](char const* taunt) { return AiOf(bot)->CanCastSpell(taunt, target); });
}

bool TryAnubarakTaunt(Player* bot, Unit* target)
{
    float stop = 0.0f;
    return std::any_of(
               std::begin(CLASS_TAUNTS), std::end(CLASS_TAUNTS), [&](char const* taunt)
               { return AiOf(bot)->CanCastSpell(taunt, target) && AnubarakSpellInReach(bot, target, taunt, stop); }) &&
           CastClassTaunt(AiOf(bot), target);
}

Unit* GetAnubarakDemoralizeTarget(Player* bot)
{
    if (bot->getClass() != CLASS_WARRIOR || !bot->IsAlive() || !IsAnubarakTankPlayer(bot) || bot->HasAura(SPELL_MARK))
        return nullptr;

    AnubarakState const* state = StateOf(bot);
    if (!state || !ReadyInstant(bot, SpellIdOf(bot, "demoralizing shout")))
        return nullptr;

    auto const due = [bot](Creature* creature)
    {
        return creature && creature->GetVictim() == bot && Selectable(creature) && bot->IsWithinMeleeRange(creature) &&
               creature->GetMaxNegativeAuraModifier(SPELL_AURA_MOD_ATTACK_POWER) >= 0;
    };
    AliveCreatures const burrowers = ResolveAlive(bot, state->burrowers);
    Creature* target = GetAnubarak(bot);
    auto const pick = std::find_if(burrowers.begin(), burrowers.end(), due);
    if (pick != burrowers.end())
        target = *pick;
    else if (!due(target))
        return nullptr;

    int8 const side = GetAnubarakBurrowerTankSide(bot);
    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, *state);
    auto const pulls = [&](Creature* burrower)
    {
        if (!Selectable(burrower) || Dist2d(bot->GetPosition(), burrower->GetPosition()) >
                                         ANUBARAK_DEMORALIZE_RADIUS + burrower->GetCombatReach())
            return false;

        if (side >= 0 && SideIn(owners, burrower) == side)
            return false;

        Unit* victim = burrower->GetVictim();
        Player* holder = victim ? victim->ToPlayer() : nullptr;
        return !IsAnubarakTankPlayer(holder) || !burrower->IsWithinMeleeRange(holder);
    };
    return std::any_of(burrowers.begin(), burrowers.end(), pulls) ? nullptr : target;
}
}
