/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingRound.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "Creature.h"
#include "LichKingHealers.h"
#include "LichKingSight.h"
#include "LichKingStands.h"
#include "LichKingTraps.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "RaidCombatHelpers.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr Polar OUTER_STOPS[] = {{139.0f, 33.0f}, {106.0f, 32.0f}, {77.0f, 30.0f},  {47.0f, 31.0f}, {15.0f, 33.0f},
                                 {345.0f, 30.0f}, {313.0f, 32.0f}, {284.0f, 32.0f}, {264.0f, 43.0f}};
constexpr Polar MIDDLE_STOPS[] = {{175.0f, 38.0f}, {150.0f, 27.0f}, {114.0f, 22.0f}, {70.0f, 18.0f}, {22.0f, 20.0f},
                                  {337.0f, 19.0f}, {289.0f, 19.0f}, {250.0f, 24.0f}, {239.0f, 32.0f}};
constexpr Polar INNER_STOPS[] = {{147.0f, 16.0f}, {75.0f, 8.0f},   {26.0f, 14.0f},  {344.0f, 15.0f}, {302.0f, 16.0f},
                                 {272.0f, 19.0f}, {250.0f, 24.0f}, {239.0f, 32.0f}, {234.0f, 42.0f}, {230.0f, 50.0f}};

constexpr uint8 ENGAGE_STOP = 2;
constexpr size_t LINE_STOPS[RING_LINES] = {std::size(OUTER_STOPS), std::size(MIDDLE_STOPS), std::size(INNER_STOPS)};

constexpr float PLACE_FOUL = TRAP_THROW;
constexpr float PLACE_FOUL_TIGHT = TRAP_CLEAR + PARK;
constexpr float PLACE_APART = 10.0f;
constexpr float PLACE_EDGE = 4.0f;
constexpr float PLACE_SHARD = 7.5f;
constexpr float SLIDE_STEP = 2.0f;
constexpr float SLIDE_MAX = 14.0f;
constexpr int SLIDE_BEARINGS = 16;

constexpr float PICK_ROUND = 18.0f;
constexpr uint8 PICK_AHEAD = 2;
constexpr size_t PICK_MOST = 60;
constexpr float PICK_MOVED = 2.0f;
constexpr float PICK_WAY = 5.0f;
constexpr float PICK_LOOSE = 4.0f;
constexpr float PICK_R_MIN[RING_LINES] = {30.0f, 20.0f, 8.0f};
constexpr float PICK_R_MAX = 44.0f;
constexpr float PICK_R_SLACK = 0.1f;
constexpr float WALK_COST = 7.0f;
constexpr float SWEPT_COST = 25.0f;
constexpr float HIM_HEADS = 2.0f;
constexpr float INNER_HEADS = 2.0f;

constexpr float SWEPT_HALF_DEG = 68.0f;
constexpr float SWEPT_REACH = 24.0f;
constexpr int SWEPT_TURNS = 5;

constexpr float PILE_HELD = 6.0f;
constexpr float PILE_FOLLOW = 12.0f;
constexpr float PILE_R_MIN = 6.0f;
constexpr float PILE_KEEP = 1.0f;
constexpr float REFIT_FROM = 2.5f;
constexpr uint32 REFIT_AFTER_MS = 1500;
constexpr int REFIT_IN_FRONT = 2;

struct PlaceLimits
{
    float middleOuter;
    float middleInner;
    float outerInner;
    float middleInnerMin;
    float outerInnerMin;
};

constexpr PlaceLimits STEP_LIMITS{30.0f, 28.0f, 25.0f, 11.0f, 17.0f};
constexpr PlaceLimits REFIT_LIMITS{38.0f, 32.0f, 33.0f, 8.0f, 13.0f};

constexpr float SETTLE_IN = 2.5f;
constexpr float SETTLE_OUT = 4.5f;
constexpr float HOLD_GAP = 3.0f;
constexpr float HOLD_PULL = 7.0f;
constexpr float BACK_FROM_DEG = 120.0f;
constexpr float BACK_KEEP_DEG = 110.0f;

constexpr uint32 HOLDER_WALK_MS = 8000;
constexpr float HEAL_REACH_SLACK = 3.0f;
constexpr float WAIT_STEP = 1.0f;
constexpr float WAIT_ASIDE = 14.0f;
constexpr int WAIT_BEARINGS = 16;

