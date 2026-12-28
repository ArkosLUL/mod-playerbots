/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingStack.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "LichKingDefile.h"
#include "LichKingReturns.h"
#include "LichKingValkyrs.h"
#include "LichKingVile.h"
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
constexpr FrameOffset FAR_OFFSET{173.0f, 9.0f};
constexpr float LATTICE_STEP = 2.0f;
constexpr float LOOSE_STEP = 6.0f;
constexpr int LOOSE_RINGS = 3;
constexpr float CAMP_STEP = 1.0f;
constexpr int LATTICE_RINGS = 2;
constexpr int FAR_RINGS = 1;
constexpr Polar CAMPS[] = {{240.0f, 8.0f}, {300.0f, 12.0f}, {150.0f, 12.0f}};
constexpr float ANCHOR_SLIDE_MAX = 20.0f;
constexpr float ANCHOR_SLIDE_STEP = 1.0f;
constexpr float LEFTOVER_BESIDE = 5.0f;
constexpr float LEFTOVER_HELD = 8.0f;
constexpr float LEFTOVER_FACE = 2.5f;
constexpr float LEFTOVER_SLIDE_MAX = 4.0f;
constexpr float LEFTOVER_SIDES[] = {90.0f, -90.0f};
constexpr float LEFTOVER_HEALED = 38.0f;
constexpr size_t LEFTOVER_HEALERS = 2;
constexpr float CROSS_ASIDE[] = {14.0f, 11.0f, 18.0f};
constexpr float CROSS_VIA_NEAR = 3.0f;
constexpr uint32 CROSS_VIA_MS = 8000;
constexpr float MIDDLE_WAIT = 5.0f;
constexpr float MIDDLE_PAST = 16.0f;
constexpr float MIDDLE_ASIDE = 8.0f;
constexpr float MIDDLE_OUT = 32.0f;
constexpr float MIDDLE_SWEEP = 12.0f;
constexpr float DRAG_MIN = 0.5f;
constexpr float DRAG_MAX_R = 32.0f;
constexpr float DRAG_FROM_CAMP = 34.0f;
constexpr float EDGE_DEG = 345.0f;
constexpr float EDGE_R = 34.0f;
constexpr int32 EDGE_FROM_PCT = 43;
constexpr int32 EDGE_TO_PCT = 40;
constexpr uint8 FRAME_DRAG = 4;
constexpr uint8 FRAME_EDGE = 5;

struct Leftover
{
    Position pos;
    ObjectGuid victim;
};

ValkyrInfo const* DragValkyr(LateState const& st)
{
    for (ValkyrInfo const& info : st.valkyrs)
        if (info.guid == st.focus.Get() && info.carrier)
            return &info;

    return nullptr;
}

bool EdgeDue(LateState const& st, Creature* boss)
{
    if (boss->HealthAbovePct(EDGE_FROM_PCT) || !boss->HealthAbovePct(EDGE_TO_PCT))
        return false;

    return st.homeFor == FRAME_EDGE || st.valkyrs.empty();
}

bool PointFouled(LateState const& st, Player* bot, Position const& p)
{
    return !PlatformAccepts(bot, p) || PuddleFouls(st, p);
}

std::vector<Leftover> LeftoversOf(Player* bot)
{
    std::vector<Leftover> list;
    LkState const* lk = LkStateOf(bot);
    if (!lk)
        return list;

    for (SpiritInfo const& spirit : lk->spirits)
        if (spirit.inCombat)
            list.push_back({spirit.pos, spirit.victim});

    for (AddInfo const& add : lk->adds)
        if (add.entry == NPC_LK_SHAMBLING_HORROR && add.emerged && add.inCombat)
            list.push_back({add.pos, add.victim});

    return list;
}

bool LeftoverOn(Player* bot, ObjectGuid const& tank)
{
    std::vector<Leftover> const list = LeftoversOf(bot);
    return std::any_of(list.begin(), list.end(),
                       [&tank](Leftover const& leftover) { return leftover.victim == tank; });
}

