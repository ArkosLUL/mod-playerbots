/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingStands.h"

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <string>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "LichKingSpirits.h"
#include "LichKingTanks.h"
#include "LichKingTraps.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr uint32 STAND_CAP_MS = 15000;
constexpr uint32 STAND_REST_MS = 3000;

constexpr Polar OPENING_SPOT{180.0f, 30.0f};
constexpr Polar MELEE_OPENING{160.0f, 30.0f};
constexpr char const* MELEE_OPENING_NOTE = "melee opening";
constexpr float DRAG_FROM_PCT = 75.0f;
constexpr float DRAG_TO_PCT = 71.0f;
constexpr uint32 DRAG_STEP_MS = 1900;
constexpr uint8 DRAG_STEP_DEG = 15;
constexpr uint8 DRAG_DEG = 180;
constexpr float DETOUR_STEP = 2.0f;
constexpr float DETOUR_MAX = 20.0f;
constexpr int DETOUR_ANGLES = 16;
constexpr float FACE_GAP = 2.5f;
constexpr float FACE_STAND = 4.0f;
constexpr float FACE_TURN_DEG = 15.0f;
constexpr char const* FACE_NOTE = "addtank face";
constexpr char const* PICKUP_NOTE = "addtank pickup";
constexpr float FETCH_FROM = 8.0f;
constexpr float FETCH_NEAR = 5.0f;
constexpr float FETCH_BY_HIM = 10.0f;
constexpr float TAUNT_REACH = TAUNT_RANGE - 3.0f;
constexpr float REACH_WALK_HELD = 35.0f;
constexpr float REACH_INNER = TAUNT_REACH - 6.0f;
constexpr float REACH_STEP_DEG = 15.0f;
constexpr float REACH_CONE_DEG = 60.0f;
constexpr float REACH_CONE_REACH = 22.0f;
constexpr float REACH_CONE_INSIDE = 3.5f;
constexpr float REACH_CHASE_GAP = 3.0f;
constexpr int REACH_SAMPLES = 4;
struct SquareAt
{
    float south;
    float west;
};

constexpr SquareAt SQUARES[] = {{16.0f, 0.0f}, {26.0f, -10.0f}, {16.0f, -10.0f},
                                {26.0f, 0.0f}, {36.0f, 0.0f},   {26.0f, 10.0f}};
constexpr uint8 SQUARE_COUNT = std::size(SQUARES);
constexpr uint8 BLOCK_SQUARES = HIS_SQUARE;
static_assert(HIS_SQUARE + 2 == SQUARE_COUNT, "his two squares close the list");
static_assert(SQUARE_GROUPS < BLOCK_SQUARES, "a group whose square a trap takes out needs a free one in the block");
constexpr float SQUARE_HALF = 5.0f;
constexpr float SQUARE_FOUL_MARGIN = 1.0f;
constexpr uint8 SEAT_GRID = 4;
constexpr float SEAT_STEP = 2.5f;
constexpr uint8 SEAT_ORDER[] = {0, 15, 3, 12, 5, 10, 6, 9, 1, 14, 4, 11, 2, 13, 7, 8};
static_assert(std::size(SEAT_ORDER) == SEAT_GRID * SEAT_GRID);
constexpr float SEAT_CLEAR = TRAP_CLEAR + PARK;
constexpr float HOLD_GAP = 3.0f;
constexpr float HOLD_TURN_DEG = 20.0f;
constexpr float HOLD_SLACK = 2.0f;
constexpr float HOLD_PULL = 7.0f;
constexpr float SPREAD_RADIUS = 2.5f;
Position const ENGAGE_SPOT(465.073f, -2123.47f, FLOOR_Z);
constexpr float ENGAGE_CLEAR = 12.0f;
constexpr uint32 ENGAGE_HOLD_MS = 10000;

constexpr float COVER_REACH = 30.0f;
constexpr float COVER_MIN = 12.0f;
constexpr float COVER_RANGES[] = {24.0f, 27.0f, 20.0f};
constexpr float COVER_OFFSETS_DEG[] = {0.0f, 15.0f, -15.0f, 30.0f, -30.0f, 45.0f, -45.0f, 60.0f, -60.0f};
constexpr float COVER_PICK_DEG = 60.0f;
constexpr float COVER_KEEP_DEG = 75.0f;
constexpr float COVER_SIDE_MIN = 3.0f;
constexpr float COVER_CONE_REACH = 22.0f;
constexpr float COVER_CONE_DEG = 70.0f;
constexpr float COVER_BOUNDARY = 3.5f;

constexpr float WINTER_INNER = 51.0f;
constexpr float WINTER_OUTER = 57.0f;
constexpr float WINTER_SPACING = 6.0f;
constexpr float RANGED_CLUSTER_10N = 20.5f;
constexpr float RANGED_CLUSTER = 60.0f;
constexpr size_t SPHERE_GUARD_SHARE = 3;
constexpr float SPHERE_NEAR = 10.0f;
constexpr float SPHERE_CLEAR = 11.0f;
constexpr float SPHERE_RING_MIN = 50.0f;
constexpr float SPHERE_RING_MAX = 61.0f;
constexpr float SPHERE_STEP_DEG = 3.0f;
constexpr float SPHERE_SWEEP_DEG = 40.0f;

Position Spread(Position const& centre, size_t index, size_t count)
{
    if (count < 2)
        return centre;

    float const angle = 2.0f * static_cast<float>(M_PI) * index / count;
    return Position(centre.GetPositionX() + SPREAD_RADIUS * std::cos(angle),
                    centre.GetPositionY() + SPREAD_RADIUS * std::sin(angle), FLOOR_Z);
}