constexpr float PILE_REACH = 8.0f;
constexpr float PILE_PAST = 14.0f;
constexpr float PILE_TANK = 4.0f;

constexpr float SEAT_TURN_DEG = 137.5f;
constexpr float SEAT_SPACING = 1.1f;
Position const ENGAGE_SPOT(465.073f, -2123.47f, FLOOR_Z);
constexpr float ENGAGE_CLEAR = 12.0f;
constexpr uint32 ENGAGE_HOLD_MS = 10000;

struct Places
{
    Position at[RING_LINES];
};

struct PlacePick
{
    float cost = 0.0f;
    uint8 stop = 0;
    Position at;
    bool slid = false;
};

struct HeldPile
{
    std::vector<Position> adds;
    Position at;
    Position tank;
};

Position StopSpot(RingLine line, uint8 stop)
{
    size_t const index = stop - 1;
    switch (line)
    {
        case RingLine::Outer:
            return PolarSpot(OUTER_STOPS[index]);
        case RingLine::Middle:
            return PolarSpot(MIDDLE_STOPS[index]);
        default:
            return PolarSpot(INNER_STOPS[index]);
    }
}

constexpr uint8 OUTER = static_cast<uint8>(RingLine::Outer);
constexpr uint8 MIDDLE = static_cast<uint8>(RingLine::Middle);
constexpr uint8 INNER = static_cast<uint8>(RingLine::Inner);

void StartPlaces(LkState& st)
{
    for (uint8 line = 0; line < RING_LINES; ++line)
        if (!st.ring[line].stop)
        {
            st.ring[line].stop = 1;
            st.ring[line].at = st.ring[line].from = StopSpot(static_cast<RingLine>(line), 1);
        }
}

Places PlacesOf(LkState const& st)
{
    Places places;
    for (uint8 line = 0; line < RING_LINES; ++line)
        places.at[line] = st.ring[line].at;

    return places;
}

float AwayBearing(Places const& places)
{
    float x = 0.0f;
    float y = 0.0f;
    for (uint8 const line : {OUTER, MIDDLE})
    {
        float const angle = places.at[INNER].GetAbsoluteAngle(places.at[line]);
        x -= std::cos(angle);
        y -= std::sin(angle);
    }

    return Position::NormalizeOrientation(std::atan2(y, x));
}

bool Within(Places const& places, PlaceLimits const& limits, float loose = 0.0f)
{
    float const middleOuter = places.at[MIDDLE].GetExactDist2d(places.at[OUTER]);
    float const middleInner = places.at[MIDDLE].GetExactDist2d(places.at[INNER]);
    float const outerInner = places.at[OUTER].GetExactDist2d(places.at[INNER]);
    return middleOuter >= PLACE_APART && middleOuter <= limits.middleOuter + loose &&
           middleInner >= limits.middleInnerMin && middleInner <= limits.middleInner + loose &&
           outerInner >= limits.outerInnerMin && outerInner <= limits.outerInner + loose;
}

bool InSightOfEachOther(Player* bot, Places const& places)
{
    return InSight(bot, places.at[MIDDLE], places.at[OUTER]) && InSight(bot, places.at[MIDDLE], places.at[INNER]) &&
           InSight(bot, places.at[INNER], places.at[OUTER]);
}

HeldPile PileOf(LkState const& st, Player* bot)
{
    HeldPile pile;
    Player* tank = PlayerOf(bot, st.freeTank);
    if (!tank)
        return pile;

    pile.tank = tank->GetPosition();
    float x = 0.0f;
    float y = 0.0f;
    for (AddInfo const& add : st.adds)
        if (add.entry == NPC_LK_SHAMBLING_HORROR && add.emerged && add.victim == st.freeTank &&
            add.pos.GetExactDist2d(tank) < PILE_HELD)
        {
            pile.adds.push_back(add.pos);
            x += add.pos.GetPositionX();
            y += add.pos.GetPositionY();
        }

    float const count = std::max(1.0f, static_cast<float>(pile.adds.size()));
    pile.at = Position(x / count, y / count, FLOOR_Z);
    return pile;
}

float TurnFrom(float from, float to)
{
    float const pi = static_cast<float>(M_PI);
    return Position::NormalizeOrientation(to - from + pi) - pi;
}