bool SpareTankAble(LateState const& st, Player* bot)
{
    std::vector<Player*> const members = LkMembersOnMap(bot);
    return std::any_of(members.begin(), members.end(), [&st](Player* member)
                       { return member->GetGUID() != st.holder && IsLkTankPlayer(member) && !UnableToAct(member); });
}

Position LeftoverFace(Player* bot, Position const& beside, Position const& stack)
{
    float const side = std::max(beside.GetExactDist2d(stack), 0.001f);
    float const sx = (beside.GetPositionX() - stack.GetPositionX()) / side;
    float const sy = (beside.GetPositionY() - stack.GetPositionY()) / side;
    auto const ahead = [&](Position const& pos)
    { return (pos.GetPositionX() - beside.GetPositionX()) * sx + (pos.GetPositionY() - beside.GetPositionY()) * sy; };

    std::vector<Position> held;
    float sumX = 0.0f;
    float sumY = 0.0f;
    for (Leftover const& leftover : LeftoversOf(bot))
        if (leftover.pos.GetExactDist2d(beside) <= LEFTOVER_HELD && ahead(leftover.pos) >= 0.0f)
        {
            held.push_back(leftover.pos);
            sumX += leftover.pos.GetPositionX();
            sumY += leftover.pos.GetPositionY();
        }

    Position centroid = beside;
    if (!held.empty())
    {
        float const count = static_cast<float>(held.size());
        centroid = Position(sumX / count, sumY / count, FloorZ());
    }

    float const away = std::max(centroid.GetExactDist2d(stack), 0.001f);
    float const ux = (centroid.GetPositionX() - stack.GetPositionX()) / away;
    float const uy = (centroid.GetPositionY() - stack.GetPositionY()) / away;
    float lead = 0.0f;
    for (Position const& pos : held)
        lead = std::max(lead, (pos.GetPositionX() - centroid.GetPositionX()) * ux +
                                  (pos.GetPositionY() - centroid.GetPositionY()) * uy);

    float const reach = lead + LEFTOVER_FACE;
    return Position(centroid.GetPositionX() + ux * reach, centroid.GetPositionY() + uy * reach, FloorZ());
}

bool LeftoverSpot(LateState const& st, Player* bot, Position const& anchor, Position const& stack, float frame,
                  Position& out)
{
    Accept const accept = [&](Position const& p) { return !PointFouled(st, bot, p); };
    for (float const side : LEFTOVER_SIDES)
    {
        Position const beside = PointAt(anchor, frame + side, LEFTOVER_BESIDE);
        if (PointFouled(st, bot, beside))
            continue;

        Position const preferred = LeftoverFace(bot, beside, stack);
        if (!PointFouled(st, bot, preferred))
        {
            out = preferred;
            return true;
        }

        if (Sweep(preferred, std::vector<HazardCircle>(), LEFTOVER_SLIDE_MAX, ANCHOR_SLIDE_STEP, accept, &preferred,
                  FloorZ(), out))
            return true;
    }

    return false;
}

Position HealedSpot(LateState const& st, Player* bot, std::vector<Player*> const& members, Position const& spot)
{
    std::vector<Position> healers;
    for (Player* member : members)
        if (IsLkHealer(member) && !UnableToAct(member))
            healers.push_back(member->GetPosition());

    size_t const needed = std::min(healers.size(), LEFTOVER_HEALERS);
    auto const healed = [&](Position const& p)
    {
        return static_cast<size_t>(std::count_if(healers.begin(), healers.end(), [&p](Position const& healer)
                                                 { return healer.GetExactDist2d(p) <= LEFTOVER_HEALED; })) >= needed;
    };
    if (healed(spot))
        return spot;

    std::sort(healers.begin(), healers.end(), [&spot](Position const& a, Position const& b)
              { return a.GetExactDist2d(spot) < b.GetExactDist2d(spot); });
    Position const& toward = healers[needed - 1];
    float const way = spot.GetExactDist2d(toward);
    for (float step = ANCHOR_SLIDE_STEP; step < way; step += ANCHOR_SLIDE_STEP)
    {
        Position next = Toward(spot, toward, step);
        next.m_positionZ = FloorZ();
        if (healed(next) && !PointFouled(st, bot, next))
            return next;
    }

    return spot;
}

