/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingDefile.h"

#include <algorithm>
#include <cmath>
#include <list>
#include <string>
#include <utility>
#include <vector>

#include "Creature.h"
#include "ICCScripts.h"
#include "ICCSharedHelpers.h"
#include "LichKingStack.h"
#include "LichKingValkyrs.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr float DEFILE_SCAN = 150.0f;
constexpr float DEFILE_RADIUS_PER_SCALE = 10.0f;
constexpr float PUDDLE_TRIGGER = 2.0f;
constexpr float PUDDLE_SEGMENT = 1.5f;
constexpr float PUDDLE_STAND = PUDDLE_TRIGGER + PARK;
constexpr uint32 DEFILE_CAST_MS = 2000;
constexpr uint32 DEFILE_CAST_GRACE_MS = 300;
constexpr float DEFILE_RUN_MEMBERS = 12.0f;
constexpr float DEFILE_RUN_PUDDLES = 12.0f;
constexpr float DEFILE_RUN_SWEEP = 30.0f;
constexpr float DEFILE_RUN_FALLBACK[] = {12.0f, 8.0f};
constexpr float DEFILE_WAY = 12.0f;
constexpr float DEFILE_WAY_SWEEP = 18.0f;
constexpr float DEFILE_WALKS_FROM = 10.0f;
constexpr float DEFILE_CAMP_MOVED = 5.0f;
constexpr uint32 DEFILE_RETHINK_MS = 1000;
constexpr uint32 DEFILE_WALK_SPARE_MS = 300;
constexpr float DEFILE_CLEAR = 13.0f;
constexpr float DEFILE_CLEAR_SWEEP = 20.0f;
constexpr float PUDDLE_SWEEP = 25.0f;
constexpr float SIDE_UNDEFINED = 5.0f;
constexpr float SPREAD_STEP = 8.0f;
constexpr int SPREAD_RINGS = 3;
constexpr float SPREAD_DEALT_GAP = 5.0f;
constexpr float SPREAD_TANK_GAP = 5.0f;
constexpr float SPREAD_RANGED_SLACK = 3.0f;
constexpr uint32 DEFILE_FIRST_MS = 38000;
constexpr uint32 DEFILE_EVERY_MS = 32500;
constexpr int32 SPREE_LEAD_MS = 2500;
constexpr int32 SPREE_LATE_MS = 9000;
constexpr uint32 VALKYR_FIRST_MS = 20000;
constexpr uint32 VALKYR_EVERY_MS = 45000;
constexpr int32 VALKYR_PUSHED_MS = 5000;
constexpr int32 GRAB_LEAD_MS = 5000;
constexpr int32 GRAB_TAIL_MS = 6000;

int32 Ahead(uint32 from, uint32 to) { return static_cast<int32>(to - from); }

uint32 Later(uint32 when, int32 ms) { return when + static_cast<uint32>(ms); }

bool FindRunOffWay(LateState const& st, Player* finder, Player* target, Position& out)
{
    if (!st.side.Get() || !st.stackValid)
        return false;

    std::vector<std::pair<Position, Position>> ways;
    size_t placed = 0;
    size_t walking = 0;
    for (Player* member : LkMembersOnMap(finder))
    {
        if (member == target || !member->IsAlive() || !OnPlatform(member))
            continue;

        Position want = member->GetPosition();
        std::string note;
        placed += StackSpotOf(st, member, IccLichKingPhaseId::Three, want, note) ? 1 : 0;
        ways.emplace_back(member->GetPosition(), want);
        walking += member->GetExactDist2d(want) >= DEFILE_WALKS_FROM ? 1 : 0;
    }

    if (walking * 2 <= placed)
        return false;

    std::vector<HazardCircle> circles;
    for (PuddleInfo const& puddle : st.puddles)
        circles.emplace_back(puddle.pos, puddle.radius + DEFILE_RUN_PUDDLES);

    Position const from = target->GetPosition();
    Position const away = Toward(from, st.camp, -DEFILE_RUN_SWEEP);
    Accept const accept = [&](Position const& p)
    {
        return p.GetExactDist2d(LK_CENTER) <= ANCHOR_MAX_R &&
               std::none_of(ways.begin(), ways.end(), [&p](std::pair<Position, Position> const& way)
                            { return SegmentCrossesCircle(way.first, way.second, HazardCircle(p, DEFILE_WAY)); }) &&
               SegmentClear(st.puddles, from, p, &from) && PlatformAccepts(finder, p);
    };
    return Sweep(from, circles, DEFILE_WAY_SWEEP, SWEEP_STEP, accept, &away, FloorZ(), out);
}