float SweptHeads(Places const& now, Places const& next, HeldPile const& pile, float const (&heads)[RING_LINES])
{
    if (pile.adds.empty())
        return 0.0f;

    std::vector<std::pair<Position, float>> fronts;
    auto const turn = [&](Position const& at, float from, float to)
    {
        for (int i = 0; i <= SWEPT_TURNS; ++i)
            fronts.emplace_back(at, from + TurnFrom(from, to) * static_cast<float>(i) / SWEPT_TURNS);
    };
    float const facing = pile.at.GetAbsoluteAngle(pile.tank);
    float const away = AwayBearing(next);
    Position const& to = next.at[INNER];
    if (now.at[INNER].GetExactDist2d(to) <= PILE_KEEP)
        turn(pile.at, facing, away);
    else
    {
        float const run = pile.at.GetAbsoluteAngle(to);
        float const way = pile.at.GetExactDist2d(to);
        fronts.emplace_back(pile.at, facing);
        for (float const share : {0.0f, 1.0f / 3.0f, 2.0f / 3.0f})
            fronts.emplace_back(Toward(pile.at, to, way * share), run);
        turn(to, run, away);
    }

    float swept = 0.0f;
    float const half = SWEPT_HALF_DEG * static_cast<float>(M_PI) / 180.0f;
    for (uint8 const line : {OUTER, MIDDLE})
    {
        Position const& from = now.at[line];
        Position const& goal = next.at[line];
        std::ptrdiff_t most = 0;
        for (Position const& spot : {from, Toward(from, goal, from.GetExactDist2d(goal) / 2.0f), goal})
        {
            auto const caught = [&](std::pair<Position, float> const& front)
            {
                float const off = TurnFrom(front.second, front.first.GetAbsoluteAngle(spot));
                return front.first.GetExactDist2d(spot) <= SWEPT_REACH && std::fabs(off) < half;
            };
            most = std::max(most, std::count_if(fronts.begin(), fronts.end(), caught));
        }

        swept += heads[line] * static_cast<float>(most) / static_cast<float>(fronts.size());
    }

    return swept;
}

bool WayClear(LkState const& st, Position const& from, Position const& to, ObjectGuid const& landed)
{
    return std::none_of(st.traps.begin(), st.traps.end(), [&](TrapInfo const& trap)
                        {
                            return trap.guid != landed && trap.pos.GetExactDist2d(from) >= PICK_WAY &&
                                   SegmentCrossesCircle(from, to, HazardCircle(trap.pos, PICK_WAY));
                        });
}

std::vector<PlacePick> PlacePicks(LkState const& st, Player* bot, uint8 line, bool fouled, ObjectGuid const& landed,
                                  float heads)
{
    RingPlace const& place = st.ring[line];
    std::vector<PlacePick> ranked;
    size_t const last = std::min<size_t>(LINE_STOPS[line], place.stop + PICK_AHEAD);
    for (size_t stop = place.stop; stop <= last; ++stop)
    {
        Position const base = StopSpot(static_cast<RingLine>(line), static_cast<uint8>(stop));
        for (float r = 0.0f; r <= PICK_ROUND; r += SLIDE_STEP)
            for (int i = 0; i < (r > 0.0f ? SLIDE_BEARINGS : 1); ++i)
            {
                Position const spot = PointAt(base, i * 360.0f / SLIDE_BEARINGS, r);
                float const moved = spot.GetExactDist2d(place.at);
                float const out = spot.GetExactDist2d(LK_CENTER);
                if (moved < PICK_MOVED || out < PICK_R_MIN[line] - PICK_R_SLACK || out > PICK_R_MAX ||
                    NearestTrap(st, spot) < PLACE_FOUL || ShardNear(spot, PLACE_SHARD) ||
                    !WayClear(st, place.at, spot, landed))
                    continue;

                ranked.push_back({heads * (WALK_COST + moved), static_cast<uint8>(stop), spot, r > 0.0f});
            }
    }

    std::stable_sort(ranked.begin(), ranked.end(),
                     [](PlacePick const& a, PlacePick const& b) { return a.cost < b.cost; });

    FloorContext const ctx = FloorContextOf(bot);
    std::vector<PlacePick> picks;
    if (!fouled)
        picks.push_back({0.0f, place.stop, place.at, place.slid});

    for (PlacePick const& pick : ranked)
    {
        if (picks.size() >= PICK_MOST)
            break;

        Position const edge = AtRadius(pick.at, pick.at.GetExactDist2d(LK_CENTER) + PLACE_EDGE);
        if (FloorAccepts(bot, pick.at.GetPositionX(), pick.at.GetPositionY(), ctx) &&
            FloorAccepts(bot, edge.GetPositionX(), edge.GetPositionY(), ctx))
            picks.push_back(pick);
    }

    return picks;
}