bool SetFouled(LateState const& st, Player* bot, Position const& anchor, float frame)
{
    return PointFouled(st, bot, anchor) ||
           PointFouled(st, bot, PointAt(anchor, frame + HOLDER_OFFSET.deg, HOLDER_OFFSET.r)) ||
           PointFouled(st, bot, PointAt(anchor, frame + STACK_OFFSET.deg, STACK_OFFSET.r));
}

Position ClearAnchor(LateState const& st, Player* bot, float frame, std::vector<Position> const& wanted,
                     Position const& current)
{
    auto const clear = [&](Position const& p) { return !SetFouled(st, bot, p, frame); };
    if (clear(wanted.front()))
        return wanted.front();

    if (clear(current))
        return current;

    auto const next = std::find_if(wanted.begin(), wanted.end(), clear);
    if (next != wanted.end())
        return *next;

    Accept const accept = [&](Position const& p) { return p.GetExactDist2d(LK_CENTER) <= ANCHOR_MAX_R && clear(p); };
    Position out;
    return Sweep(current, std::vector<HazardCircle>(), ANCHOR_SLIDE_MAX, ANCHOR_SLIDE_STEP, accept, &wanted.front(),
                 FloorZ(), out)
               ? out
               : current;
}

std::vector<Position> Lattice(LateState const& st, Player* bot, Position const& around, Position const& anchor,
                              float step, int rings)
{
    std::vector<std::pair<float, Position>> spots;
    float const rowHeight = step * std::sqrt(3.0f) / 2.0f;
    for (int j = -rings; j <= rings; ++j)
        for (int i = -rings; i <= rings; ++i)
        {
            float const ox = step * (static_cast<float>(i) + 0.5f * static_cast<float>(j));
            float const oy = rowHeight * static_cast<float>(j);
            if (std::sqrt(ox * ox + oy * oy) > step * static_cast<float>(rings) + 0.01f)
                continue;

            Position const p(around.GetPositionX() + ox, around.GetPositionY() + oy, FloorZ());
            if (!PointFouled(st, bot, p))
                spots.emplace_back(p.GetExactDist2d(anchor), p);
        }

    std::stable_sort(spots.begin(), spots.end(), [](auto const& a, auto const& b) { return a.first < b.first; });
    std::vector<Position> nodes;
    nodes.reserve(spots.size());
    for (auto const& spot : spots)
        nodes.push_back(spot.second);

    return nodes;
}

void PlaceMiddle(LateState& st, Player* bot, Position const& was, Position const& centre, float frame)
{
    Position const along = PointAt(centre, frame, st.crossed ? MIDDLE_PAST : MIDDLE_WAIT);
    float sides[] = {LEFTOVER_SIDES[0], LEFTOVER_SIDES[1]};
    auto const nearer = [&](float a, float b)
    {
        return was.GetExactDist2d(PointAt(along, frame + a, MIDDLE_ASIDE)) + 1.0f <
               was.GetExactDist2d(PointAt(along, frame + b, MIDDLE_ASIDE));
    };
    if (nearer(sides[1], sides[0]))
        std::swap(sides[0], sides[1]);

    st.camp = PointAt(along, frame + sides[0], MIDDLE_ASIDE);
    st.campOut = PointAt(along, frame + sides[0], MIDDLE_OUT);
    if (!PointFouled(st, bot, st.camp))
        return;

    Position const across = PointAt(along, frame + sides[1], MIDDLE_ASIDE);
    if (!PointFouled(st, bot, across))
    {
        st.camp = across;
        st.campOut = PointAt(along, frame + sides[1], MIDDLE_OUT);
        return;
    }

    Accept const accept = [&](Position const& p) { return !PointFouled(st, bot, p); };
    Position clear;
    if (Sweep(st.camp, std::vector<HazardCircle>(), MIDDLE_SWEEP, ANCHOR_SLIDE_STEP, accept, &along, FloorZ(), clear))
        st.camp = clear;
}