Position FramePoint(LkState const& st, float south, float west)
{
    return FrameSpot(st, {std::atan2(west, -south) * 180.0f / static_cast<float>(M_PI), std::hypot(south, west)});
}

void ToFrame(LkState const& st, Position const& pos, float& south, float& west)
{
    float const dx = pos.GetPositionX() - LK_CENTER.GetPositionX();
    float const dy = pos.GetPositionY() - LK_CENTER.GetPositionY();
    float const angle = std::atan2(dy, dx) + static_cast<float>(st.drag.Get()) * static_cast<float>(M_PI) / 180.0f;
    float const r = std::hypot(dx, dy);
    south = -r * std::cos(angle);
    west = r * std::sin(angle);
}

Position SquareCentre(LkState const& st, uint8 square)
{
    return FramePoint(st, SQUARES[square].south, SQUARES[square].west);
}

bool InSquare(LkState const& st, uint8 square, Position const& pos, float slack)
{
    float south = 0.0f;
    float west = 0.0f;
    ToFrame(st, pos, south, west);
    return std::abs(south - SQUARES[square].south) <= SQUARE_HALF + slack &&
           std::abs(west - SQUARES[square].west) <= SQUARE_HALF + slack;
}

bool SquareFouled(LkState const& st, uint8 square)
{
    return std::any_of(st.traps.begin(), st.traps.end(),
                       [&](TrapInfo const& trap) { return InSquare(st, square, trap.pos, SQUARE_FOUL_MARGIN); });
}

bool SquareTaken(LkState const& st, uint8 square)
{
    return st.hisSquare == square ||
           std::any_of(std::begin(st.squareOf), std::end(st.squareOf), [&](uint8 used) { return used == square; });
}

float SquareGap(uint8 a, uint8 b)
{
    return std::hypot(SQUARES[a].south - SQUARES[b].south, SQUARES[a].west - SQUARES[b].west);
}

bool FreeSquareNear(LkState const& st, uint8 from, uint8 first, uint8 last, uint8& out)
{
    bool found = false;
    for (uint8 square = first; square < last; ++square)
        if (!SquareTaken(st, square) && !SquareFouled(st, square) &&
            (!found || SquareGap(from, square) < SquareGap(from, out)))
        {
            found = true;
            out = square;
        }

    return found;
}

Position HolderSpot(LkState const& st, Creature* boss)
{
    Position const at = boss->GetPosition();
    if (!st.hisSettled)
    {
        Position const centre = SquareCentre(st, st.hisSquare);
        Position const pull = Toward(at, centre, at.GetExactDist2d(centre) + HOLD_PULL);
        return Position(pull.GetPositionX(), pull.GetPositionY(), FLOOR_Z);
    }

    float south = 0.0f;
    float west = 0.0f;
    ToFrame(st, at, south, west);
    float const turn = HOLD_TURN_DEG * static_cast<float>(M_PI) / 180.0f;
    return FramePoint(st, south - HOLD_GAP * std::sin(turn), west + HOLD_GAP * std::cos(turn));
}

void SeatGroup(LkState& st, uint8 group, uint8 square, bool engage, std::vector<Player*> const& members)
{
    struct Seat
    {
        Position spot;
        float clear;
        uint8 rank;
    };

    std::vector<Seat> seats;
    float const mid = (SEAT_GRID - 1) / 2.0f;
    for (uint8 const cell : SEAT_ORDER)
    {
        Position const spot = FramePoint(st, SQUARES[square].south + (cell / SEAT_GRID - mid) * SEAT_STEP,
                                         SQUARES[square].west + (cell % SEAT_GRID - mid) * SEAT_STEP);
        float const clear = NearestTrap(st, spot);
        seats.push_back({spot, clear, static_cast<uint8>(clear >= TRAP_THROW ? 0 : clear >= SEAT_CLEAR ? 1 : 2)});
    }

    std::stable_sort(seats.begin(), seats.end(), [](Seat const& a, Seat const& b)
                     { return a.rank != b.rank ? a.rank < b.rank : a.rank == 2 && a.clear > b.clear; });

    for (size_t i = 0; i < members.size(); ++i)
        st.squareSeat[members[i]->GetGUID()] = {group, square, engage, seats[i % seats.size()].spot};
}

bool Engaging(LkState const& st, Creature* boss)
{
    if (!boss->IsInCombat())
        return true;

    if (!st.pullMs || getMSTimeDiff(st.pullMs, getMSTime()) > ENGAGE_HOLD_MS)
        return false;

    Unit* victim = boss->GetVictim();
    return !victim || !IsLkTankPlayer(victim->ToPlayer());
}

bool EngageSquare(LkState const& st, Creature* boss, uint8 group, uint8& square)
{
    if (SquareCentre(st, st.squareOf[group]).GetExactDist2d(ENGAGE_SPOT) >= ENGAGE_CLEAR || !Engaging(st, boss))
        return false;

    for (uint8 spare = 0; spare < BLOCK_SQUARES; ++spare)
    {
        if (!SquareTaken(st, spare) && SquareCentre(st, spare).GetExactDist2d(ENGAGE_SPOT) >= ENGAGE_CLEAR)
        {
            square = spare;
            return true;
        }
    }

    return false;
}

