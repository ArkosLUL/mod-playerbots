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

std::vector<HazardCircle> RoundCircles(PpState const& st, Position const& from, Position const& to)
{
    std::vector<HazardCircle> circles;
    auto const add = [&](Position const& at, float radius)
    {
        float const nearest = std::min(at.GetExactDist2d(from), at.GetExactDist2d(to));
        float const kept = std::min(radius + ROUND_CLEAR + ROUND_AHEAD, nearest - ROUND_INSIDE);
        if (kept > 0.0f)
            circles.emplace_back(at, kept);
    };

    for (Puddle const& puddle : st.puddles)
        add(puddle.at, puddle.radius + PUDDLE_GROWTH);
    for (Bomb const& bomb : st.bombs)
        add(bomb.at, bomb.ageMs >= BLAST_ARMED_MS ? PP_BLAST_RADIUS : PP_GAS_RADIUS);

    return circles;
}

bool Blocked(std::vector<HazardCircle> const& circles, Position const& from, Position const& to)
{
    return std::any_of(circles.begin(), circles.end(),
                       [&](HazardCircle const& circle) { return SegmentCrossesCircle(from, to, circle); });
}

Position FirstCorner(std::vector<HazardCircle> const& circles, Position const& from, Position const& to)
{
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
            return to;

        if (pick == 1)
            break;

        done[pick] = true;
        for (size_t node = 1; node < nodes.size(); ++node)
        {
            float const total = walk[pick] + nodes[pick].GetExactDist2d(nodes[node]);
            if (done[node] || total >= walk[node] || Blocked(circles, nodes[pick], nodes[node]))
                continue;

            walk[node] = total;
            before[node] = pick;
        }
    }

    size_t corner = 1;
    while (before[corner])
        corner = before[corner];

    return nodes[corner];
}
}

bool PpWalkBlocked(PpState const& st, Position const& from, Position const& to)
{
    return Blocked(RoundCircles(st, from, to), from, to);
}

Position PpRoundPoint(PlayerbotAI* botAI, Position const& to, PpRound& round)
{
    PpState const* st = LiveState(botAI);
    Position const here = botAI->GetBot()->GetPosition();
    std::vector<HazardCircle> const circles = st ? RoundCircles(*st, here, to) : std::vector<HazardCircle>();
    if (!Blocked(circles, here, to))
    {
        round.set = false;
        return to;
    }

    uint32 const now = getMSTime();
    bool const kept = round.set && round.to.GetExactDist2d(to) <= ROUND_SPOT_MOVED &&
                      getMSTimeDiff(round.ms, now) < ROUND_REPLAN_MS &&
                      here.GetExactDist2d(round.next) > ROUND_CORNER && !Blocked(circles, here, round.next);
    if (!kept)
        round = {to, FirstCorner(circles, here, to), now, true};

    return round.next;
}
}