bool FindRunSpot(LateState const& st, Player* finder, Player* target, Position& out)
{
    if (FindRunOffWay(st, finder, target, out))
        return true;

    std::vector<HazardCircle> circles;
    for (Player* member : LkMembersOnMap(finder))
        if (member != target && member->IsAlive() && OnPlatform(member))
            circles.emplace_back(member->GetPosition(), DEFILE_RUN_MEMBERS);

    for (PuddleInfo const& puddle : st.puddles)
        circles.emplace_back(puddle.pos, puddle.radius + DEFILE_RUN_PUDDLES);

    Position const from = target->GetPosition();
    float const toPile = std::min(from.GetExactDist2d(st.camp), from.GetExactDist2d(st.stackCentre));
    bool const apart = StandsApart(st, target) && from.GetExactDist2d(st.apart) < toPile;
    bool const camped = st.stackValid && from.GetExactDist2d(st.camp) < from.GetExactDist2d(st.stackCentre);
    Position const centre = !st.stackValid ? LK_CENTER : apart ? st.apart : camped ? st.camp : st.stackCentre;
    Position const& prefer = camped && st.middle ? st.campOut : LK_CENTER;
    bool const inward = apart || CampOnEdge(st);
    float const sx = (inward ? LK_CENTER : from).GetPositionX() - centre.GetPositionX();
    float const sy = (inward ? LK_CENTER : from).GetPositionY() - centre.GetPositionY();
    bool const sided = std::sqrt(sx * sx + sy * sy) >= SIDE_UNDEFINED;

    Accept const accept = [&](Position const& p)
    {
        if (p.GetExactDist2d(LK_CENTER) > ANCHOR_MAX_R)
            return false;

        float const along =
            (p.GetPositionX() - centre.GetPositionX()) * sx + (p.GetPositionY() - centre.GetPositionY()) * sy;
        if (sided && along < 0.0f)
            return false;

        return SegmentClear(st.puddles, from, p, &from) && PlatformAccepts(finder, p);
    };

    if (Sweep(from, circles, DEFILE_RUN_SWEEP, SWEEP_STEP, accept, &prefer, FloorZ(), out))
        return true;

    float dx = sided ? sx : from.GetPositionX() - LK_CENTER.GetPositionX();
    float dy = sided ? sy : from.GetPositionY() - LK_CENTER.GetPositionY();
    float const length = std::sqrt(dx * dx + dy * dy);
    if (length < 0.1f)
    {
        dx = 1.0f;
        dy = 0.0f;
    }
    else
    {
        dx /= length;
        dy /= length;
    }

    for (float const distance : DEFILE_RUN_FALLBACK)
    {
        Position const p(from.GetPositionX() + dx * distance, from.GetPositionY() + dy * distance, FloorZ());
        if (accept(p) && !PuddleFouls(st, p))
        {
            out = p;
            return true;
        }
    }

    return false;
}

bool FindClearSpot(LateState const& st, Player* bot, Position const& landing, Position const* prefer, Position& out)
{
    std::vector<HazardCircle> circles;
    circles.emplace_back(landing, DEFILE_CLEAR + PARK);
    for (PuddleInfo const& puddle : st.puddles)
        circles.emplace_back(puddle.pos, puddle.radius + PUDDLE_STAND);

    Position const from = bot->GetPosition();
    Accept const accept = [&](Position const& p)
    { return SegmentClear(st.puddles, from, p, &from) && PlatformAccepts(bot, p); };
    return Sweep(from, circles, DEFILE_CLEAR_SWEEP, SWEEP_STEP, accept, prefer, FloorZ(), out);
}

