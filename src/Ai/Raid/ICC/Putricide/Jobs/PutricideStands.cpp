/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideStands.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <tuple>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "PutricideDodge.h"
#include "PutricidePlague.h"
#include "PutricideStack.h"
#include "Timer.h"

namespace IccPutricide
{
namespace
{
constexpr float GROUP_ANCHOR = 10.0f;
constexpr float GROUP_NEAR = 6.5f;
constexpr float GROUP_FAR = 16.0f;
constexpr float GROUP_SPACING = 4.5f;
constexpr uint8 GROUP_SLOTS = 19;
constexpr uint8 GROUP_BEARINGS = 16;
constexpr uint8 GROUP_SLACK = 2;
constexpr float GROUP_PUDDLE_AHEAD = 2.0f;
constexpr float BACK_RADIUS = 22.0f;
constexpr uint8 BACK_SLOTS = 7;
constexpr float BACK_STEP_DEG = 16.0f;
constexpr uint8 SLOT_COUNT = GROUP_SLOTS + BACK_SLOTS;
constexpr uint8 STAND_TANK = SLOT_COUNT + 1;
constexpr uint8 STAND_STAY = STAND_TANK + 1;

constexpr uint8 SPOT_CENTRE = 1;
constexpr uint8 RING_FIRST = 10;
constexpr uint8 RING_SPOTS = 8;
constexpr uint8 ROUTE_START = 13;
constexpr uint8 WAIT_RING_BEFORE = 15;
constexpr float WALL_STEP_DEG = 360.0f / PP_WALL_SPOTS;
constexpr uint32 OPENING_MAX_MS = 16000;
constexpr uint32 RESERVE_GRACE_MS = 1000;
constexpr float SPOT_BOSS_CLEAR = 9.0f;
constexpr float SPOT_PUDDLE_MARGIN = 2.0f;
constexpr float SPOT_BOMB_CLEAR = 9.0f;
constexpr float SPOT_PICK_MARGIN = 1.0f;
constexpr float SPOT_SWITCH_MARGIN = 2.0f;
constexpr float DRAG_SHORT = 1.5f;
constexpr float RING_RELEASE = 15.0f;
constexpr float RING_REHOLD = 10.0f;

constexpr float SLOT_MARGIN = 1.0f + PP_STAND_PARK;
constexpr float STAY_HEAL_MARGIN = 4.0f;

struct Offset
{
    float along = 0.0f;
    float across = 0.0f;
};

std::array<Offset, GROUP_SLOTS> const& GroupOffsets()
{
    static std::array<Offset, GROUP_SLOTS> const offsets = []
    {
        float const rowStep = GROUP_SPACING * std::sqrt(3.0f) / 2.0f;
        std::vector<Offset> lattice;
        for (int32 row = -5; row <= 5; ++row)
            for (int32 col = -5; col <= 5; ++col)
            {
                Offset const at{GROUP_ANCHOR + row * rowStep, (col + (row % 2 ? 0.5f : 0.0f)) * GROUP_SPACING};
                float const fromSpot = std::hypot(at.along, at.across);
                if (fromSpot >= GROUP_NEAR && fromSpot <= GROUP_FAR)
                    lattice.push_back(at);
            }

        auto const key = [](Offset const& at)
        {
            return std::make_tuple(std::lround(std::hypot(at.along - GROUP_ANCHOR, at.across) * 100.0f),
                                   std::lround(at.across * 100.0f), std::lround(at.along * 100.0f));
        };
        std::sort(lattice.begin(), lattice.end(),
                  [&key](Offset const& left, Offset const& right) { return key(left) < key(right); });

        std::array<Offset, GROUP_SLOTS> nearest{};
        std::copy_n(lattice.begin(), std::min<size_t>(lattice.size(), GROUP_SLOTS), nearest.begin());
        return nearest;
    }();
    return offsets;
}

float GroupBearing(uint8 group) { return (std::max<uint8>(group, 1) - 1) * 2.0f * PI_F / GROUP_BEARINGS; }

Position RingPoint(Position const& centre, float radius, float bearingDeg)
{
    float const angle = bearingDeg * PI_F / 180.0f;
    return Position(centre.GetPositionX() + radius * std::cos(angle), centre.GetPositionY() + radius * std::sin(angle),
                    ICC_PP_CENTER.GetPositionZ());
}

bool IsWallSpot(uint8 id) { return id >= PP_WALL_FIRST && id <= PP_SPOT_COUNT; }

Position SpotPos(uint8 id)
{
    if (id <= SPOT_CENTRE)
        return ICC_PP_CENTER;

    if (IsWallSpot(id))
        return RingPoint(ICC_PP_CENTER, PP_WALL_RADIUS, WALL_STEP_DEG * (id - PP_WALL_FIRST));

    if (id < RING_FIRST)
        return RingPoint(ICC_PP_CENTER, PP_SPOT_RING_NEAR, 45.0f * (id - 2));

    return RingPoint(ICC_PP_CENTER, PP_SPOT_RING_FAR, 22.5f + 45.0f * (id - RING_FIRST));
}

bool IsGroupSlot(uint8 id) { return id >= 1 && id <= GROUP_SLOTS; }

Position SlotPos(Position const& spot, uint8 group, uint8 id)
{
    float const bearing = GroupBearing(group);
    if (IsGroupSlot(id))
    {
        Offset const& at = GroupOffsets()[id - 1];
        float const c = std::cos(bearing);
        float const s = std::sin(bearing);
        return Position(spot.GetPositionX() + at.along * c - at.across * s,
                        spot.GetPositionY() + at.along * s + at.across * c, ICC_PP_CENTER.GetPositionZ());
    }

    uint8 const back = id - GROUP_SLOTS;
    float const step = (back / 2) * (back % 2 ? 1.0f : -1.0f) * BACK_STEP_DEG;
    return RingPoint(spot, BACK_RADIUS, bearing * 180.0f / PI_F + step);
}

bool SpotFouled(PpState const& st, Position const& at, float extra)
{
    for (Puddle const& puddle : st.puddles)
        if (puddle.at.GetExactDist2d(at) < puddle.radius + SPOT_BOSS_CLEAR + SPOT_PUDDLE_MARGIN + extra)
            return true;

    for (Bomb const& bomb : st.bombs)
        if (bomb.at.GetExactDist2d(at) < SPOT_BOMB_CLEAR + extra)
            return true;

    return false;
}

float SpotClearance(PpState const& st, Position const& at)
{
    float clearance = 1000.0f;
    for (Puddle const& puddle : st.puddles)
        clearance = std::min(clearance, puddle.at.GetExactDist2d(at) - puddle.radius);
    for (Bomb const& bomb : st.bombs)
        clearance = std::min(clearance, bomb.at.GetExactDist2d(at));

    return clearance;
}

Position TankStandFor(Position const& spot, Position const& from, Creature* boss)
{
    float dx = spot.GetPositionX() - from.GetPositionX();
    float dy = spot.GetPositionY() - from.GetPositionY();
    float length = std::sqrt(dx * dx + dy * dy);
    if (length < 1.0f)
    {
        dx = spot.GetPositionX() - ICC_PP_CENTER.GetPositionX();
        dy = spot.GetPositionY() - ICC_PP_CENTER.GetPositionY();
        length = std::sqrt(dx * dx + dy * dy);
    }

    if (length < 1.0f)
    {
        dx = 0.0f;
        dy = -1.0f;
        length = 1.0f;
    }

    float const reach = MeleeRange(boss) - DRAG_SHORT;
    return Position(spot.GetPositionX() + dx / length * reach, spot.GetPositionY() + dy / length * reach,
                    ICC_PP_CENTER.GetPositionZ());
}

Position StaySpot(Player* bot, Creature* boss)
{
    Position const here = bot->GetPosition();
    Unit* victim = PlayerbotAI::IsHeal(bot) ? boss->GetVictim() : nullptr;
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    if (!holder || holder == bot)
        return here;

    float const reach = sPlayerbotAIConfig.HealDistance - STAY_HEAL_MARGIN;
    float const distance = holder->GetExactDist2d(here);
    if (distance <= reach)
        return here;

    float const scale = reach / distance;
    return Position(holder->GetPositionX() + (here.GetPositionX() - holder->GetPositionX()) * scale,
                    holder->GetPositionY() + (here.GetPositionY() - holder->GetPositionY()) * scale,
                    ICC_PP_CENTER.GetPositionZ());
}

bool SlotUsable(PpState const& st, uint8 group, uint8 id, uint32 now, bool ahead = false)
{
    Position const spot = SlotPos(st.spotPos, group, id);
    if (spot.GetExactDist2d(ICC_PP_CENTER) > ROOM_RADIUS)
        return false;

    float const growth = PUDDLE_GROWTH + (ahead ? GROUP_PUDDLE_AHEAD : 0.0f);
    for (Puddle const& puddle : st.puddles)
        if (puddle.at.GetExactDist2d(spot) < puddle.radius + growth + SLOT_MARGIN)
            return false;

    for (Bomb const& bomb : st.bombs)
    {
        float const radius = ahead || bomb.ageMs >= BLAST_ARMED_MS ? PP_BLAST_RADIUS : PP_GAS_RADIUS;
        if (bomb.at.GetExactDist2d(spot) < radius + SLOT_MARGIN)
            return false;
    }

    for (Goo const& goo : st.goo)
        if (static_cast<int32>(goo.landsMs - now) > 0 && goo.at.GetExactDist2d(spot) < PP_GOO_RADIUS + SLOT_MARGIN)
            return false;

    return true;
}

uint8 GroupCost(PpState const& st, uint8 group, uint8 need, uint32 now)
{
    if (!need)
        return 0;

    uint8 usable = 0;
    for (uint8 id = 1; id <= GROUP_SLOTS; ++id)
        if (SlotUsable(st, group, id, now, true) && ++usable == need)
            return id;

    return GROUP_SLOTS + need - usable;
}

float GroupFacing(PpState const& st)
{
    float const dx = st.spotPos.GetPositionX() - ICC_PP_CENTER.GetPositionX();
    float const dy = st.spotPos.GetPositionY() - ICC_PP_CENTER.GetPositionY();
    if (st.spot.Get() == SPOT_CENTRE || std::hypot(dx, dy) < 1.0f)
        return std::atan2(st.spotPos.GetPositionY() - st.tankStand.GetPositionY(),
                          st.spotPos.GetPositionX() - st.tankStand.GetPositionX());

    if (st.spot.Get() == PP_SPOT_OPENING && !st.openingEndMs)
        return std::atan2(dy, dx) + PI_F / 2.0f;

    return st.phase == 3 && !IsWallSpot(st.spot.Get()) ? std::atan2(dy, dx) : std::atan2(-dy, -dx);
}

void UpdateGroup(PpState& st, uint8 need, uint32 now)
{
    uint8 const current = st.group.Get();
    bool const held = current && st.groupSpot == st.spot.Get();
    uint8 const tight = need + GROUP_SLACK;
    uint8 const currentCost = held ? GroupCost(st, current, need, now) : 0;
    if (held && currentCost <= tight)
        return;

    float const behind = GroupFacing(st);
    uint8 best = 0;
    uint8 bestCost = 0;
    float bestTurn = 0.0f;
    for (uint8 group = 1; group <= GROUP_BEARINGS; ++group)
    {
        uint8 cost = GroupCost(st, group, need, now);
        if (cost <= tight)
            cost = 0;

        float const turn = std::fabs(std::remainder(GroupBearing(group) - behind, 2.0f * PI_F));
        if (!best || cost < bestCost || (cost == bestCost && turn < bestTurn))
        {
            best = group;
            bestCost = cost;
            bestTurn = turn;
        }
    }

    if (held && bestCost + GROUP_SLACK >= currentCost)
        return;

    st.group = best;
    st.groupSpot = st.spot.Get();
}

bool SpotCandidate(uint8 id, bool wall) { return wall ? IsWallSpot(id) : !IsWallSpot(id); }

uint8 WidestSpot(PpState const& st, uint8 from, bool wall)
{
    uint8 best = 0;
    float bestClearance = 0.0f;
    for (uint8 candidate = 1; candidate <= PP_SPOT_COUNT; ++candidate)
    {
        if (!SpotCandidate(candidate, wall))
            continue;

        float const clearance = SpotClearance(st, SpotPos(candidate));
        if (!best || clearance > bestClearance)
        {
            best = candidate;
            bestClearance = clearance;
        }
    }

    return from && bestClearance < SpotClearance(st, SpotPos(from)) + SPOT_SWITCH_MARGIN ? from : best;
}

uint8 NearestClearSpot(PpState const& st, uint8 from)
{
    Position const at = SpotPos(from);
    uint8 best = 0;
    float bestTravel = 0.0f;
    for (uint8 candidate = 1; candidate <= PP_SPOT_COUNT; ++candidate)
    {
        Position const to = SpotPos(candidate);
        if (!SpotCandidate(candidate, true) || SpotFouled(st, to, SPOT_PICK_MARGIN))
            continue;

        float const travel = to.GetExactDist2d(at);
        if (!best || travel < bestTravel)
        {
            best = candidate;
            bestTravel = travel;
        }
    }

    return best ? best : WidestSpot(st, from, true);
}

uint8 NextRouteSpot(PpState const& st, uint8 from)
{
    uint8 start = ROUTE_START - 1;
    if (from >= RING_FIRST && from < RING_FIRST + RING_SPOTS)
        start = from;
    else if (from == PP_SPOT_P3_WAIT)
        start = WAIT_RING_BEFORE;

    for (uint8 step = 1; step <= RING_SPOTS; ++step)
    {
        uint8 const candidate = RING_FIRST + (start - RING_FIRST + step) % RING_SPOTS;
        if (!SpotFouled(st, SpotPos(candidate), SPOT_PICK_MARGIN))
            return candidate;
    }

    return WidestSpot(st, IsWallSpot(from) ? 0 : from, false);
}

uint8 HomeSpot(PpState const& st)
{
    return SpotFouled(st, SpotPos(PP_SPOT_GREEN), SPOT_PICK_MARGIN) ? NearestClearSpot(st, PP_SPOT_GREEN)
                                                                    : PP_SPOT_GREEN;
}

void UpdateOpening(PpState& st, uint32 now)
{
    if (!st.openingEndMs)
    {
        if (st.phase == 1 && st.puddles.empty() && getMSTimeDiff(st.engageMs, now) < OPENING_MAX_MS)
            return;

        st.openingEndMs = now;
    }

    for (auto itr = st.reserve.begin(); itr != st.reserve.end();)
    {
        ObjectGuid const guid = *itr;
        bool const alive = std::any_of(st.puddles.begin(), st.puddles.end(),
                                       [guid](Puddle const& puddle) { return puddle.guid == guid; });
        itr = alive ? std::next(itr) : st.reserve.erase(itr);
    }

    if (getMSTimeDiff(st.openingEndMs, now) <= RESERVE_GRACE_MS)
        for (Puddle const& puddle : st.puddles)
            st.reserve.insert(puddle.guid);
}
}

void UpdateSpot(PpState& st, Creature* boss, uint32 now)
{
    UpdateOpening(st, now);
    uint8 id = st.spot;
    uint8 next = id;
    if (st.phase == 3)
    {
        if (!st.routeStarted)
        {
            st.routeStarted = true;
            st.groupSpot = 0;
            next = SpotFouled(st, SpotPos(PP_SPOT_P3_WAIT), SPOT_PICK_MARGIN) ? NextRouteSpot(st, PP_SPOT_P3_WAIT)
                                                                              : PP_SPOT_P3_WAIT;
        }
        else if (SpotFouled(st, SpotPos(id), 0.0f))
            next = NextRouteSpot(st, id);
    }
    else if (!st.openingEndMs)
        next = PP_SPOT_OPENING;
    else if (getMSTimeDiff(st.openingEndMs, now) <= RESERVE_GRACE_MS || !IsWallSpot(id))
        next = HomeSpot(st);
    else if (SpotFouled(st, SpotPos(id), 0.0f))
        next = NearestClearSpot(st, id);
    else if (id != PP_SPOT_GREEN &&
             !SpotFouled(st, SpotPos(PP_SPOT_GREEN), SPOT_PICK_MARGIN + SPOT_SWITCH_MARGIN))
        next = PP_SPOT_GREEN;

    if (next != id || !id)
    {
        st.spotPos = SpotPos(next);
        st.tankStand = TankStandFor(st.spotPos, next == PP_SPOT_P3_WAIT ? ICC_PP_TABLE : boss->GetPosition(), boss);
    }
    else if (next != PP_SPOT_P3_WAIT && !st.passive && boss->GetExactDist2d(st.spotPos) > RING_REHOLD)
        st.tankStand = TankStandFor(st.spotPos, boss->GetPosition(), boss);

    st.spot = next;
}

void AssignSlots(PpState& st, std::vector<Player*> const& members, uint32 now)
{
    std::vector<Player*> healers;
    std::vector<Player*> casters;
    std::vector<Player*> hunters;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || IsTankPlayer(member) || member->GetGUID() == st.driver.Get() ||
            RiddenAbomination(member))
            continue;