bool StandsInCamp(Player* member) { return PlayerbotAI::IsRanged(member) || IsLkHealer(member); }

bool StandsFar(LateState const& st, Player* member)
{
    return !st.farNodes.empty() && member->getClass() == CLASS_HUNTER && StandsInCamp(member);
}
}

void UpdateStack(LateState& st, Player* bot, Creature* boss, std::vector<Player*> const& members,
                 IccLichKingPhaseId phase)
{
    if (phase != IccLichKingPhaseId::Two && phase != IccLichKingPhaseId::Three)
    {
        st.stackValid = false;
        st.leftover = false;
        st.campLeftover = false;
        st.loose = false;
        st.middle = false;
        st.frameFor = 0;
        st.homeFor = 0;
        st.nodes.clear();
        st.campNodes.clear();
        st.farNodes.clear();
        st.node.clear();
        return;
    }

    bool const two = phase == IccLichKingPhaseId::Two;
    ValkyrInfo const* drag = two ? DragValkyr(st) : nullptr;
    bool const edge = two && EdgeDue(st, boss);
    uint8 const homeFor = edge ? FRAME_EDGE : two ? 1 : (st.side.Get() == SIDE_WEST ? 3 : 2);
    float const homeFrame = edge ? EDGE_DEG : two ? 0.0f : SideDeg(st.side.Get());
    Position const centre(LK_CENTER.GetPositionX(), LK_CENTER.GetPositionY(), FloorZ());
    std::vector<Position> homes;
    if (edge || !two)
        homes.push_back(PointAt(centre, homeFrame, edge ? EDGE_R : SIDE_R));
    else
        for (Polar const& camp : CAMPS)
            homes.push_back(PointAt(PointAt(centre, camp.deg, camp.r), homeFrame, STACK_OFFSET.r));

    if (homeFor != st.homeFor)
        st.home = homes.front();

    st.homeFor = homeFor;
    st.home = ClearAnchor(st, bot, homeFrame, homes, st.home);
    Position const campWas = st.camp;
    st.camp = PointAt(st.home, homeFrame + STACK_OFFSET.deg, STACK_OFFSET.r);
    LkState const* lk = LkStateOf(bot);
    st.middle = !two && lk && lk->returnMs;
    if (st.middle)
        PlaceMiddle(st, bot, campWas, centre, homeFrame);

    float frame = homeFrame;
    Position anchor = st.home;
    if (drag)
    {
        float const dx = drag->pos.GetPositionX() - centre.GetPositionX();
        float const dy = drag->pos.GetPositionY() - centre.GetPositionY();
        float const reach = std::sqrt(dx * dx + dy * dy);
        if (reach >= DRAG_MIN)
            frame = Position::NormalizeOrientation(std::atan2(dy, dx)) * 180.0f / static_cast<float>(M_PI);

        Position preferred = PointAt(centre, frame, std::min(reach, DRAG_MAX_R));
        if (preferred.GetExactDist2d(st.camp) > DRAG_FROM_CAMP)
        {
            preferred = Toward(st.camp, preferred, DRAG_FROM_CAMP);
            preferred.m_positionZ = FloorZ();
        }

        anchor = ClearAnchor(st, bot, frame, {preferred}, st.frameFor == FRAME_DRAG ? st.anchor : preferred);
    }

    st.frameFor = drag ? FRAME_DRAG : homeFor;
    st.anchor = anchor;
    st.frame = frame;
    st.holderSpot = PointAt(st.anchor, frame + HOLDER_OFFSET.deg, HOLDER_OFFSET.r);
    st.freeSpot = PointAt(st.anchor, frame + FREE_OFFSET.deg, FREE_OFFSET.r);
    st.stackCentre = PointAt(st.anchor, frame + STACK_OFFSET.deg, STACK_OFFSET.r);
    st.leftover =
        !LeftoversOf(bot).empty() && LeftoverSpot(st, bot, st.anchor, st.stackCentre, frame, st.leftoverSpot);
    st.campLeftover = drag && st.freeTank && LeftoverOn(bot, st.freeTank) &&
                      LeftoverSpot(st, bot, st.home, st.camp, homeFrame, st.campLeftoverSpot);
    if (st.campLeftover)
        st.campLeftoverSpot = HealedSpot(st, bot, members, st.campLeftoverSpot);

    st.stackValid = true;

    st.loose = !two && StandsLoose(st, bot);
    float const step = two ? CAMP_STEP : st.loose ? LOOSE_STEP : LATTICE_STEP;
    int const rings = st.loose ? LOOSE_RINGS : LATTICE_RINGS;
    st.nodes = Lattice(st, bot, st.stackCentre, st.anchor, step, rings);
    st.campNodes = drag        ? Lattice(st, bot, st.camp, st.home, step, rings)
                   : st.middle ? Lattice(st, bot, st.camp, st.camp, step, rings)
                               : st.nodes;
    Position const farSeat = PointAt(st.home, homeFrame + FAR_OFFSET.deg, FAR_OFFSET.r);
    st.farNodes = two ? Lattice(st, bot, farSeat, farSeat, CAMP_STEP, FAR_RINGS) : std::vector<Position>();

    std::vector<Player*> melee;
    std::vector<Player*> others;
    std::vector<Player*> hunters;
    for (Player* member : members)
    {
        if (!IsLkDutyBot(member) || !member->IsAlive() || member->GetGUID() == st.holder ||
            member->GetGUID() == st.freeTank)
            continue;

        std::vector<Player*>& group = StandsFar(st, member) ? hunters : StandsInCamp(member) ? others : melee;
        group.push_back(member);
    }

    std::sort(melee.begin(), melee.end(), IccGuidLess());
    std::sort(others.begin(), others.end(), IccGuidLess());
    std::sort(hunters.begin(), hunters.end(), IccGuidLess());
    st.node.clear();
    size_t rank = 0;
    for (Player* member : melee)
        st.node[member->GetGUID()] = rank++;

    rank = st.middle ? 0 : rank;
    for (Player* member : others)
        st.node[member->GetGUID()] = rank++;

    rank = 0;
    for (Player* member : hunters)
        st.node[member->GetGUID()] = rank++;
}