bool ClearsOnTheWay(LateState const& st, Player* bot, Position const& landing, Position const& want, uint32 now)
{
    uint32 const since = getMSTimeDiff(st.defileCastMs, now) + DEFILE_WALK_SPARE_MS;
    if (since >= DEFILE_CAST_MS || !st.side.Get() || bot->GetGUID() == st.soaker || bot->GetGUID() == st.trapper)
        return false;

    float const run = bot->GetSpeed(MOVE_RUN) * static_cast<float>(DEFILE_CAST_MS - since) / 1000.0f;
    Position const from = bot->GetPosition();
    Position const there = from.GetExactDist2d(want) <= run ? want : Toward(from, want, run);
    return SegmentClear(st.puddles, from, there, &from) &&
           !SegmentCrossesCircle(there, want, HazardCircle(landing, DEFILE_CLEAR + PARK));
}

bool SpreadSpot(LateState const& st, Player* bot, Creature* carrier, Position const& landing, Position& out)
{
    auto const itr = st.spreadSpots.find(bot->GetGUID());
    if (itr == st.spreadSpots.end())
        return false;

    out = itr->second;
    if (carrier)
    {
        Position const valkyr(carrier->GetPositionX(), carrier->GetPositionY(), FloorZ());
        float const keep = PlayerbotAI::IsRanged(bot) ? RANGED_REACH - SPREAD_RANGED_SLACK
                                                      : std::max(bot->GetMeleeRange(carrier) - PARK, PARK);
        if (out.GetExactDist2d(valkyr) > keep)
            out = Toward(valkyr, out, keep);
    }

    Position const from = bot->GetPosition();
    return out.GetExactDist2d(landing) >= DEFILE_CLEAR + PARK && PlatformAccepts(bot, out) &&
           !PuddleFouls(st, out) && SegmentClear(st.puddles, from, out, &from);
}

bool Spreads(LateState const& st, LateBot const& bs, Player* bot, Creature* carrier)
{
    ObjectGuid const guid = bot->GetGUID();
    if (guid == st.holder || guid == st.freeTank || bs.edge || (st.wave && (guid == st.soaker || guid == st.trapper)))
        return false;

    return !bs.chase || (carrier && InReach(bot, carrier));
}

void DealSpread(LateState& st, Player* bot, std::vector<Player*>& members, Position const& around,
                Position const& anchor)
{
    auto const dealt = [&](Position const& p)
    {
        return std::any_of(st.spreadSpots.begin(), st.spreadSpots.end(),
                           [&](auto const& entry) { return entry.second.GetExactDist2d(p) < SPREAD_DEALT_GAP; });
    };

    std::vector<std::pair<float, Position>> spots;
    float const rowHeight = SPREAD_STEP * std::sqrt(3.0f) / 2.0f;
    for (int j = -SPREAD_RINGS; j <= SPREAD_RINGS; ++j)
        for (int i = -SPREAD_RINGS; i <= SPREAD_RINGS; ++i)
        {
            float const ox = SPREAD_STEP * (static_cast<float>(i) + 0.5f * static_cast<float>(j));
            float const oy = rowHeight * static_cast<float>(j);
            if (std::sqrt(ox * ox + oy * oy) > SPREAD_STEP * SPREAD_RINGS + 0.01f)
                continue;

            Position const p(around.GetPositionX() + ox, around.GetPositionY() + oy, FloorZ());
            if (p.GetExactDist2d(st.holderSpot) < SPREAD_TANK_GAP || p.GetExactDist2d(st.freeSpot) < SPREAD_TANK_GAP ||
                !PlatformAccepts(bot, p) || PuddleFouls(st, p) || dealt(p))
                continue;

            spots.emplace_back(p.GetExactDist2d(anchor), p);
        }

    std::stable_sort(spots.begin(), spots.end(), [](auto const& a, auto const& b) { return a.first < b.first; });
    std::sort(members.begin(), members.end(), IccGuidLess());
    for (size_t rank = 0; rank < members.size() && rank < spots.size(); ++rank)
        st.spreadSpots[members[rank]->GetGUID()] = spots[rank].second;
}