void TakePlace(LkState& st, uint8 line, PlacePick const& pick, ObjectGuid const& landed, uint32 now)
{
    RingPlace& place = st.ring[line];
    if (place.at.GetExactDist2d(pick.at) < SLIDE_STEP / 2.0f)
        return;

    place.from = place.at;
    place.at = pick.at;
    place.stop = pick.stop;
    place.slid = pick.slid;
    place.stepMs = now;
    place.stepFor = landed;
    st.stepFor = landed;
    st.steps[line] = static_cast<uint8>(st.steps[line].Get() + 1);
    if (line == OUTER)
        st.holderWalks = true;
}

bool SeesPlaces(LkState const& st, Player* bot, uint8 line, Position const& spot)
{
    for (uint8 other = 0; other < RING_LINES; ++other)
        if (other != line && !InSight(bot, spot, st.ring[other].at))
            return false;

    return !ShardNear(spot, PLACE_SHARD);
}

bool SlidePlace(LkState const& st, Player* bot, uint8 line, float clear, PlacePick& pick)
{
    FloorContext const ctx = FloorContextOf(bot);
    Position const base = StopSpot(static_cast<RingLine>(line), st.ring[line].stop);
    Position const now = st.ring[line].at;
    bool found = false;
    float best = 0.0f;
    for (float r = 0.0f; r <= SLIDE_MAX; r += SLIDE_STEP)
        for (int i = 0; i < (r > 0.0f ? SLIDE_BEARINGS : 1); ++i)
        {
            float const angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / SLIDE_BEARINGS;
            Position const spot(base.GetPositionX() + r * std::cos(angle), base.GetPositionY() + r * std::sin(angle),
                                FLOOR_Z);
            float const moved = spot.GetExactDist2d(now);
            if ((found && moved >= best) || NearestTrap(st, spot) < clear)
                continue;

            Position const edge = AtRadius(spot, spot.GetExactDist2d(LK_CENTER) + PLACE_EDGE);
            float apart = 1000.0f;
            for (uint8 other = 0; other < RING_LINES; ++other)
                if (other != line)
                    apart = std::min(apart, spot.GetExactDist2d(st.ring[other].at));

            if (apart < PLACE_APART || !FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx) ||
                !FloorAccepts(bot, edge.GetPositionX(), edge.GetPositionY(), ctx) || !SeesPlaces(st, bot, line, spot))
                continue;

            found = true;
            best = moved;
            pick = {0.0f, st.ring[line].stop, spot, r > 0.0f};
        }

    return found;
}

void SlideOff(LkState& st, Player* bot, uint8 line, ObjectGuid const& landed, uint32 now)
{
    float const clear = NearestTrap(st, st.ring[line].at);
    PlacePick pick;
    if (SlidePlace(st, bot, line, PLACE_FOUL, pick) ||
        (clear < PLACE_FOUL_TIGHT && SlidePlace(st, bot, line, PLACE_FOUL_TIGHT, pick)))
        TakePlace(st, line, pick, landed, now);
}

bool PileStandable(LkState const& st, HeldPile const& pile)
{
    return !pile.adds.empty() && NearestTrap(st, pile.at) >= PLACE_FOUL_TIGHT &&
           pile.at.GetExactDist2d(LK_CENTER) >= PILE_R_MIN;
}

void FollowPile(LkState& st, HeldPile const& pile)
{
    Places places = PlacesOf(st);
    float const off = pile.at.GetExactDist2d(places.at[INNER]);
    if (!PileStandable(st, pile) || off <= PILE_KEEP || off > PILE_FOLLOW)
        return;

    bool const fitted = Within(places, STEP_LIMITS);
    places.at[INNER] = pile.at;
    if (fitted && !Within(places, STEP_LIMITS))
        return;

    st.ring[INNER].at = pile.at;
    st.ring[INNER].slid = true;
}