bool StackSpotOf(LateState const& st, Player* bot, IccLichKingPhaseId phase, Position& want, std::string& note)
{
    if (!st.stackValid || (phase != IccLichKingPhaseId::Two && phase != IccLichKingPhaseId::Three))
        return false;

    std::string tag;
    bool inCamp = false;
    if (bot->GetGUID() == st.holder)
    {
        bool const keep = st.leftover && LeftoverOn(bot, bot->GetGUID()) && SpareTankAble(st, bot);
        want = keep ? st.leftoverSpot : st.holderSpot;
        tag = keep ? "holder leftover" : "holder";
    }
    else if (bot->GetGUID() == st.freeTank)
    {
        inCamp = st.campLeftover;
        want = inCamp ? st.campLeftoverSpot : st.leftover ? st.leftoverSpot : st.freeSpot;
        tag = inCamp ? "camp leftover" : st.leftover ? "leftover" : "free";
    }
    else
    {
        auto const itr = st.node.find(bot->GetGUID());
        inCamp = StandsInCamp(bot);
        bool const seatFar = StandsFar(st, bot);
        std::vector<Position> const& nodes = seatFar ? st.farNodes : inCamp ? st.campNodes : st.nodes;
        if (itr == st.node.end() || nodes.empty())
            return false;

        size_t const node = itr->second % nodes.size();
        want = nodes[node];
        tag = (seatFar ? "far " : st.loose ? "loose " : inCamp && st.middle ? "middle " : "") + std::to_string(node + 1);
    }

    char const* mode = st.frameFor == FRAME_DRAG ? (inCamp ? "" : "drag ") : st.frameFor == FRAME_EDGE ? "edge " : "";
    note = phase == IccLichKingPhaseId::Two ? std::string("p2 ") + mode + tag
                                            : std::string("p3 ") + SideName(st.side.Get()) + " " + tag;
    return true;
}