        if (PlayerbotAI::IsHeal(member))
            healers.push_back(member);
        else if (PlayerbotAI::IsRanged(member))
            (member->getClass() == CLASS_HUNTER ? hunters : casters).push_back(member);
    }

    std::sort(healers.begin(), healers.end(), IccGuidLess());
    std::sort(casters.begin(), casters.end(), IccGuidLess());
    std::sort(hunters.begin(), hunters.end(), IccGuidLess());

    std::unordered_set<ObjectGuid> roster;
    for (std::vector<Player*> const* group : {&healers, &casters, &hunters})
        for (Player* member : *group)
            roster.insert(member->GetGUID());

    for (auto itr = st.slot.begin(); itr != st.slot.end();)
        itr = roster.count(itr->first) ? std::next(itr) : st.slot.erase(itr);

    uint8 const need = static_cast<uint8>(std::min<size_t>(healers.size() + casters.size(), GROUP_SLOTS));
    UpdateGroup(st, need, now);

    bool used[SLOT_COUNT + 1] = {};
    bool usable[SLOT_COUNT + 1] = {};
    bool core[SLOT_COUNT + 1] = {};
    uint8 cored = 0;
    for (uint8 id = 1; id <= SLOT_COUNT; ++id)
    {
        usable[id] = SlotUsable(st, st.group.Get(), id, now);
        if (usable[id] && IsGroupSlot(id) && cored < need)
        {
            core[id] = true;
            ++cored;
        }
    }

    std::vector<Player*> unplaced;
    auto const keep = [&](Player* member, bool hunter)
    {
        auto const held = st.slot.find(member->GetGUID());
        uint8 const id = held != st.slot.end() ? held->second : 0;
        bool const fits = id >= 1 && id <= SLOT_COUNT && (hunter ? !IsGroupSlot(id) && usable[id] : core[id]);
        if (fits && !used[id])
            used[id] = true;
        else
            unplaced.push_back(member);
    };
    for (Player* member : hunters)
        keep(member, true);
    for (std::vector<Player*> const* group : {&healers, &casters})
        for (Player* member : *group)
            keep(member, false);

    for (Player* member : unplaced)
    {
        bool const hunter = member->getClass() == CLASS_HUNTER;
        uint8 best = 0;
        float bestScore = 0.0f;
        for (uint8 id = 1; id <= SLOT_COUNT; ++id)
        {
            bool const group = IsGroupSlot(id);
            if (used[id] || !usable[id] || (group && (hunter || !core[id])))
                continue;

            float const score = member->GetExactDist2d(SlotPos(st.spotPos, st.group.Get(), id)) + (group ? 0.0f : 1000.0f);
            if (!best || score < bestScore)
            {
                best = id;
                bestScore = score;
            }
        }

        if (best)
        {
            used[best] = true;
            st.slot[member->GetGUID()] = best;
        }
        else
            st.slot.erase(member->GetGUID());
    }
}

