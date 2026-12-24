/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideRound.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PutricideState.h"
#include "Timer.h"

using EncounterHelpers::HazardCircle;
using EncounterHelpers::SegmentCrossesCircle;

namespace IccPutricide
{
namespace
{
constexpr float ROUND_CLEAR = DODGE_TRIGGER + 0.1f;
constexpr float ROUND_AHEAD = 0.6f;
constexpr float ROUND_INSIDE = 0.05f;
constexpr float ROUND_SPOT_MOVED = 0.5f;
constexpr float ROUND_CORNER = 1.0f;
constexpr uint32 ROUND_REPLAN_MS = 400;
constexpr uint8 ROUND_NODES = 12;

constexpr uint32 WADE_REPLAN_MS = 1000;
constexpr uint32 WADE_MAX_MS = 5000;
constexpr float WADE_YARD_COST = 4.0f;
constexpr float WADE_CROSS_OUT = 0.3f;
constexpr float WADE_WET_YD = 0.1f;
constexpr float WADE_SECOND_PCT = 15.0f;
constexpr float WADE_SPARE_PCT = 35.0f;
constexpr float WADE_HEALTH_CAP_PCT = 85.0f;
constexpr float WADE_MAX_SECS = 4.0f;

constexpr float CELL_YD = 1.5f;
constexpr int32 CELL_COLS = 72;
constexpr int32 CELL_ROWS = 60;
constexpr float CELL_WEST = 44.0f;
constexpr float CELL_SOUTH = 44.5f;
constexpr int32 CELL_NEAR = 3;
constexpr uint32 FLOOR_MS = 500;
constexpr float CLOSING_YD = 1.3f;
constexpr float FLOOR_SHARE = 0.5f;

Position CellAt(int32 cell)
{
    return Position(ICC_PP_CENTER.GetPositionX() - CELL_WEST + (cell % CELL_COLS + 0.5f) * CELL_YD,
                    ICC_PP_CENTER.GetPositionY() - CELL_SOUTH + (cell / CELL_COLS + 0.5f) * CELL_YD,
                    ICC_PP_CENTER.GetPositionZ());
}

int32 CellIndex(int32 col, int32 row)
{
    return col >= 0 && col < CELL_COLS && row >= 0 && row < CELL_ROWS ? row * CELL_COLS + col : -1;
}

int32 ColumnOf(Position const& at)
{
    return static_cast<int32>(
        std::floor((at.GetPositionX() - ICC_PP_CENTER.GetPositionX() + CELL_WEST) / CELL_YD));
}

int32 RowOf(Position const& at)
{
    return static_cast<int32>(
        std::floor((at.GetPositionY() - ICC_PP_CENTER.GetPositionY() + CELL_SOUTH) / CELL_YD));
}

std::vector<bool> LabCells()
{
    std::vector<bool> lab(CELL_COLS * CELL_ROWS, false);
    for (int32 cell = 0; cell < CELL_COLS * CELL_ROWS; ++cell)
        lab[cell] = OnPpFloor(CellAt(cell));

    return lab;
}

template <typename Visit>
void ForCellsNear(Position const& at, Visit visit)
{
    for (int32 dx = -CELL_NEAR; dx <= CELL_NEAR; ++dx)
        for (int32 dy = -CELL_NEAR; dy <= CELL_NEAR; ++dy)
        {
            int32 const cell = CellIndex(ColumnOf(at) + dx, RowOf(at) + dy);
            if (cell >= 0)
                visit(cell, dx * dx + dy * dy);
        }
}

int32 PartNear(std::vector<int32> const& parts, Position const& at)
{
    int32 best = -1;
    int32 bestOff = 0;
    ForCellsNear(at,
                 [&](int32 cell, int32 off)
                 {
                     if (parts[cell] >= 0 && (best < 0 || off < bestOff))
                     {
                         best = parts[cell];
                         bestOff = off;
                     }
                 });
    return best;
}

std::vector<bool> DryCells(PpState const& st, float clear)
{
    static std::vector<bool> const lab = LabCells();
    std::vector<bool> dry = lab;
    for (int32 cell = 0; cell < CELL_COLS * CELL_ROWS; ++cell)
    {
        Position const at = CellAt(cell);
        if (dry[cell])
            dry[cell] = std::none_of(st.puddles.begin(), st.puddles.end(), [&](Puddle const& puddle)
                                     { return puddle.at.GetExactDist2d(at) < puddle.radius + clear; });
    }

    return dry;
}

void SpreadFrom(std::vector<bool> const& dry, std::vector<int32>& parts, std::vector<int32> open, uint32* size)
{
    for (size_t next = 0; next < open.size(); ++next)
    {
        int32 const at = open[next];
        if (size)
            ++*size;

        int32 const col = at % CELL_COLS;
        int32 const row = at / CELL_COLS;
        for (int32 const beside :
             {CellIndex(col - 1, row), CellIndex(col + 1, row), CellIndex(col, row - 1), CellIndex(col, row + 1)})
            if (beside >= 0 && dry[beside] && parts[beside] < 0)
            {
                parts[beside] = parts[at];
                open.push_back(beside);
            }
    }
}

std::vector<int32> PartsOf(std::vector<bool> const& dry, std::vector<uint32>& sizes)
{
    std::vector<int32> parts(dry.size(), -1);
    for (int32 cell = 0; cell < CELL_COLS * CELL_ROWS; ++cell)
        if (dry[cell] && parts[cell] < 0)
        {
            parts[cell] = static_cast<int32>(sizes.size());
            sizes.push_back(0);
            SpreadFrom(dry, parts, {cell}, &sizes.back());
        }

    return parts;
}

void SpreadParts(std::vector<bool> const& dry, std::vector<int32>& parts)
{
    std::vector<int32> open;
    for (int32 cell = 0; cell < CELL_COLS * CELL_ROWS; ++cell)
        if (parts[cell] >= 0)
            open.push_back(cell);

    SpreadFrom(dry, parts, open, nullptr);
}

bool InSlime(PpState const& st, Position const& at)
{
    return std::any_of(st.puddles.begin(), st.puddles.end(), [&at](Puddle const& puddle)
                       { return puddle.at.GetExactDist2d(at) < puddle.radius + PUDDLE_GROWTH; });
}

void AddCircle(std::vector<HazardCircle>& circles, Position const& from, Position const& to, Position const& at,
               float radius)
{
    float const nearest = std::min(at.GetExactDist2d(from), at.GetExactDist2d(to));
    float const kept = std::min(radius + ROUND_CLEAR + ROUND_AHEAD, nearest - ROUND_INSIDE);
    if (kept > 0.0f)
        circles.emplace_back(at, kept);
}

std::vector<HazardCircle> BombCircles(PpState const& st, Position const& from, Position const& to)
{
    std::vector<HazardCircle> circles;
    for (Bomb const& bomb : st.bombs)
        AddCircle(circles, from, to, bomb.at, bomb.ageMs >= BLAST_ARMED_MS ? PP_BLAST_RADIUS : PP_GAS_RADIUS);

    return circles;
}

std::vector<HazardCircle> RoundCircles(PpState const& st, Position const& from, Position const& to)
{
    std::vector<HazardCircle> circles = BombCircles(st, from, to);
    for (Puddle const& puddle : st.puddles)
        AddCircle(circles, from, to, puddle.at, puddle.radius + PUDDLE_GROWTH);

    return circles;
}

bool Blocked(std::vector<HazardCircle> const& circles, Position const& from, Position const& to)
{
    return std::any_of(circles.begin(), circles.end(),
                       [&](HazardCircle const& circle) { return SegmentCrossesCircle(from, to, circle); });
}

float WetYards(std::vector<HazardCircle> const& circles, Position const& from, Position const& to)
{
    float const length = from.GetExactDist2d(to);
    if (length < 0.01f)
        return 0.0f;

    float const dx = (to.GetPositionX() - from.GetPositionX()) / length;
    float const dy = (to.GetPositionY() - from.GetPositionY()) / length;
    float wet = 0.0f;
    for (HazardCircle const& circle : circles)
    {
        float const x = circle.first.GetPositionX() - from.GetPositionX();
        float const y = circle.first.GetPositionY() - from.GetPositionY();
        float const side = x * dy - y * dx;
        float const squared = circle.second * circle.second - side * side;
        if (squared <= 0.0f)
            continue;

        float const half = std::sqrt(squared);
        float const middle = x * dx + y * dy;
        wet += std::clamp(middle + half, 0.0f, length) - std::clamp(middle - half, 0.0f, length);
    }

    return wet;
}

void AddCrossings(std::vector<HazardCircle> const& circles, std::vector<Position>& nodes)
{
    for (size_t one = 0; one < circles.size(); ++one)
        for (size_t two = one + 1; two < circles.size(); ++two)
        {
            HazardCircle const& a = circles[one];
            HazardCircle const& b = circles[two];
            float const apart = a.first.GetExactDist2d(b.first);
            if (apart < 0.1f || apart >= a.second + b.second || apart <= std::fabs(a.second - b.second))
                continue;

            float const along = (a.second * a.second - b.second * b.second + apart * apart) / (2.0f * apart);
            float const out = std::sqrt(std::max(0.0f, a.second * a.second - along * along)) + WADE_CROSS_OUT;
            float const dx = (b.first.GetPositionX() - a.first.GetPositionX()) / apart;
            float const dy = (b.first.GetPositionY() - a.first.GetPositionY()) / apart;
            for (float const sign : {1.0f, -1.0f})
            {
                Position const at(a.first.GetPositionX() + dx * along - dy * out * sign,
                                  a.first.GetPositionY() + dy * along + dx * out * sign, ICC_PP_CENTER.GetPositionZ());
                bool const inside = std::any_of(circles.begin(), circles.end(), [&at](HazardCircle const& other)
                                                { return other.first.GetExactDist2d(at) < other.second; });
                if (!inside && OnPpFloor(at))
                    nodes.push_back(at);
            }
        }
}

bool FirstCorner(std::vector<HazardCircle> const& circles, std::vector<HazardCircle> const* bombs,
                 Position const& from, Position const& to, Position& next)
{
    bool const wade = bombs != nullptr;
    std::vector<Position> nodes{from, to};
    for (HazardCircle const& circle : circles)
    {
        float const radius = circle.second / std::cos(PI_F / ROUND_NODES) + ROUND_INSIDE;
        for (uint8 step = 0; step < ROUND_NODES; ++step)
        {
            float const angle = 2.0f * PI_F * step / ROUND_NODES;
            Position const at(circle.first.GetPositionX() + radius * std::cos(angle),
                              circle.first.GetPositionY() + radius * std::sin(angle), ICC_PP_CENTER.GetPositionZ());
            bool const inside = std::any_of(circles.begin(), circles.end(), [&at](HazardCircle const& other)
                                            { return other.first.GetExactDist2d(at) < other.second; });
            if (!inside && OnPpFloor(at))
                nodes.push_back(at);
        }
    }

    if (wade)
        AddCrossings(circles, nodes);

    constexpr float UNREACHED = std::numeric_limits<float>::max();
    std::vector<float> walk(nodes.size(), UNREACHED);
    std::vector<size_t> before(nodes.size(), 0);
    std::vector<bool> done(nodes.size(), false);
    walk[0] = 0.0f;
    while (true)
    {
        size_t pick = nodes.size();
        for (size_t node = 0; node < nodes.size(); ++node)
            if (!done[node] && walk[node] < UNREACHED && (pick == nodes.size() || walk[node] < walk[pick]))
                pick = node;

        if (pick == nodes.size())
            return false;

        if (pick == 1)
            break;

        done[pick] = true;
        for (size_t node = 1; node < nodes.size(); ++node)
        {
            float total = walk[pick] + nodes[pick].GetExactDist2d(nodes[node]);
            if (done[node] || total >= walk[node] || Blocked(wade ? *bombs : circles, nodes[pick], nodes[node]))
                continue;

            if (wade)
                total += WADE_YARD_COST * WetYards(circles, nodes[pick], nodes[node]);

            if (total >= walk[node])
                continue;

            walk[node] = total;
            before[node] = pick;
        }
    }

    size_t corner = 1;
    while (before[corner])
        corner = before[corner];

    next = nodes[corner];
    return true;
}
}

void UpdatePpFloor(PpState& st, uint32 now)
{
    if (st.floorMs && getMSTimeDiff(st.floorMs, now) < FLOOR_MS)
        return;

    st.floorMs = now;
    st.floor.clear();
    if (st.puddles.empty())
        return;

    float const clear = PUDDLE_GROWTH + ROUND_CLEAR + ROUND_AHEAD;
    std::vector<bool> const dry = DryCells(st, clear);
    std::vector<uint32> joinedSizes;
    std::vector<int32> const joined = PartsOf(dry, joinedSizes);
    std::vector<uint32> sizes;
    std::vector<int32> parts = PartsOf(DryCells(st, clear + CLOSING_YD), sizes);
    if (sizes.empty() || (sizes.size() < 2 && joinedSizes.size() < 2))
        return;

    int32 kept = static_cast<int32>(std::max_element(sizes.begin(), sizes.end()) - sizes.begin());
    int32 const his = PartNear(parts, st.spotPos);
    if (his >= 0 && sizes[his] >= FLOOR_SHARE * sizes[kept])
        kept = his;

    int32 const open = joined[std::find(parts.begin(), parts.end(), kept) - parts.begin()];
    SpreadParts(dry, parts);
    st.floor.resize(parts.size(), PpFloor::Wet);
    for (size_t cell = 0; cell < parts.size(); ++cell)
    {
        if (!dry[cell])
            continue;

        if (joined[cell] != open)
            st.floor[cell] = PpFloor::Shut;
        else if (parts[cell] >= 0 && parts[cell] != kept)
            st.floor[cell] = PpFloor::Closing;
        else
            st.floor[cell] = PpFloor::Open;
    }
}

PpFloor PpFloorAt(PpState const& st, Position const& at)
{
    int32 const cell = st.floor.empty() ? -1 : CellIndex(ColumnOf(at), RowOf(at));
    return cell >= 0 ? st.floor[cell] : PpFloor::Open;
}

bool IsPpShutIn(PpState const& st, Position const& at)
{
    PpFloor nearest = PpFloor::Wet;
    int32 best = 0;
    if (st.floor.empty())
        return false;

    ForCellsNear(at,
                 [&](int32 cell, int32 off)
                 {
                     if (st.floor[cell] != PpFloor::Wet && (nearest == PpFloor::Wet || off < best))
                     {
                         nearest = st.floor[cell];
                         best = off;
                     }
                 });
    return nearest == PpFloor::Shut;
}

bool PpWalkBlocked(PpState const& st, Position const& from, Position const& to)
{
    return Blocked(RoundCircles(st, from, to), from, to);
}

Position PpRoundPoint(PlayerbotAI* botAI, Position const& to, PpRound& round, bool waits)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Position const here = bot->GetPosition();
    uint32 const now = getMSTime();
    uint32 const agedMs = getMSTimeDiff(round.ms, now);
    bool const ahead = here.GetExactDist2d(round.next) > ROUND_CORNER;
    if (st && round.wading && ahead && agedMs < WADE_MAX_MS && InSlime(*st, here))
        return round.next;