void StepRound(LkState& st, Player* bot, std::vector<Player*> const& members, bool const (&fouled)[RING_LINES],
               ObjectGuid const& landed, uint32 now)
{
    HeldPile const pile = PileOf(st, bot);
    if (!fouled[INNER])
        FollowPile(st, pile);

    float heads[RING_LINES] = {HIM_HEADS, 0.0f, INNER_HEADS};
    for (Player* member : members)
        if (member->IsAlive() && member->GetGUID() != st.freeTank)
            heads[StandsInCamp(member) ? MIDDLE : OUTER] += 1.0f;

    Places const from = PlacesOf(st);
    PlacePick best[RING_LINES];
    bool found = false;
    float least = 0.0f;
    for (int widened = 0; widened <= 2 && !found; ++widened)
    {
        float const loose = widened == 2 ? PICK_LOOSE : 0.0f;
        std::vector<PlacePick> picks[RING_LINES];
        for (uint8 line = 0; line < RING_LINES; ++line)
            if (fouled[line] || widened)
                picks[line] = PlacePicks(st, bot, line, fouled[line], landed, heads[line]);
            else
                picks[line] = {{0.0f, st.ring[line].stop, st.ring[line].at, st.ring[line].slid}};

        for (PlacePick const& outer : picks[OUTER])
            for (PlacePick const& middle : picks[MIDDLE])
            {
                float const apart = outer.at.GetExactDist2d(middle.at);
                if (apart < PLACE_APART || apart > STEP_LIMITS.middleOuter + loose)
                    continue;

                for (PlacePick const& inner : picks[INNER])
                {
                    float cost = outer.cost + middle.cost + inner.cost;
                    if (found && cost >= least)
                        break;

                    Places const next{{outer.at, middle.at, inner.at}};
                    if (!Within(next, STEP_LIMITS, loose))
                        continue;

                    cost += SWEPT_COST * SweptHeads(from, next, pile, heads);
                    if ((found && cost >= least) || !InSightOfEachOther(bot, next))
                        continue;

                    found = true;
                    least = cost;
                    best[OUTER] = outer;
                    best[MIDDLE] = middle;
                    best[INNER] = inner;
                }
            }
    }

    for (uint8 line = 0; line < RING_LINES; ++line)
        if (found)
            TakePlace(st, line, best[line], landed, now);
        else if (fouled[line])
            SlideOff(st, bot, line, landed, now);
}

void TakeNewTraps(LkState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    ObjectGuid landed;
    bool fouled[RING_LINES] = {};
    for (TrapInfo const& trap : st.traps)
    {
        if (!st.trapSeen.insert(trap.guid).second)
            continue;

        for (uint8 line = 0; line < RING_LINES; ++line)
            if (st.ring[line].at.GetExactDist2d(trap.pos) < PLACE_FOUL)
            {
                fouled[line] = true;
                landed = trap.guid;
            }
    }

    if (landed)
        StepRound(st, bot, members, fouled, landed, now);
}

void RefitPile(LkState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    if (!st.pullMs || getMSTimeDiff(st.pullMs, now) < ENGAGE_HOLD_MS || st.out.tank ||
        std::any_of(std::begin(st.ring), std::end(st.ring), [&](RingPlace const& place)
                    { return place.stepMs && getMSTimeDiff(place.stepMs, now) < REFIT_AFTER_MS; }))
        return;

    HeldPile const pile = PileOf(st, bot);
    Places places = PlacesOf(st);
    if (!PileStandable(st, pile) || pile.at.GetExactDist2d(places.at[INNER]) <= REFIT_FROM)
        return;

    places.at[INNER] = pile.at;
    if (!Within(places, REFIT_LIMITS))
        return;

    auto const inFront = [&](Player* member)
    {
        return member->IsAlive() && member->GetGUID() != st.freeTank && !member->GetVehicle() &&
               std::any_of(pile.adds.begin(), pile.adds.end(), [&](Position const& add)
                           { return InShockwave(add, pile.tank, member->GetPosition()); });
    };
    if (std::count_if(members.begin(), members.end(), inFront) < REFIT_IN_FRONT)
        return;

    st.ring[INNER].at = pile.at;
    st.ring[INNER].slid = true;
}

void UpdatePlaces(LkState& st, Player* bot, uint32 now)
{
    for (uint8 line = 0; line < RING_LINES; ++line)
        if (NearestTrap(st, st.ring[line].at) < PLACE_FOUL_TIGHT)
            SlideOff(st, bot, line, st.ring[line].stepFor, now);

    st.outerAt = st.ring[OUTER].at;
    st.middleAt = st.ring[MIDDLE].at;
    st.innerAt = st.ring[INNER].at;
    st.away = AwayBearing(PlacesOf(st));
}