void UpdateRings(PpState& st, Creature* boss)
{
    if (!st.openingEndMs)
    {
        st.rings = true;
        return;
    }

    float const distance = boss->GetExactDist2d(st.spotPos);
    st.arrived = st.arrived || distance <= RING_REHOLD;
    if (!st.arrived)
    {
        st.rings = false;
        return;
    }

    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    bool const dragged = st.passive || (holder && IsDutyBot(holder) && IsTankPlayer(holder));
    float const limit = st.rings.Get() ? RING_RELEASE : RING_REHOLD;
    st.rings = dragged || distance <= limit;
}

void UpdateStand(PpState& st, Player* bot, Creature* boss)
{
    Stand& stand = st.stands[bot->GetGUID()];
    uint8 id = 0;
    Position spot;
    bool const free = bot->IsAlive() && IsDutyBot(bot) && !RiddenAbomination(bot) && !KiteCloud(st, bot) &&
                      !StackDuty(st, bot) && (!IsCarrier(st, bot) || IsTankHolder(bot, st)) &&
                      bot->GetGUID() != st.driver.Get() && !ReceiveFrom(st, bot, boss);
    if (free)
    {
        bool const waiting = st.waiter.Get() == bot->GetGUID();
        if (waiting || IsTankHolder(bot, st))
        {
            if (waiting || !st.passive)
            {
                id = STAND_TANK;
                spot = st.tankStand;
            }
        }
        else if (IsStaying(st, bot))
        {
            id = STAND_STAY;
            spot = StaySpot(bot, boss);
        }
        else if (st.rings.Get())
        {
            auto const held = st.slot.find(bot->GetGUID());
            if (held != st.slot.end())
            {
                id = held->second;
                spot = SlotPos(st.spotPos, st.group.Get(), id);
            }
        }
    }

    if (!id)
    {
        stand.held = false;
        return;
    }

    if (!stand.held || stand.id != id || stand.spot.GetExactDist2d(spot) > 0.5f)
    {
        stand.id = id;
        stand.spot = spot;
        stand.held = true;
        stand.parked = false;
    }

    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= PP_STAND_UNPARK : distance <= PP_STAND_PARK;
}

Stand const* HeldStand(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    if (!st)
        return nullptr;

    auto const itr = st->stands.find(botAI->GetBot()->GetGUID());
    return itr != st->stands.end() && itr->second.held ? &itr->second : nullptr;
}

bool IsPpHoldingStand(PlayerbotAI* botAI) { return HeldStand(botAI) != nullptr; }

bool GetPpStandWalk(PlayerbotAI* botAI, Position& spot)
{
    PpState const* st = LiveState(botAI);
    Stand const* stand = st ? HeldStand(botAI) : nullptr;
    if (!stand || stand->parked)
        return false;

    if (stand->id != STAND_TANK && Covered(HazardsFor(botAI, *st), stand->spot, DODGE_TRIGGER))
        return false;

    spot = stand->spot;
    return true;
}

bool IsPpMovementOwned(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return st && (HeldStand(botAI) || KiteCloud(*st, bot) || StackDuty(*st, bot) || IsPpPlagueCarrier(botAI) ||
                  IsPpPlagueReceiving(botAI) || RiddenAbomination(bot) || bot->GetGUID() == st->driver.Get());
}
}