void LatchSpread(LateState& st, Player* bot)
{
    std::vector<Player*> melee;
    std::vector<Player*> others;
    std::vector<Player*> apart;
    for (Player* member : LkMembersOnMap(bot))
    {
        if (!IsLkDutyBot(member) || !member->IsAlive() || member->GetGUID() == st.holder ||
            member->GetGUID() == st.freeTank)
            continue;

        bool const camps = PlayerbotAI::IsRanged(member) || IsLkHealer(member);
        (StandsApart(st, member) ? apart : camps ? others : melee).push_back(member);
    }

    st.spreadSpots.clear();
    DealSpread(st, bot, melee, st.stackCentre, st.anchor);
    DealSpread(st, bot, others, st.camp, st.middle ? st.camp : st.home);
    DealSpread(st, bot, apart, st.apart, st.apart);
}

bool FindPuddleExit(LateState const& st, Player* bot, Position const* prefer, Position& out)
{
    std::vector<HazardCircle> circles;
    for (PuddleInfo const& puddle : st.puddles)
        circles.emplace_back(puddle.pos, puddle.radius + PUDDLE_STAND);

    Position const from = bot->GetPosition();
    Accept const accept = [&](Position const& p)
    { return SegmentClear(st.puddles, from, p, &from) && PlatformAccepts(bot, p); };
    return Sweep(from, circles, PUDDLE_SWEEP, SWEEP_STEP, accept, prefer, FloorZ(), out);
}
}

std::vector<PuddleInfo> PuddlesSeen(Player* bot)
{
    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, DEFILE_NPC_ID, DEFILE_SCAN);
    std::vector<PuddleInfo> puddles;
    for (Creature* unit : found)
        if (unit->IsAlive() && unit->GetExactDist2d(LK_CENTER) <= PLATFORM_REACH)
            puddles.push_back(
                {unit->GetGUID(), unit->GetPosition(), DEFILE_RADIUS_PER_SCALE * unit->GetObjectScale()});

    return puddles;
}

bool PuddleFouls(LateState const& st, Position const& p)
{
    return std::any_of(st.puddles.begin(), st.puddles.end(), [&](PuddleInfo const& puddle)
                       { return puddle.pos.GetExactDist2d(p) < puddle.radius + PUDDLE_STAND; });
}

bool PuddleTrips(LateState const& st, Position const& p)
{
    return std::any_of(st.puddles.begin(), st.puddles.end(), [&](PuddleInfo const& puddle)
                       { return puddle.pos.GetExactDist2d(p) < puddle.radius + PUDDLE_TRIGGER; });
}

bool SegmentClear(std::vector<PuddleInfo> const& puddles, Position const& from, Position const& to,
                  Position const* inside)
{
    for (PuddleInfo const& puddle : puddles)
    {
        if (inside && puddle.pos.GetExactDist2d(*inside) < puddle.radius + PUDDLE_TRIGGER)
            continue;

        if (SegmentCrossesCircle(from, to, HazardCircle(puddle.pos, puddle.radius + PUDDLE_SEGMENT)))
            return false;
    }

    return true;
}

bool PlanStep(LateState const& st, Player* bot, Position const& dest, Position& out)
{
    Position const from = bot->GetPosition();
    PuddleInfo const* block = nullptr;
    float blockDistance = 0.0f;
    for (PuddleInfo const& puddle : st.puddles)
    {
        if (!SegmentCrossesCircle(from, dest, HazardCircle(puddle.pos, puddle.radius + PUDDLE_SEGMENT)))
            continue;

        float const distance = from.GetExactDist2d(puddle.pos);
        if (!block || distance < blockDistance)
        {
            block = &puddle;
            blockDistance = distance;
        }
    }

    if (!block)
    {
        out = dest;
        return true;
    }

    float const dx = dest.GetPositionX() - from.GetPositionX();
    float const dy = dest.GetPositionY() - from.GetPositionY();
    float const length = std::sqrt(dx * dx + dy * dy);
    if (length < 0.01f)
    {
        out = dest;
        return true;
    }

    float const px = -dy / length;
    float const py = dx / length;
    for (float const extra : {PUDDLE_STAND + 1.0f, PUDDLE_STAND + 4.0f})
    {
        bool found = false;
        float best = 0.0f;
        for (float const side : {1.0f, -1.0f})
        {
            float const r = block->radius + extra;
            Position const waypoint(block->pos.GetPositionX() + px * side * r,
                                    block->pos.GetPositionY() + py * side * r, dest.GetPositionZ());
            if (!PlatformAccepts(bot, waypoint) || !SegmentClear(st.puddles, from, waypoint) ||
                !SegmentClear(st.puddles, waypoint, dest))
                continue;

            float const cost = from.GetExactDist2d(waypoint) + waypoint.GetExactDist2d(dest);
            if (!found || cost < best)
            {
                out = waypoint;
                best = cost;
                found = true;
            }
        }

        if (found)
            return true;
    }

    return false;
}