void MoveFouledSquares(LkState& st)
{
    uint8 const his = st.hisSquare;
    uint8 other = 0;
    if (SquareFouled(st, his) && (FreeSquareNear(st, his, BLOCK_SQUARES, SQUARE_COUNT, other) ||
                                  FreeSquareNear(st, his, 0, BLOCK_SQUARES, other)))
    {
        st.hisSquare = other;
        st.hisSettled = false;
    }

    uint8 order[SQUARE_GROUPS];
    for (uint8 group = 0; group < SQUARE_GROUPS; ++group)
        order[group] = group;

    std::stable_sort(std::begin(order), std::end(order), [&](uint8 a, uint8 b)
                     {
                         return NearestTrap(st, SquareCentre(st, st.squareOf[a])) <
                                NearestTrap(st, SquareCentre(st, st.squareOf[b]));
                     });

    for (uint8 const group : order)
    {
        uint8 const from = st.squareOf[group];
        uint8 next = 0;
        if (SquareFouled(st, from) && (FreeSquareNear(st, from, 0, BLOCK_SQUARES, next) ||
                                       FreeSquareNear(st, from, BLOCK_SQUARES, SQUARE_COUNT, next)))
            st.squareOf[group] = next;
    }
}

Position WinterSlotSpot(WinterSlot const& slot, bool tenNormal, bool standable)
{
    uint8 const column = slot.index / 2;
    float const r = slot.index % 2 ? WINTER_OUTER : WINTER_INNER;
    float const step = WINTER_SPACING / r * 180.0f / static_cast<float>(M_PI);
    float const base = slot.ranged ? (tenNormal ? RANGED_CLUSTER_10N : RANGED_CLUSTER) : 0.0f;
    float const deg = slot.ranged ? base + column * step : base - column * step;
    return PolarSpot({deg, standable ? r : SPUR_HOLD});
}

bool AddTankStand(LkState const& st, Player* bot, Position& out)
{
    out = FrameSpot(st, ADD_TANK_SPOT);
    std::vector<Position> held;
    float sumX = 0.0f;
    float sumY = 0.0f;
    for (AddInfo const& add : st.adds)
    {
        if (add.entry != NPC_LK_SHAMBLING_HORROR || !add.held || add.victim != bot->GetGUID() ||
            add.pos.GetExactDist2d(out) > FACE_REACH)
            continue;

        sumX += add.pos.GetPositionX();
        sumY += add.pos.GetPositionY();
        held.push_back(add.pos);
    }

    if (held.empty())
        return false;

    float const count = static_cast<float>(held.size());
    Position const centroid(sumX / count, sumY / count, FLOOR_Z);
    Position const shard = FrameSpot(st, ADD_SHARD);
    float const toShard = centroid.GetExactDist2d(shard);
    if (toShard < FACE_GAP)
        return false;

    float const ux = (shard.GetPositionX() - centroid.GetPositionX()) / toShard;
    float const uy = (shard.GetPositionY() - centroid.GetPositionY()) / toShard;
    float lead = 0.0f;
    for (Position const& pos : held)
        lead = std::max(lead, (pos.GetPositionX() - centroid.GetPositionX()) * ux +
                                  (pos.GetPositionY() - centroid.GetPositionY()) * uy);

    float const reach = std::min(lead + FACE_STAND, toShard - SHARD_CLEAR);
    if (reach <= lead)
        return false;

    Position const facing = Toward(centroid, shard, reach);
    out = Position(facing.GetPositionX(), facing.GetPositionY(), FLOOR_Z);
    return true;
}

AddInfo const* FetchShambling(LkState const& st, LkBotState& bs, Player* bot)
{
    AddInfo const* latched = nullptr;
    AddInfo const* astray = nullptr;
    bool holding = false;
    for (AddInfo const& add : st.adds)
    {
        if (add.entry != NPC_LK_SHAMBLING_HORROR || !add.emerged || add.victim != bot->GetGUID() ||
            add.pos.GetExactDist2d(LK_CENTER) < FACE_GAP)
            continue;

        if (add.guid == bs.fetchAdd)
            latched = &add;

        float const gap = bot->GetExactDist2d(add.pos);
        if (gap > FETCH_FROM && (!astray || gap < bot->GetExactDist2d(astray->pos)))
            astray = &add;
        else if (gap <= FETCH_FROM && add.guid != bs.fetchAdd)
            holding = true;
    }

    if (holding)
    {
        bs.fetchAdd.Clear();
        return nullptr;
    }

    if (latched)
    {
        Creature* unit = CreatureOf(bot, latched->guid);
        bool const pinned = unit && unit->HasUnitState(UNIT_STATE_STUNNED | UNIT_STATE_ROOT);
        if (pinned || bot->GetExactDist2d(latched->pos) > FETCH_NEAR)
            return latched;
    }

    bs.fetchAdd = astray ? astray->guid : ObjectGuid::Empty;
    return astray;
}

AddInfo const* ReachShambling(LkState const& st, Player* bot, Position const& from)
{
    auto const duty = st.taunts.find(bot->GetGUID());
    if (duty != st.taunts.end())
    {
        for (AddInfo const& add : st.adds)
            if (add.guid == duty->second.unit)
                return add.entry == NPC_LK_SHAMBLING_HORROR ? &add : nullptr;

        return nullptr;
    }

    AddInfo const* rising = nullptr;
    for (AddInfo const& add : st.adds)
        if (add.entry == NPC_LK_SHAMBLING_HORROR && !add.emerged &&
            (!rising || from.GetExactDist2d(add.pos) < from.GetExactDist2d(rising->pos)))
            rising = &add;

    return rising;
}

