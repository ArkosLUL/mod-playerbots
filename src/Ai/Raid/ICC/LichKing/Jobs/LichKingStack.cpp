/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingStack.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <utility>
#include <vector>

#include "ICCSharedHelpers.h"
#include "LichKingDefile.h"
#include "Player.h"
#include "PlayerbotAI.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
struct FrameOffset
{
    float deg;
    float r;
};

constexpr FrameOffset HOLDER_OFFSET{0.0f, 3.0f};
constexpr FrameOffset FREE_OFFSET{20.0f, 4.0f};
constexpr FrameOffset STACK_OFFSET{180.0f, 5.0f};
constexpr float LATTICE_STEP = 2.0f;
constexpr float LATTICE_RADIUS = 4.0f;
constexpr float ANCHOR_SLIDE_MAX = 20.0f;
constexpr float ANCHOR_SLIDE_STEP = 1.0f;
constexpr float LEFTOVER_NORTH = 16.0f;
constexpr float LEFTOVER_MIN = 12.0f;
constexpr float LEFTOVER_SLIDE_MAX = 8.0f;

bool PointFouled(LateState const& st, Player* bot, Position const& p)
{
    return !PlatformAccepts(bot, p) || PuddleFouls(st, p);
}

bool SpiritAlive(Player* bot)
{
    LkState const* lk = LkStateOf(bot);
    return lk && std::any_of(lk->spirits.begin(), lk->spirits.end(),
                             [](SpiritInfo const& spirit) { return spirit.inCombat; });
}

bool LeftoverSpot(LateState const& st, Player* bot, float frame, Position& out)
{
    Position const preferred = PointAt(st.freeSpot, frame, LEFTOVER_NORTH);
    if (!PointFouled(st, bot, preferred))
    {
        out = preferred;
        return true;
    }

    Accept const accept = [&](Position const& p)
    { return p.GetExactDist2d(st.freeSpot) >= LEFTOVER_MIN && !PointFouled(st, bot, p); };
    return Sweep(preferred, std::vector<HazardCircle>(), LEFTOVER_SLIDE_MAX, ANCHOR_SLIDE_STEP, accept, &preferred,
                 FloorZ(), out);
}

bool SetFouled(LateState const& st, Player* bot, Position const& anchor, float frame)
{
    return PointFouled(st, bot, anchor) ||
           PointFouled(st, bot, PointAt(anchor, frame + HOLDER_OFFSET.deg, HOLDER_OFFSET.r)) ||
           PointFouled(st, bot, PointAt(anchor, frame + STACK_OFFSET.deg, STACK_OFFSET.r));
}

Position SlideAnchor(LateState const& st, Player* bot, float frame, Position const& preferred)
{
    Accept const accept = [&](Position const& p)
    { return p.GetExactDist2d(LK_CENTER) <= ANCHOR_MAX_R && !SetFouled(st, bot, p, frame); };

    Position out;
    if (Sweep(st.anchor, std::vector<HazardCircle>(), ANCHOR_SLIDE_MAX, ANCHOR_SLIDE_STEP, accept, &preferred,
              FloorZ(), out))
        return out;

    return st.anchor;
}
}