void DetectDefileCast(LateState& st, Player* bot, uint32 now)
{
    IcecrownHelpers::DefileCastInfo const& cast = IcecrownHelpers::IccState(bot->GetInstanceId()).defileCast;
    uint32 const window = DEFILE_CAST_MS + DEFILE_CAST_GRACE_MS;
    uint32 const since = getMSTimeDiff(cast.castTime, now);
    bool const fresh = cast.castTime != st.defileCastMs;
    bool const campMoved = !fresh && st.side.Get() && since <= DEFILE_RETHINK_MS &&
                           st.camp.GetExactDist2d(st.defileCamp) > DEFILE_CAMP_MOVED;
    if (campMoved)
    {
        st.spreading = false;
        for (auto& entry : st.bots)
            entry.second.defileFor = 0;
    }

    if (cast.targetGuid && (fresh || campMoved) && since <= window)
    {
        st.defileCastMs = cast.castTime;
        st.defileCamp = st.camp;
        st.defileTarget = cast.targetGuid;
        st.defileDueMs = cast.castTime + DEFILE_EVERY_MS;
        st.defileRunValid = false;
        Player* target = PlayerOf(bot, cast.targetGuid);
        if (target && IsLkDutyBot(target) && OnPlatform(target) && !UnableToAct(target))
            st.defileRunValid = FindRunSpot(st, bot, target, st.defileRunSpot);

        if (st.defileRunValid && target->HasUnitState(UNIT_STATE_CASTING))
            GET_PLAYERBOT_AI(target)->RequestSpellInterrupt();

        if (st.valkyrDueMs)
        {
            int32 const gap = Ahead(cast.castTime, st.valkyrDueMs);
            if (gap > 0 && gap < VALKYR_PUSHED_MS)
                st.valkyrDueMs = Later(cast.castTime, VALKYR_PUSHED_MS);
        }
    }

    st.defileActive = st.defileTarget && getMSTimeDiff(st.defileCastMs, now) <= window;
}

bool ValkyrGrabDue(LateState const& st, uint32 now)
{
    if (!st.valkyrDueMs)
        return false;

    int32 const left = Ahead(now, st.valkyrDueMs);
    return left <= GRAB_LEAD_MS || left >= static_cast<int32>(VALKYR_EVERY_MS) - GRAB_TAIL_MS;
}

void UpdateValkyrDue(LateState& st, Player* bot, uint32 now)
{
    if (LkState const* lk = LkStateOf(bot); lk && lk->quakeMs && lk->quakeMs != st.quakeMs)
    {
        st.quakeMs = lk->quakeMs;
        st.defileDueMs = lk->quakeMs + DEFILE_FIRST_MS;
        st.valkyrDueMs = lk->quakeSecond ? 0 : lk->quakeMs + VALKYR_FIRST_MS;
    }

    while (st.valkyrDueMs && Ahead(st.valkyrDueMs, now) >= 0)
        st.valkyrDueMs += VALKYR_EVERY_MS;
}

bool IsLkSpreeHeld(PlayerbotAI* botAI)
{
    LateState const* st = LiveLateStateOf(botAI);
    if (!st || botAI->GetBot()->getClass() != CLASS_ROGUE)
        return false;

    int32 const left = st->defileDueMs ? Ahead(getMSTime(), st->defileDueMs) : SPREE_LEAD_MS + 1;
    return st->defileActive || (left <= SPREE_LEAD_MS && left >= -SPREE_LATE_MS);
}