float OffDeg(Position const& at, Position const& a, Position const& b)
{
    float const pi = static_cast<float>(M_PI);
    float const diff = Position::NormalizeOrientation(at.GetAbsoluteAngle(a) - at.GetAbsoluteAngle(b));
    return std::min(diff, 2.0f * pi - diff) * 180.0f / pi;
}

bool InHeldCone(Position const& at, Position const& tank, Position const& member)
{
    float const apart = at.GetExactDist2d(member);
    return apart < REACH_CONE_INSIDE || (apart <= REACH_CONE_REACH && OffDeg(at, member, tank) < REACH_CONE_DEG);
}

uint32 ReachHits(Position const& from, Position const& spot, std::vector<Position> const& held,
                 std::vector<Position> const& members)
{
    uint32 hits = 0;
    for (Position const& member : members)
    {
        bool hit = false;
        for (Position const& at : held)
        {
            float const chase = std::max(0.0f, at.GetExactDist2d(spot) - REACH_CHASE_GAP);
            for (int i = 0; i <= REACH_SAMPLES && !hit; ++i)
            {
                float const t = static_cast<float>(i) / REACH_SAMPLES;
                Position const tank(from.GetPositionX() + (spot.GetPositionX() - from.GetPositionX()) * t,
                                    from.GetPositionY() + (spot.GetPositionY() - from.GetPositionY()) * t, FLOOR_Z);
                hit = InHeldCone(at, tank, member) || (i > 0 && InHeldCone(Toward(at, spot, chase * t), spot, member));
            }

            if (hit)
                break;
        }

        hits += hit ? 1 : 0;
    }

    return hits;
}

Position ReachSpot(LkState const& st, LkBotState& bs, Player* bot, AddInfo const& add, Position const& home)
{
    Position const toward = Toward(add.pos, home, TAUNT_REACH);
    Position const straight(toward.GetPositionX(), toward.GetPositionY(), FLOOR_Z);
    std::vector<Position> held;
    for (AddInfo const& other : st.adds)
        if (other.entry == NPC_LK_SHAMBLING_HORROR && other.emerged && other.victim == bot->GetGUID() &&
            other.guid != add.guid)
            held.push_back(other.pos);

    if (held.empty())
    {
        bs.addReachFor.Clear();
        return straight;
    }

    std::vector<Position> members;
    for (Player* member : LkMembersOnMap(bot))
        if (member != bot && member->IsAlive() && !member->GetVehicle())
            members.push_back(member->GetPosition());

    Position const from = bot->GetPosition();
    if (bs.addReachFor == add.guid && bs.addReachSpot.GetExactDist2d(add.pos) <= TAUNT_REACH + SPOT_MOVED &&
        !ReachHits(from, bs.addReachSpot, held, members))
        return bs.addReachSpot;

    std::vector<Position> candidates{straight};
    for (float const r : {TAUNT_REACH, REACH_INNER})
        for (float deg = 0.0f; deg < 360.0f; deg += REACH_STEP_DEG)
        {
            Position const spot = PointAt(add.pos, deg, r);
            candidates.emplace_back(spot.GetPositionX(), spot.GetPositionY(), FLOOR_Z);
        }

    FloorContext const ctx = FloorContextOf(bot);
    Position const shard = FrameSpot(st, ADD_SHARD);
    bool found = false;
    uint32 bestHits = 0;
    bool bestFaces = false;
    float bestWalk = 0.0f;
    Position best = straight;
    for (Position const& spot : candidates)
    {
        if (!FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx) ||
            NearestTrap(st, spot) < TRAP_CLEAR + PARK)
            continue;

        uint32 const hits = ReachHits(from, spot, held, members);
        bool const faces = std::all_of(held.begin(), held.end(), [&](Position const& at)
                                       { return OnShardLine(shard, at, spot, FACE_PICK_DEG); });
        float const walk = from.GetExactDist2d(spot);
        if (!found || hits < bestHits || (hits == bestHits && faces && !bestFaces) ||
            (hits == bestHits && faces == bestFaces && walk < bestWalk))
        {
            found = true;
            bestHits = hits;
            bestFaces = faces;
            bestWalk = walk;
            best = spot;
        }
    }

    bs.addReachFor = add.guid;
    bs.addReachSpot = best;
    return best;
}

bool AddTankReach(LkState const& st, LkBotState& bs, Player* bot, Position& out, AddInfo const*& kept)
{
    AddInfo const* add = ReachShambling(st, bot, out);
    kept = add;
    float const gap = add ? out.GetExactDist2d(add->pos) : 0.0f;
    if (gap <= TAUNT_REACH)
        return false;

    bool holding = false;
    for (AddInfo const& other : st.adds)
        holding = holding || (other.entry == NPC_LK_SHAMBLING_HORROR && other.victim == bot->GetGUID());

    if (holding && gap - TAUNT_REACH > REACH_WALK_HELD)
    {
        kept = nullptr;
        return false;
    }

    out = ReachSpot(st, bs, bot, *add, out);
    return true;
}

bool MeleeOpening(LkState const& st, Player* bot, Creature* boss, Position& out)
{
    auto const melee = [](Player* member)
    { return IsLkDutyBot(member) && !IsLkTankPlayer(member) && IsRaidDpsBot(member) && PlayerbotAI::IsMelee(member); };
    if (!melee(bot) || !Engaging(st, boss))
        return false;

    std::vector<Player*> seats;
    for (Player* member : LkMembersOnMap(bot))
        if (melee(member))
            seats.push_back(member);

    std::sort(seats.begin(), seats.end(), IccGuidLess());
    auto const seat = std::find(seats.begin(), seats.end(), bot);
    if (seat == seats.end())
        return false;

    out = Spread(PolarSpot(MELEE_OPENING), static_cast<size_t>(seat - seats.begin()), seats.size());
    return true;
}