void UpdateStack(LateState& st, Player* bot, std::vector<Player*> const& members, IccLichKingPhaseId phase)
{
    if (phase != IccLichKingPhaseId::Two && phase != IccLichKingPhaseId::Three)
    {
        st.stackValid = false;
        st.leftover = false;
        st.frameFor = 0;
        st.nodes.clear();
        st.node.clear();
        return;
    }

    bool const two = phase == IccLichKingPhaseId::Two;
    uint8 const frameFor = two ? 1 : (st.side.Get() == SIDE_WEST ? 3 : 2);
    float const frame = two ? 0.0f : SideDeg(st.side.Get());
    Position const centre(LK_CENTER.GetPositionX(), LK_CENTER.GetPositionY(), FloorZ());
    Position const preferred = two ? centre : PointAt(centre, frame, SIDE_R);
    if (frameFor != st.frameFor)
    {
        st.frameFor = frameFor;
        st.anchor = preferred;
    }

    if (!SetFouled(st, bot, preferred, frame))
        st.anchor = preferred;
    else if (SetFouled(st, bot, st.anchor, frame))
        st.anchor = SlideAnchor(st, bot, frame, preferred);

    st.frame = frame;
    st.holderSpot = PointAt(st.anchor, frame + HOLDER_OFFSET.deg, HOLDER_OFFSET.r);
    st.freeSpot = PointAt(st.anchor, frame + FREE_OFFSET.deg, FREE_OFFSET.r);
    st.stackCentre = PointAt(st.anchor, frame + STACK_OFFSET.deg, STACK_OFFSET.r);
    st.leftover = two && SpiritAlive(bot) && LeftoverSpot(st, bot, frame, st.leftoverSpot);
    st.stackValid = true;

    std::vector<std::pair<float, Position>> nodes;
    float const rowHeight = LATTICE_STEP * std::sqrt(3.0f) / 2.0f;
    for (int j = -2; j <= 2; ++j)
        for (int i = -2; i <= 2; ++i)
        {
            float const ox = LATTICE_STEP * (static_cast<float>(i) + 0.5f * static_cast<float>(j));
            float const oy = rowHeight * static_cast<float>(j);
            if (std::sqrt(ox * ox + oy * oy) > LATTICE_RADIUS + 0.01f)
                continue;

            Position const p(st.stackCentre.GetPositionX() + ox, st.stackCentre.GetPositionY() + oy, FloorZ());
            if (!PointFouled(st, bot, p))
                nodes.emplace_back(p.GetExactDist2d(st.anchor), p);
        }

    std::stable_sort(nodes.begin(), nodes.end(), [](auto const& a, auto const& b) { return a.first < b.first; });
    st.nodes.clear();
    for (auto const& entry : nodes)
        st.nodes.push_back(entry.second);

    std::vector<Player*> melee;
    std::vector<Player*> others;
    for (Player* member : members)
    {
        if (!IsLkDutyBot(member) || !member->IsAlive() || member->GetGUID() == st.holder ||
            member->GetGUID() == st.freeTank)
            continue;

        (PlayerbotAI::IsRanged(member) || IsLkHealer(member) ? others : melee).push_back(member);
    }

    std::sort(melee.begin(), melee.end(), IccGuidLess());
    std::sort(others.begin(), others.end(), IccGuidLess());
    st.node.clear();
    if (st.nodes.empty())
        return;

    size_t rank = 0;
    for (Player* member : melee)
        st.node[member->GetGUID()] = rank++ % st.nodes.size();
    for (Player* member : others)
        st.node[member->GetGUID()] = rank++ % st.nodes.size();
}

bool StackSpotOf(LateState const& st, Player* bot, IccLichKingPhaseId phase, Position& want, std::string& note)
{
    if (!st.stackValid || (phase != IccLichKingPhaseId::Two && phase != IccLichKingPhaseId::Three))
        return false;

    std::string tag;
    if (bot->GetGUID() == st.holder)
    {
        want = st.holderSpot;
        tag = "holder";
    }
    else if (bot->GetGUID() == st.freeTank)
    {
        want = st.leftover ? st.leftoverSpot : st.freeSpot;
        tag = st.leftover ? "leftover" : "free";
    }
    else
    {
        auto const itr = st.node.find(bot->GetGUID());
        if (itr == st.node.end() || itr->second >= st.nodes.size())
            return false;

        want = st.nodes[itr->second];
        tag = std::to_string(itr->second + 1);
    }

    note = phase == IccLichKingPhaseId::Two ? "p2 " + tag : std::string("p3 ") + SideName(st.side.Get()) + " " + tag;
    return true;
}
}