Position SeatAround(LkState const& st, Player* bot, Position const& centre)
{
    auto const itr = st.campSeat.find(bot->GetGUID());
    return SpiralSpot(centre, itr != st.campSeat.end() ? itr->second : 0, SEAT_SPACING);
}

Position HealAim(LkState const& st, Player* bot)
{
    auto const own = st.tankHealerOf.find(bot->GetGUID());
    if (own != st.tankHealerOf.end() && own->second == st.freeTank)
        return AwayFrom(st, PlaceOf(st, RingLine::Inner).at, PILE_TANK);

    RingPlace const& place = PlaceOf(st, RingLine::Outer);
    return Toward(place.from, place.at, place.from.GetExactDist2d(place.at) + HOLD_PULL);
}

bool HealWaitSpot(LkState const& st, LkBotState& bs, Player* bot, Position const& from, Position const& to,
                  Position& out)
{
    uint32 const stepMs = PlaceOf(st, RingLine::Outer).stepMs;
    Position const aim = HealAim(st, bot);
    float const reach = sPlayerbotAIConfig.HealDistance - HEAL_REACH_SLACK;
    FloorContext const ctx = FloorContextOf(bot);
    auto const holds = [&](Position const& spot)
    {
        return spot.GetExactDist2d(aim) <= reach && NearestTrap(st, spot) >= PLACE_FOUL_TIGHT &&
               FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx) && InSight(bot, spot, aim);
    };
    auto const take = [&](Position const& spot)
    {
        bs.healWaitFor = stepMs;
        bs.healWaitSpot = spot;
        out = spot;
        return true;
    };

    if (bs.healWaitFor == stepMs && holds(bs.healWaitSpot))
        return take(bs.healWaitSpot);

    if (holds(from))
        return take(from);

    bool found = false;
    float best = 0.0f;
    Position pick;
    auto const consider = [&](Position const& spot)
    {
        float const walked = from.GetExactDist2d(spot);
        if ((found && walked >= best) || !holds(spot))
            return;

        found = true;
        best = walked;
        pick = spot;
    };

    float const way = from.GetExactDist2d(to);
    for (float walked = WAIT_STEP; walked < way && !found; walked += WAIT_STEP)
        consider(Toward(from, to, walked));

    for (float r = WAIT_STEP; r <= WAIT_ASIDE && (!found || r < best); r += WAIT_STEP)
        for (int i = 0; i < WAIT_BEARINGS; ++i)
            consider(PointAt(from, i * 360.0f / WAIT_BEARINGS, r));

    return found && take(pick);
}

bool StaysBehind(LkState const& st, LkBotState& bs, Player* bot, Position& seat)
{
    uint32 const stepMs = PlaceOf(st, RingLine::Outer).stepMs;
    RingPlace const& middle = PlaceOf(st, RingLine::Middle);
    if (!IsLkHealer(bot) || bs.waitLeftMs == stepMs)
        return false;

    if (!st.holderWalks)
    {
        bs.waitLeftMs = stepMs;
        return false;
    }

    if (!middle.stepMs || static_cast<int32>(middle.stepMs - stepMs) < 0)
        return false;

    Position spot;
    if (!HealWaitSpot(st, bs, bot, SeatAround(st, bot, middle.from), seat, spot))
    {
        bs.waitLeftMs = stepMs;
        return false;
    }

    seat = spot;
    return true;
}
}

RingPlace const& PlaceOf(LkState const& st, RingLine line) { return st.ring[static_cast<uint8>(line)]; }

Position AwayFrom(LkState const& st, Position const& pos, float distance)
{
    return Position(pos.GetPositionX() + distance * std::cos(st.away), pos.GetPositionY() + distance * std::sin(st.away),
                    FLOOR_Z);
}

bool FacesAway(LkState const& st, Position const& add, Position const& tank, float arcDeg)
{
    return OffDeg(add, tank, AwayFrom(st, add, 1.0f)) <= arcDeg;
}

bool AtPile(LkState const& st, Position const& pos, float slack)
{
    Position const& pile = PlaceOf(st, RingLine::Inner).at;
    float const dx = pos.GetPositionX() - pile.GetPositionX();
    float const dy = pos.GetPositionY() - pile.GetPositionY();
    float const past = dx * std::cos(st.away) + dy * std::sin(st.away);
    if (past <= 0.0f)
        return pile.GetExactDist2d(pos) <= PILE_REACH + slack;

    return past <= PILE_PAST + slack && std::fabs(dy * std::cos(st.away) - dx * std::sin(st.away)) <= PILE_REACH + slack;
}