bool SphereStep(LkState const& st, LkBotState& bs, Player* bot, Position& out)
{
    SphereInfo const* latched = nullptr;
    SphereInfo const* chasing = nullptr;
    for (SphereInfo const& sphere : st.spheres)
    {
        if (sphere.victim != bot->GetGUID())
            continue;

        if (sphere.guid == bs.sphereFor)
            latched = &sphere;
        else if (sphere.toVictim <= SPHERE_NEAR && (!chasing || sphere.toVictim < chasing->toVictim))
            chasing = &sphere;
    }

    if (latched && st.ringStandable)
    {
        out = bs.sphereSpot;
        return true;
    }

    bs.sphereFor.Clear();
    if (!chasing || !st.ringStandable)
        return false;

    std::vector<Player*> const members = LkMembersOnMap(bot);
    FloorContext const ctx = FloorContextOf(bot);
    float const r = std::clamp(bot->GetExactDist2d(LK_CENTER), SPHERE_RING_MIN, SPHERE_RING_MAX);
    float const from = LK_CENTER.GetAbsoluteAngle(bot) * 180.0f / static_cast<float>(M_PI);
    for (float off = SPHERE_STEP_DEG; off <= SPHERE_SWEEP_DEG; off += SPHERE_STEP_DEG)
        for (float const side : {1.0f, -1.0f})
        {
            Position const spot = PolarSpot({from + side * off, r});
            if (!FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx))
                continue;

            bool const crowded = std::any_of(members.begin(), members.end(),
                                             [&](Player* member)
                                             {
                                                 return member != bot && !member->GetVehicle() &&
                                                        member->GetExactDist2d(spot) < SPHERE_CLEAR;
                                             });
            if (crowded)
                continue;

            bs.sphereFor = chasing->guid;
            bs.sphereSpot = spot;
            out = spot;
            return true;
        }

    return false;
}

bool StandsInSquare(Player* member)
{
    return IsLkDutyBot(member) && !IsLkTankPlayer(member) &&
           (IsLkHealer(member) || (IsRaidDpsBot(member) && !PlayerbotAI::IsMelee(member)));
}

void StandFor(LkState const& st, LkBotState& bs, Player* bot, Creature* boss, StandKind& kind, Position& wanted,
              std::string& note, AddInfo const*& reach, float& within, AddInfo const*& faced)
{
    kind = StandKind::None;
    note = "none";
    reach = nullptr;
    within = TAUNT_REACH;
    faced = nullptr;
    bs.standReach = false;
    bool const live = boss->IsInCombat();
    IccLichKingPhaseId const phase = live ? st.phase : IccLichKingPhaseId::One;
    if (phase == IccLichKingPhaseId::One)
    {
        if (bot->GetGUID() == st.holder)
        {
            kind = live ? StandKind::Holder : StandKind::Opening;
            wanted = live ? HolderSpot(st, boss) : PolarSpot(OPENING_SPOT);
            note = "holder " + std::to_string(st.hisSquare + 1);
        }
        else if (bot->GetGUID() == st.freeTank || bot->GetGUID() == st.standIn)
        {
            kind = StandKind::AddTank;
            wanted = FrameSpot(st, ADD_TANK_SPOT);
            note = live && AddTankStand(st, bot, wanted) ? FACE_NOTE : "addtank";
            faced = live ? TankedShambling(st, bot) : nullptr;
            auto const pickup = live ? st.pickups.find(bot->GetGUID()) : st.pickups.end();
            if (pickup != st.pickups.end() && pickup->second.walk)
            {
                wanted = pickup->second.spot;
                note = PICKUP_NOTE;
            }
            else if (live && bot->GetGUID() == st.freeTank)
            {
                AddInfo const* fetched = FetchShambling(st, bs, bot);
                if (AddTankReach(st, bs, bot, wanted, reach))
                {
                    note = "addtank reach";
                    bs.standReach = true;
                }
                else if (fetched)
                {
                    Position const past = fetched->pos.GetExactDist2d(*boss) <= FETCH_BY_HIM
                                              ? Toward(fetched->pos, FrameSpot(st, ADD_TANK_SPOT), FACE_GAP)
                                              : Toward(fetched->pos, LK_CENTER, -FACE_GAP);
                    Position const fetch(past.GetPositionX(), past.GetPositionY(), FLOOR_Z);
                    if (!reach || fetch.GetExactDist2d(reach->pos) <= TAUNT_REACH)
                    {
                        wanted = fetch;
                        note = "addtank fetch";
                        reach = fetched;
                        within = FETCH_NEAR;
                        faced = fetched;
                    }
                }
            }
        }
        else if (StandsInSquare(bot))
        {
            auto const itr = st.squareSeat.find(bot->GetGUID());
            if (itr != st.squareSeat.end())
            {
                kind = StandKind::Ranged;
                wanted = itr->second.spot;
                note = "square " + std::to_string(itr->second.square + 1) + (itr->second.engage ? " engage" : "");
            }
        }
        else if (MeleeOpening(st, bot, boss, wanted))
        {
            kind = StandKind::Opening;
            note = MELEE_OPENING_NOTE;
        }

        if (!live && kind != StandKind::None && note != MELEE_OPENING_NOTE)
            note = "opening";

        return;
    }

    if (!IsWinter(phase) || st.quake)
    {
        bs.sphereFor.Clear();
        return;
    }

    if (SphereStep(st, bs, bot, wanted))
    {
        kind = StandKind::Winter;
        note = "winter sphere";
        return;
    }

    int const index = SpiritTankIndex(st, bot->GetGUID());
    if (index >= 0)
    {
        kind = StandKind::Spirit;
        wanted = SpiritTankStand(st, bot, static_cast<size_t>(index));
        note = "spirit";
        return;
    }

    if (IsRaidDpsBot(bot) && PlayerbotAI::IsMelee(bot) && st.ringStandable && MeleeSpiritStand(st, wanted))
    {
        kind = StandKind::Spirit;
        note = "spirit";
        return;
    }

    auto const itr = st.winterSlots.find(bot->GetGUID());
    if (itr == st.winterSlots.end())
        return;

    kind = StandKind::Winter;
    wanted = WinterSlotSpot(itr->second, st.tenNormal, st.ringStandable);
    char const* cluster = itr->second.ranged ? "ranged " : itr->second.guard ? "guard " : "tank ";
    note = std::string("winter ") + cluster + std::to_string(itr->second.index + 1);
}