void PlanCrossVia(LateState& st, Player* bot)
{
    float const away = SideDeg(st.side.Get());
    Position const centre(LK_CENTER.GetPositionX(), LK_CENTER.GetPositionY(), FloorZ());
    Position const across = PointAt(centre, away + 90.0f, 1.0f);
    float const px = across.GetPositionX() - centre.GetPositionX();
    float const py = across.GetPositionY() - centre.GetPositionY();
    std::vector<float> offsets;
    for (Player* member : LkMembersOnMap(bot))
        if (StandsInCamp(member) && !UnableToAct(member))
            offsets.push_back((member->GetPositionX() - centre.GetPositionX()) * px +
                              (member->GetPositionY() - centre.GetPositionY()) * py);

    st.crossViaFor = 0;
    if (offsets.empty())
        return;

    auto const middle = offsets.begin() + offsets.size() / 2;
    std::nth_element(offsets.begin(), middle, offsets.end());
    for (float const aside : CROSS_ASIDE)
    {
        Position const via = PointAt(centre, away + (*middle > 0.0f ? -90.0f : 90.0f), aside);
        if (PointFouled(st, bot, via))
            continue;

        st.crossViaFor = st.vileCastMs;
        st.crossVia = via;
        return;
    }
}

bool CrossesAside(LateState const& st, LateBot& bs, Player* bot, uint32 now, Position& via)
{
    LkState const* lk = LkStateOf(bot);
    ObjectGuid const own = bot->GetGUID();
    if (!lk || !st.wave || !st.crossViaFor || st.crossViaFor != st.vileCastMs || bs.viaDone == st.crossViaFor ||
        (own != st.holder && own != st.freeTank) ||
        std::none_of(lk->spirits.begin(), lk->spirits.end(),
                     [&own](SpiritInfo const& spirit) { return spirit.inCombat && spirit.victim == own; }))
        return false;

    if (!st.crossDue && (bot->GetExactDist2d(st.crossVia) <= CROSS_VIA_NEAR ||
                         getMSTimeDiff(st.crossViaFor, now) >= CROSS_VIA_MS ||
                         bot->GetExactDist2d(st.anchor) < st.crossVia.GetExactDist2d(st.anchor)))
    {
        bs.viaDone = st.crossViaFor;
        return false;
    }

    via = st.crossVia;
    return true;
}

bool StackOnEdge(LateState const& st) { return st.frameFor == FRAME_EDGE; }

bool CampOnEdge(LateState const& st) { return st.homeFor == FRAME_EDGE; }

size_t CampOf(LateState const& st)
{
    auto const nearest = std::min_element(std::begin(CAMPS), std::end(CAMPS),
                                          [&st](Polar const& a, Polar const& b) {
                                              return st.camp.GetExactDist2d(PolarSpot(a)) <
                                                     st.camp.GetExactDist2d(PolarSpot(b));
                                          });
    return static_cast<size_t>(nearest - std::begin(CAMPS));
}

Position FirstCamp() { return PolarSpot(CAMPS[0]); }

Position WalkInSpot(LkState const& st, Player* bot, Creature* boss)
{
    LateState ahead;
    ahead.holder = st.holder;
    ahead.freeTank = st.freeTank != st.holder ? st.freeTank : ObjectGuid::Empty;
    UpdateStack(ahead, bot, boss, LkMembersOnMap(bot), IccLichKingPhaseId::Two);

    Position spot;
    if (CircleWanted(ahead, bot, spot))
        return spot;

    std::string note;
    return StackSpotOf(ahead, bot, IccLichKingPhaseId::Two, spot, note) ? spot : ahead.stackCentre;
}
}