Position SpiralSpot(Position const& centre, uint8 seat, float spacing)
{
    float const index = static_cast<float>(seat);
    return PointAt(centre, index * SEAT_TURN_DEG, spacing * std::sqrt(index + 0.5f));
}

void UpdateRound(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    if (st.phase != IccLichKingPhaseId::One)
        return;

    StartPlaces(st);
    TakeNewTraps(st, bot, members, now);
    RefitPile(st, bot, members, now);
    UpdatePlaces(st, bot, now);

    float const gap = boss->GetExactDist2d(PlaceOf(st, RingLine::Outer).at);
    st.himSettled = boss->IsInCombat() && gap <= (st.himSettled ? SETTLE_OUT : SETTLE_IN);

    Player* holder = PlayerOf(bot, st.holder);
    st.holderWalks = st.holderWalks && !st.himSettled && holder && holder->IsAlive() && st.freeTank != st.holder &&
                     getMSTimeDiff(PlaceOf(st, RingLine::Outer).stepMs, now) < HOLDER_WALK_MS;

    std::unordered_set<uint8> taken;
    for (auto const& entry : st.campSeat)
        taken.insert(entry.second);

    for (Player* member : members)
    {
        if (!StandsInCamp(member) || st.campSeat.count(member->GetGUID()))
            continue;

        uint8 seat = 0;
        while (taken.count(seat))
            ++seat;

        taken.insert(seat);
        st.campSeat[member->GetGUID()] = seat;
    }
}

bool IsEngaging(LkState const& st, Creature* boss)
{
    if (!boss->IsInCombat())
        return true;

    if (!st.pullMs || getMSTimeDiff(st.pullMs, getMSTime()) > ENGAGE_HOLD_MS)
        return false;

    Unit* victim = boss->GetVictim();
    return !victim || !IsLkTankPlayer(victim->ToPlayer());
}

bool StandsInCamp(Player* member)
{
    return IsLkDutyBot(member) && !IsLkTankPlayer(member) &&
           (IsLkHealer(member) || (IsRaidDpsBot(member) && !PlayerbotAI::IsMelee(member)));
}

bool CampSpot(LkState const& st, LkBotState& bs, Player* bot, Creature* boss, Position& out, std::string& note)
{
    if (!StandsInCamp(bot))
        return false;

    RingPlace const& place = PlaceOf(st, RingLine::Middle);
    note = "middle " + std::to_string(place.stop);
    if (IsEngaging(st, boss) && place.at.GetExactDist2d(ENGAGE_SPOT) < ENGAGE_CLEAR)
    {
        out = SeatAround(st, bot, StopSpot(RingLine::Middle, ENGAGE_STOP));
        note += " engage";
        return true;
    }

    out = SeatAround(st, bot, place.at);
    if (!InSight(bot, out, PlaceOf(st, RingLine::Outer).at) ||
        (IsLkHealer(bot) && !InSight(bot, out, AwayFrom(st, PlaceOf(st, RingLine::Inner).at, PILE_TANK))))
        out = place.at;

    if (StaysBehind(st, bs, bot, out))
        note += " wait";
    else if (place.slid)
        note += " slid";

    return true;
}

Position HolderSpot(LkState const& st, Creature* boss)
{
    Position const at = boss->GetPosition();
    Position const& place = PlaceOf(st, RingLine::Outer).at;
    Position const spot = st.himSettled ? Toward(at, PlaceOf(st, RingLine::Inner).at, HOLD_GAP)
                                        : Toward(at, place, at.GetExactDist2d(place) + HOLD_PULL);
    return Position(spot.GetPositionX(), spot.GetPositionY(), FLOOR_Z);
}

bool IsLkHolderBackward(PlayerbotAI* botAI, Position const& spot, bool backward)
{
    Creature* boss = nullptr;
    LkState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    return st && st->phase == IccLichKingPhaseId::One && st->holder == bot->GetGUID() &&
           st->freeTank != st->holder && boss->GetVictim() == bot &&
           OffDeg(bot->GetPosition(), spot, boss->GetPosition()) > (backward ? BACK_KEEP_DEG : BACK_FROM_DEG);
}
}