bool DetourTo(LkState const& st, Player* bot, Position const& to, Position& out)
{
    FloorContext const ctx = FloorContextOf(bot);
    Position const from = bot->GetPosition();
    bool found = false;
    float best = 0.0f;
    for (float r = DETOUR_STEP; r <= DETOUR_MAX; r += DETOUR_STEP)
        for (int k = 0; k < DETOUR_ANGLES; ++k)
        {
            float const angle = static_cast<float>(k) * 2.0f * static_cast<float>(M_PI) / DETOUR_ANGLES;
            Position const spot(from.GetPositionX() + r * std::cos(angle), from.GetPositionY() + r * std::sin(angle),
                                FLOOR_Z);
            if (NearestTrap(st, spot) < TRAP_CLEAR + PARK ||
                !FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx) ||
                !SegmentClearOfTraps(st, from, spot) || !SegmentClearOfTraps(st, spot, to))
                continue;

            float const cost = r + spot.GetExactDist2d(to);
            if (!found || cost < best)
            {
                found = true;
                best = cost;
                out = spot;
            }
        }

    return found;
}

bool InShamblingCone(Player* bot, AddInfo const& add, Position const& spot)
{
    float const apart = add.pos.GetExactDist2d(spot);
    if (apart < COVER_BOUNDARY)
        return true;

    Unit* victim = add.victim && apart < COVER_CONE_REACH ? ObjectAccessor::GetUnit(*bot, add.victim) : nullptr;
    return victim && OffDeg(add.pos, spot, victim->GetPosition()) < COVER_CONE_DEG;
}

bool CoverHolds(LkState const& st, Player* bot, AddInfo const& add, Position const& spot, float sideDeg)
{
    float const apart = spot.GetExactDist2d(add.pos);
    if (apart > COVER_REACH || apart < COVER_MIN || NearestTrap(st, spot) < TRAP_CLEAR + PARK)
        return false;

    if (add.pos.GetExactDist2d(LK_CENTER) >= COVER_SIDE_MIN && OffDeg(add.pos, spot, LK_CENTER) > sideDeg)
        return false;

    for (AddInfo const& other : st.adds)
        if (other.entry == NPC_LK_SHAMBLING_HORROR && InShamblingCone(bot, other, spot))
            return false;

    return true;
}

bool PickCover(LkState const& st, Player* bot, AddInfo const& add, Position& out)
{
    FloorContext const ctx = FloorContextOf(bot);
    Position const from = bot->GetPosition();
    Position const& at = add.pos;
    float const base =
        at.GetExactDist2d(LK_CENTER) >= COVER_SIDE_MIN ? at.GetAbsoluteAngle(LK_CENTER) : at.GetAbsoluteAngle(from);
    float const pi = static_cast<float>(M_PI);
    for (float const range : COVER_RANGES)
    {
        bool found = false;
        float best = 0.0f;
        for (float const offset : COVER_OFFSETS_DEG)
        {
            float const angle = base + offset * pi / 180.0f;
            Position const spot(at.GetPositionX() + range * std::cos(angle), at.GetPositionY() + range * std::sin(angle),
                                FLOOR_Z);
            if (!FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx) ||
                !CoverHolds(st, bot, add, spot, COVER_PICK_DEG) ||
                (!st.traps.empty() && !SegmentClearOfTraps(st, from, spot)))
                continue;

            float const distance = from.GetExactDist2d(spot);
            if (!found || distance < best)
            {
                found = true;
                best = distance;
                out = spot;
            }
        }

        if (found)
            return true;
    }

    return false;
}

AddInfo const* CoveredAdd(LkState const& st, Player* bot)
{
    auto const itr = st.addHunter.find(bot->GetGUID());
    if (itr == st.addHunter.end())
        return nullptr;

    for (AddInfo const& add : st.adds)
        if (add.guid == itr->second)
            return &add;

    return nullptr;
}