    std::vector<HazardCircle> const circles = st ? RoundCircles(*st, here, to) : std::vector<HazardCircle>();
    if (!Blocked(circles, here, to))
    {
        round = {};
        return to;
    }

    bool const same = round.set && round.to.GetExactDist2d(to) <= ROUND_SPOT_MOVED;
    if (same && agedMs < (round.closed ? WADE_REPLAN_MS : ROUND_REPLAN_MS) &&
        (round.waiting || (ahead && (round.wading || !Blocked(circles, here, round.next)))))
        return round.next;

    round = {to, to, now, true};
    if (FirstCorner(circles, nullptr, here, to, round.next) || IsTankHolder(bot, *st))
        return round.next;

    std::vector<HazardCircle> const bombs = BombCircles(*st, here, to);
    round.closed = true;
    bool const crossable = FirstCorner(circles, &bombs, here, to, round.next);
    float const wet = WetYards(circles, here, round.next);
    round.wading = wet > WADE_WET_YD;
    float const secs = wet / std::max(1.0f, bot->GetSpeed(MOVE_RUN));
    float const needed = std::min(WADE_SPARE_PCT + WADE_SECOND_PCT * secs, WADE_HEALTH_CAP_PCT);
    bool const spent = round.wading && !InSlime(*st, here) &&
                       (secs > WADE_MAX_SECS || bot->GetHealthPct() < needed);
    if (waits && (!crossable || spent))
    {
        round.next = here;
        round.wading = false;
        round.waiting = true;
    }

    return round.next;
}
}