void UpdateSpread(LateState& st, Player* bot, IccLichKingPhaseId phase)
{
    bool const platform = phase == IccLichKingPhaseId::Two || phase == IccLichKingPhaseId::Three;
    if (!platform || !st.defileActive || st.defileRunValid)
    {
        st.spreading = false;
        st.spreadSpots.clear();
        return;
    }

    if (st.spreading || !st.stackValid)
        return;

    st.spreading = true;
    LatchSpread(st, bot);
}

bool DefileWalk(LateState& st, LateBot& bs, Player* bot, Position const* prefer, uint32 now, LateWalkKind& kind,
                Position& spot, std::string& note)
{
    if (st.defileActive)
    {
        if (st.defileTarget == bot->GetGUID())
        {
            if (st.defileRunValid)
            {
                kind = LateWalkKind::DefileRun;
                spot = st.defileRunSpot;
                note = "run";
                return true;
            }
        }
        else if (Player* target = PlayerOf(bot, st.defileTarget))
        {
            if (bs.defileFor == st.defileCastMs && bs.defileValid)
            {
                kind = bs.defileSpread ? LateWalkKind::DefileSpread : LateWalkKind::DefileClear;
                spot = bs.defileSpot;
                note = bs.defileSpread ? "spread" : "clear";
                return true;
            }

            Position const landing = st.defileRunValid ? st.defileRunSpot : target->GetPosition();
            Creature* carrier = FocusFor(st, bot);
            if (bs.defileFor != st.defileCastMs && Spreads(st, bs, bot, carrier) &&
                SpreadSpot(st, bot, carrier, landing, bs.defileSpot))
            {
                bs.defileFor = st.defileCastMs;
                bs.defileValid = true;
                bs.defileSpread = true;
                bs.defileBlockedMs = 0;
                kind = LateWalkKind::DefileSpread;
                spot = bs.defileSpot;
                note = "spread";
                return true;
            }

            bool const atDefile = bot->GetExactDist2d(landing) < DEFILE_CLEAR;
            bool const retry = bs.defileFor != st.defileCastMs || !bs.defileBlockedMs ||
                               getMSTimeDiff(bs.defileBlockedMs, now) >= SWEEP_RETRY_MS;
            if (atDefile && retry && !(prefer && ClearsOnTheWay(st, bot, landing, *prefer, now)))
            {
                bs.defileFor = st.defileCastMs;
                bs.defileSpread = false;
                bs.defileValid = FindClearSpot(st, bot, landing, prefer, bs.defileSpot);
                bs.defileBlockedMs = bs.defileValid ? 0 : now;
                if (bs.defileValid)
                {
                    kind = LateWalkKind::DefileClear;
                    spot = bs.defileSpot;
                    note = "clear";
                    return true;
                }
            }
        }
    }

    if (bs.puddleValid)
    {
        if (!PuddleTrips(st, bs.puddleSpot) && bot->GetExactDist2d(bs.puddleSpot) > PARK)
        {
            kind = LateWalkKind::Puddle;
            spot = bs.puddleSpot;
            note = "puddle " + Counter(bs.puddle);
            return true;
        }

        bs.puddleValid = false;
    }

    PuddleInfo const* in = nullptr;
    float nearest = 0.0f;
    for (PuddleInfo const& puddle : st.puddles)
    {
        float const distance = bot->GetExactDist2d(puddle.pos);
        if (distance < puddle.radius + PUDDLE_TRIGGER && (!in || distance < nearest))
        {
            in = &puddle;
            nearest = distance;
        }
    }

    if (!in || (bs.puddleBlockedMs && getMSTimeDiff(bs.puddleBlockedMs, now) < SWEEP_RETRY_MS))
        return false;

    bs.puddle = in->guid;
    bs.puddleValid = FindPuddleExit(st, bot, prefer, bs.puddleSpot);
    bs.puddleBlockedMs = bs.puddleValid ? 0 : now;
    if (!bs.puddleValid)
        return false;

    kind = LateWalkKind::Puddle;
    spot = bs.puddleSpot;
    note = "puddle " + Counter(bs.puddle);
    return true;
}
}