void UpdateCover(LkState const& st, LkBotState& bs, Player* bot, Position& wanted, std::string& note, uint32 now)
{
    AddInfo const* add = CoveredAdd(st, bot);
    if (!add || bs.coverAdd != add->guid)
    {
        bs.coverValid = false;
        bs.coverBlockedMs = 0;
        bs.coverAdd = add ? add->guid : ObjectGuid::Empty;
        if (!add)
            return;
    }

    if (bs.coverValid && !CoverHolds(st, bot, *add, bs.coverSpot, COVER_KEEP_DEG))
        bs.coverValid = false;

    if (!bs.coverValid && (!bs.coverBlockedMs || getMSTimeDiff(bs.coverBlockedMs, now) >= SWEEP_RETRY_MS))
    {
        bs.coverValid = PickCover(st, bot, *add, bs.coverSpot);
        bs.coverBlockedMs = bs.coverValid ? 0 : now;
    }

    if (!bs.coverValid)
        return;

    wanted = bs.coverSpot;
    note = Tag("cover", add->guid);
}
}

void UpdateDrag(LkState& st, Creature* boss, uint32 now)
{
    if (st.phase != IccLichKingPhaseId::One || !boss->IsInCombat())
        return;

    float const health = boss->GetHealthPct();
    if (health > DRAG_FROM_PCT)
    {
        st.dragMs = 0;
        st.drag = 0;
        return;
    }

    float const crossed = std::min(1.0f, (DRAG_FROM_PCT - health) / (DRAG_FROM_PCT - DRAG_TO_PCT));
    float const due = DRAG_STEP_DEG + crossed * (DRAG_DEG - DRAG_STEP_DEG);
    uint8 const next = static_cast<uint8>(st.drag.Get() + DRAG_STEP_DEG);
    if (next > due || (st.dragMs && getMSTimeDiff(st.dragMs, now) < DRAG_STEP_MS))
        return;

    st.drag = next;
    st.dragMs = now;
}

void AssignSquares(LkState& st, Creature* boss, std::vector<Player*> const& members)
{
    std::vector<Player*> groups[SQUARE_GROUPS];
    std::vector<Player*> unplaced;
    for (Player* member : members)
    {
        if (!StandsInSquare(member))
            continue;

        auto const kept = st.squareSeat.find(member->GetGUID());
        if (IsLkHealer(member))
            groups[0].push_back(member);
        else if (kept != st.squareSeat.end() && kept->second.group > 0 && kept->second.group < SQUARE_GROUPS)
            groups[kept->second.group].push_back(member);
        else
            unplaced.push_back(member);
    }

    std::sort(unplaced.begin(), unplaced.end(), IccGuidLess());
    for (Player* member : unplaced)
    {
        uint8 pick = 1;
        for (uint8 group = 2; group < SQUARE_GROUPS; ++group)
            if (groups[group].size() < groups[pick].size())
                pick = group;

        groups[pick].push_back(member);
    }

    if (st.phase == IccLichKingPhaseId::One)
    {
        MoveFouledSquares(st);
        st.hisSettled = InSquare(st, st.hisSquare, boss->GetPosition(), st.hisSettled ? HOLD_SLACK : -HOLD_SLACK);
    }

    st.squareSeat.clear();
    for (uint8 group = 0; group < SQUARE_GROUPS; ++group)
    {
        std::sort(groups[group].begin(), groups[group].end(), IccGuidLess());
        uint8 square = st.squareOf[group];
        bool const engage = EngageSquare(st, boss, group, square);
        SeatGroup(st, group, square, engage, groups[group]);
    }
}

void AssignWinterSlots(LkState& st, std::vector<Player*> const& members)
{
    if (!IsWinter(st.phase))
    {
        st.winterOf = IccLichKingPhaseId::One;
        st.winterSlots.clear();
        return;
    }

    if (st.winterOf != st.phase)
    {
        st.winterOf = st.phase;
        st.winterSlots.clear();
        st.winterNext[0] = 0;
        st.winterNext[1] = 0;
    }

    std::vector<Player*> tanks;
    std::vector<Player*> melee;
    std::vector<Player*> healers;
    std::vector<Player*> ranged;
    for (Player* member : members)
    {
        if (!IsLkDutyBot(member) || SpiritTankIndex(st, member->GetGUID()) >= 0)
            continue;

        if (IsLkTankPlayer(member))
            tanks.push_back(member);
        else if (IsLkHealer(member))
            healers.push_back(member);
        else if (PlayerbotAI::IsMelee(member))
            melee.push_back(member);
        else
            ranged.push_back(member);
    }

    for (auto* list : {&tanks, &melee, &healers, &ranged})
        std::sort(list->begin(), list->end(), IccGuidLess());

    std::vector<Player*> guards;
    if (!st.tenNormal)
    {
        std::stable_sort(ranged.begin(), ranged.end(), [](Player* a, Player* b)
                         { return a->getClass() == CLASS_HUNTER && b->getClass() != CLASS_HUNTER; });
        size_t const count = (ranged.size() + SPHERE_GUARD_SHARE - 1) / SPHERE_GUARD_SHARE;
        guards.assign(ranged.begin(), ranged.begin() + count);
        ranged.erase(ranged.begin(), ranged.begin() + count);
    }

    size_t const tankHealers = st.tenNormal ? healers.size() : (healers.size() + 1) / 2;
    std::vector<Player*> rest(tanks);
    rest.insert(rest.end(), melee.begin(), melee.end());
    size_t const middle = (rest.size() / 2) & ~size_t{1};
    rest.insert(rest.begin() + middle, guards.begin(), guards.end());

    std::vector<Player*> cluster;
    auto filler = rest.begin();
    for (size_t i = 0; i < tankHealers; ++i)
    {
        cluster.push_back(healers[i]);
        if (filler != rest.end())
            cluster.push_back(*filler++);
    }
    cluster.insert(cluster.end(), filler, rest.end());

    auto const place = [&](Player* member, bool rangedCluster, bool guard)
    {
        if (st.winterSlots.count(member->GetGUID()))
            return;

        uint8& next = st.winterNext[rangedCluster ? 1 : 0];
        st.winterSlots[member->GetGUID()] = {rangedCluster, next, guard};
        ++next;
    };

    std::unordered_set<ObjectGuid> guardOf;
    for (Player* member : guards)
        guardOf.insert(member->GetGUID());

    for (Player* member : cluster)
        place(member, false, guardOf.count(member->GetGUID()) != 0);
    for (size_t i = tankHealers; i < healers.size(); ++i)
        place(healers[i], true, false);
    for (Player* member : ranged)
        place(member, true, false);
}

void UpdateStand(LkState const& st, LkBotState& bs, Player* bot, Creature* boss, uint32 now)
{
    StandKind kind = StandKind::None;
    Position wanted;
    std::string note = "none";
    AddInfo const* reach = nullptr;
    float within = TAUNT_REACH;
    AddInfo const* faced = nullptr;
    if (boss->IsInCombat() || IsIntro(boss))
        StandFor(st, bs, bot, boss, kind, wanted, note, reach, within, faced);
    else
    {
        bs.fetchAdd.Clear();
        bs.standReach = false;
    }

    if (kind == StandKind::Ranged && boss->IsInCombat())
        UpdateCover(st, bs, bot, wanted, note, now);
    else
    {
        bs.coverValid = false;
        bs.coverAdd.Clear();
    }

    Position const shard = FrameSpot(st, ADD_SHARD);
    bool const turned = kind == StandKind::AddTank && faced && note == FACE_NOTE &&
                        !OnShardLine(shard, faced->pos, bot->GetPosition(), FACE_TURN_DEG);
    float const relatch = turned ? SPOT_MOVED : RELATCH;
    if (kind != bs.stand || (kind != StandKind::None && bs.standWanted.GetExactDist2d(wanted) > relatch))
    {
        bs.stand = kind;
        bs.standWanted = wanted;
        bs.standSpot = wanted;
        bs.standHeld = false;
        bs.standSinceMs = now;
        bs.standResting = false;
        bs.standBlockedMs = 0;
        bs.standDetour = false;
    }

    bs.standNote = note;
    if (kind == StandKind::None)
        return;

    if (bs.standResting)
    {
        if (getMSTimeDiff(bs.standRestMs, now) < STAND_REST_MS)
            return;

        bs.standResting = false;
        bs.standSinceMs = now;
    }

    bool const parked = bs.walk == WalkKind::Stand && bs.walkParked;
    if (parked || bs.walk != WalkKind::Stand)
        bs.standSinceMs = now;
    else if (!bs.standReach && getMSTimeDiff(bs.standSinceMs, now) > STAND_CAP_MS)
    {
        bs.standResting = true;
        bs.standRestMs = now;
        return;
    }

    Position const from = bot->GetPosition();
    auto const fouled = [&](Position const& spot)
    {
        return NearestTrap(st, spot) < TRAP_CLEAR ||
               (from.GetExactDist2d(spot) > UNPARK && !SegmentClearOfTraps(st, from, spot));
    };

    if (!fouled(bs.standWanted))
    {
        bs.standSpot = bs.standWanted;
        bs.standHeld = false;
        bs.standDetour = false;
        return;
    }

    Position const* anchor = reach ? &reach->pos : nullptr;
    Position const* add = faced ? &faced->pos : nullptr;
    bool const detourDone = bs.standDetour && from.GetExactDist2d(bs.standSpot) <= UNPARK;
    if (!bs.standHeld && !detourDone && bs.standSpot.GetExactDist2d(bs.standWanted) > 0.1f && !fouled(bs.standSpot) &&
        (!anchor || bs.standSpot.GetExactDist2d(*anchor) <= within) &&
        (!add || FacesShard(shard, *add, bs.standSpot, FACE_KEEP_DEG)))
        return;

    if (bs.standBlockedMs && getMSTimeDiff(bs.standBlockedMs, now) < SWEEP_RETRY_MS)
        return;

    Position clear;
    bs.standDetour = kind == StandKind::Ranged && NearestTrap(st, bs.standWanted) >= TRAP_CLEAR &&
                     DetourTo(st, bot, bs.standWanted, clear);
    if (bs.standDetour)
    {
        bs.standSpot = clear;
        bs.standHeld = false;
        return;
    }

    bool const reaches = anchor && SweepAround(st, bot, bs.standWanted, clear, anchor, within, add);
    if (reaches || SweepAround(st, bot, bs.standWanted, clear, nullptr, 0.0f, add))
    {
        bs.standSpot = clear;
        bs.standHeld = false;
        bool const faces = !add || FacesShard(shard, *add, clear, FACE_PICK_DEG);
        bs.standBlockedMs = (anchor && !reaches) || !faces ? now : 0;
        return;
    }

    Position seat;
    bs.standDetour = kind == StandKind::Ranged &&
                     SweepAround(st, bot, bs.standWanted, seat, nullptr, 0.0f, nullptr, false) &&
                     DetourTo(st, bot, seat, clear);
    if (bs.standDetour)
    {
        bs.standSpot = clear;
        bs.standHeld = false;
        return;
    }

    bs.standHeld = true;
    bs.standBlockedMs = now;
}
}
