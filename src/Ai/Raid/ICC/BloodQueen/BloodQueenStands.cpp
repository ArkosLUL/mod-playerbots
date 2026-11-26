/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenStands.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <unordered_set>
#include <vector>

#include "BloodQueenMindControl.h"
#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace IccBloodQueen
{
namespace
{
constexpr float HEAL_TAKE = 36.0f;
constexpr float HEAL_KEEP = 38.0f;
constexpr float RANGED_TAKE = 35.5f;
constexpr float RANGED_KEEP = 37.5f;
constexpr float HUNTER_TAKE = 40.0f;
constexpr float HUNTER_KEEP = 42.0f;

constexpr float GROUP_RADIUS = 7.5f;
constexpr float GROUP_DRIFT = 1.5f;
constexpr uint32 STILL_MS = 500;
constexpr float GROUP_MAX_OFFSET = 2.1f;
constexpr float ROOM_RADIUS = 36.0f;
constexpr float MAIN_LEASH = 15.0f;

Position const& NodeSpot(uint8 id) { return ICC_BQL_NODES[id - 1]; }

bool NodeClear(BqlState const& st, uint8 id)
{
    return id >= 1 && id <= BQL_NODE_COUNT && !InShadow(st, NodeSpot(id), SHADOW_CLEAR);
}

bool GroundNodeUsable(BqlState const& st, uint8 id) { return id <= BQL_GROUND_NODES && NodeClear(st, id); }

uint8 Held(RaidObs::ObsGuidMap<uint8> const& map, Player* bot)
{
    auto const itr = map.find(bot->GetGUID());
    return itr != map.end() ? itr->second : 0;
}

bool AirSpread(BqlState const& st) { return st.phase != IccBqlPhase::Ground && !st.whirlDone; }

float DefaultGroupOffset(uint8 index, uint8 count)
{
    float const step = static_cast<float>(M_PI) / (count == 2 ? 4.0f : 3.0f);
    if (count == 1)
        return 0.0f;

    if (count == 2)
        return index == 0 ? step : -step;

    return index == 0 ? 0.0f : index == 1 ? step : -step;
}

float RangedReach(Player* member, bool keep)
{
    bool const hunter = member->getClass() == CLASS_HUNTER;
    return keep ? (hunter ? HUNTER_KEEP : RANGED_KEEP) : (hunter ? HUNTER_TAKE : RANGED_TAKE);
}

Position TankAnchor(BqlState const& st, Player* bot)
{
    Player* main = MainTank(st, bot);
    return main ? main->GetPosition() : ICC_BQL_TANK_SPOT;
}

bool StandParkedOnTankSpot(BqlState const& st, ObjectGuid guid)
{
    auto const itr = st.stands.find(guid);
    return itr != st.stands.end() && itr->second.kind == StandKind::Tank && itr->second.parked;
}

Stand const* HeldStand(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    if (!st)
        return nullptr;

    auto const itr = st->stands.find(botAI->GetBot()->GetGUID());
    return itr != st->stands.end() && itr->second.kind != StandKind::None ? &itr->second : nullptr;
}
}

void UpdateHer(BqlState& st, Creature* queen, uint32 now)
{
    Position const pos = queen->GetPosition();
    if (queen->isMoving() || pos.GetExactDist2d(st.herLast) > 0.3f)
    {
        st.herStillMs = now;
        st.herLast = pos;
    }

    bool const still = getMSTimeDiff(st.herStillMs, now) >= STILL_MS;
    if (still && (!st.herLatched || st.herLatch.GetExactDist2d(pos) > GROUP_DRIFT))
    {
        st.herLatch = pos;
        st.herLatched = true;
        std::fill(std::begin(st.groupOffsetHeld), std::end(st.groupOffsetHeld), false);
    }
}

void UpdateGroupSpots(BqlState& st, Creature* queen, uint8 count)
{
    std::fill(std::begin(st.groupValid), std::end(st.groupValid), false);
    Unit* victim = queen->GetVictim();
    if (st.phase != IccBqlPhase::Ground || !st.herLatched || !victim ||
        st.herLatch.GetExactDist2d(queen->GetPosition()) > GROUP_DRIFT)
        return;

    float const back = std::atan2(st.herLatch.GetPositionY() - victim->GetPositionY(),
                                  st.herLatch.GetPositionX() - victim->GetPositionX());
    float const turn = static_cast<float>(M_PI) / 6.0f;
    for (uint8 g = 0; g < count && g < GROUP_MAX; ++g)
    {
        float const base = DefaultGroupOffset(g, count);
        std::vector<float> offsets;
        if (st.groupOffsetHeld[g])
            offsets.push_back(st.groupOffset[g]);
        for (float k : {0.0f, 1.0f, -1.0f, 2.0f, -2.0f, 3.0f, -3.0f})
            if (std::fabs(base + k * turn) <= GROUP_MAX_OFFSET)
                offsets.push_back(base + k * turn);

        for (float offset : offsets)
        {
            float const x = st.herLatch.GetPositionX() + GROUP_RADIUS * std::cos(back + offset);
            float const y = st.herLatch.GetPositionY() + GROUP_RADIUS * std::sin(back + offset);
            float const z = queen->GetMapHeight(x, y, st.herLatch.GetPositionZ() + 2.0f);
            Position const spot(x, y, z);
            bool clear = z > INVALID_HEIGHT && std::fabs(z - st.herLatch.GetPositionZ()) < 2.5f &&
                         spot.GetExactDist2d(ICC_BQL_ROOM_CENTER) <= ROOM_RADIUS && !InShadow(st, spot, SHADOW_CLEAR);
            for (uint8 other = 0; clear && other < g; ++other)
                clear = !st.groupValid[other] || st.groupSpots[other].GetExactDist2d(spot) >= BQL_NODE_SPACING;

            if (!clear)
                continue;

            st.groupSpots[g] = spot;
            st.groupValid[g] = true;
            st.groupOffset[g] = offset;
            st.groupOffsetHeld[g] = true;
            break;
        }
    }
}

void AssignSlots(BqlState& st, Player* bot, std::vector<Player*> const& members, Creature* queen)
{
    std::vector<Player*> healers;
    std::vector<Player*> ranged;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || IsTankPlayer(member) || RoleOf(st, member) == TankRole::Mirror)
            continue;

        if (PlayerbotAI::IsHeal(member))
            healers.push_back(member);
        else if (PlayerbotAI::IsRanged(member))
            ranged.push_back(member);
    }

    std::sort(healers.begin(), healers.end(), IccGuidLess());
    std::sort(ranged.begin(), ranged.end(), IccGuidLess());

    std::unordered_set<ObjectGuid> roster;
    for (Player* member : healers)
        roster.insert(member->GetGUID());
    for (Player* member : ranged)
        roster.insert(member->GetGUID());

    for (auto itr = st.slot.begin(); itr != st.slot.end();)
        itr = roster.count(itr->first) ? std::next(itr) : st.slot.erase(itr);

    bool const frozen = st.phase != IccBqlPhase::Ground || queen->isMoving();
    Position const tank = TankAnchor(st, bot);
    bool used[BQL_NODE_COUNT + 1] = {};

    auto const place = [&](Player* member, auto&& keeps, auto&& takes)
    {
        uint8 const id = Held(st.slot, member);
        if (GroundNodeUsable(st, id) && !used[id] && (frozen || keeps(NodeSpot(id))))
        {
            used[id] = true;
            return;
        }

        uint8 best = 0;
        float bestDistance = 0.0f;
        for (uint8 node = 1; node <= BQL_GROUND_NODES; ++node)
        {
            if (used[node] || !GroundNodeUsable(st, node) || !takes(NodeSpot(node)))
                continue;

            float const distance = member->GetExactDist2d(NodeSpot(node));
            if (!best || distance < bestDistance)
            {
                best = node;
                bestDistance = distance;
            }
        }

        if (best)
        {
            used[best] = true;
            st.slot[member->GetGUID()] = best;
        }
        else
            st.slot.erase(member->GetGUID());
    };

    for (Player* healer : healers)
        place(
            healer,
            [&](Position const& node)
            { return node.GetExactDist2d(tank) <= HEAL_KEEP && node.GetExactDist2d(queen) <= HEAL_KEEP; },
            [&](Position const& node)
            { return node.GetExactDist2d(tank) <= HEAL_TAKE && node.GetExactDist2d(queen) <= HEAL_TAKE; });

    for (Player* member : ranged)
        place(
            member, [&](Position const& node) { return node.GetExactDist2d(queen) <= RangedReach(member, true); },
            [&](Position const& node) { return node.GetExactDist2d(queen) <= RangedReach(member, false); });
}

uint8 AssignGroups(BqlState& st, std::vector<Player*> const& members)
{
    std::vector<Player*> melee;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || PlayerbotAI::IsHeal(member) || PlayerbotAI::IsRanged(member))
            continue;

        TankRole const role = RoleOf(st, member);
        if (role == TankRole::Main || role == TankRole::Mirror)
            continue;

        melee.push_back(member);
    }

    std::sort(melee.begin(), melee.end(), IccGuidLess());
    std::unordered_set<ObjectGuid> roster;
    for (Player* member : melee)
        roster.insert(member->GetGUID());

    for (auto itr = st.group.begin(); itr != st.group.end();)
        itr = roster.count(itr->first) ? std::next(itr) : st.group.erase(itr);

    uint8 const count = static_cast<uint8>(std::min<size_t>(GROUP_MAX, melee.size()));
    std::vector<size_t> const sizes = IccBalancedGroupSizes(melee.size(), count);
    for (size_t i = 0; i < melee.size(); ++i)
        st.group[melee[i]->GetGUID()] = static_cast<uint8>(IccAssignedBucketIndex(i, sizes) + 1);

    return count;
}

void AssignAirSlots(BqlState& st, std::vector<Player*> const& members)
{
    if (!AirSpread(st))
    {
        std::vector<ObjectGuid> held;
        for (auto const& entry : st.airslot)
            held.push_back(entry.first);

        for (ObjectGuid const& guid : held)
            st.airslot.erase(guid);

        return;
    }

    bool used[BQL_NODE_COUNT + 1] = {};
    for (auto const& entry : st.slot)
        if (entry.second >= 1 && entry.second <= BQL_NODE_COUNT)
            used[entry.second] = true;

    std::vector<Player*> wanted;
    for (Player* member : members)
        if (IsDutyBot(member) && RoleOf(st, member) != TankRole::Main && !st.slot.count(member->GetGUID()))
            wanted.push_back(member);

    std::sort(wanted.begin(), wanted.end(), IccGuidLess());
    std::unordered_set<ObjectGuid> roster;
    for (Player* member : wanted)
        roster.insert(member->GetGUID());

    for (auto itr = st.airslot.begin(); itr != st.airslot.end();)
        itr = roster.count(itr->first) ? std::next(itr) : st.airslot.erase(itr);

    for (Player* member : wanted)
    {
        uint8 const id = Held(st.airslot, member);
        if (NodeClear(st, id) && !used[id])
        {
            used[id] = true;
            continue;
        }

        uint8 best = 0;
        float bestDistance = 0.0f;
        for (uint8 node = 1; node <= BQL_NODE_COUNT; ++node)
        {
            if (used[node] || !NodeClear(st, node))
                continue;

            float const distance = member->GetExactDist2d(NodeSpot(node));
            if (!best || distance < bestDistance)
            {
                best = node;
                bestDistance = distance;
            }
        }

        if (best)
        {
            used[best] = true;
            st.airslot[member->GetGUID()] = best;
        }
        else
            st.airslot.erase(member->GetGUID());
    }
}

void UpdateStand(BqlState& st, Player* bot, Creature* queen)
{
    Stand& stand = st.stands[bot->GetGUID()];
    StandKind kind = StandKind::None;
    Position spot;
    float respot = 0.5f;
    if (!OnSideDuty(bot) && !KillTarget(st, bot))
    {
        TankRole const role = RoleOf(st, bot);
        uint8 const ground = Held(st.slot, bot);
        uint8 const air = Held(st.airslot, bot);
        uint8 const group = Held(st.group, bot);
        Unit* victim = queen->GetVictim();
        if (role == TankRole::Main)
        {
            if (st.phase != IccBqlPhase::Ground || !victim || victim == bot ||
                queen->GetExactDist2d(ICC_BQL_TANK_SPOT) <= MAIN_LEASH)
            {
                kind = StandKind::Tank;
                spot = ICC_BQL_TANK_SPOT;
            }
        }
        else if (air && AirSpread(st))
        {
            kind = StandKind::Air;
            spot = NodeSpot(air);
        }
        else if (role == TankRole::Mirror)
        {
            Player* main = MainTank(st, bot);
            if (main && main != bot)
            {
                kind = StandKind::Mirror;
                spot = StandParkedOnTankSpot(st, main->GetGUID())
                           ? Position(ICC_BQL_TANK_SPOT.GetPositionX(),
                                      ICC_BQL_TANK_SPOT.GetPositionY() + BQL_MIRROR_OFFSET,
                                      ICC_BQL_TANK_SPOT.GetPositionZ())
                           : main->GetPosition();
                respot = 1.5f;
            }
        }
        else if (ground)
        {
            kind = StandKind::Node;
            spot = NodeSpot(ground);
        }
        else if (group && group <= GROUP_MAX && st.groupValid[group - 1])
        {
            kind = StandKind::Group;
            spot = st.groupSpots[group - 1];
        }
    }

    if (kind != StandKind::None && InShadow(st, spot, SHADOW_CLEAR))
        kind = StandKind::None;

    if (kind == StandKind::None)
    {
        stand.kind = StandKind::None;
        return;
    }

    if (stand.kind != kind || stand.spot.GetExactDist2d(spot) > respot)
    {
        stand.kind = kind;
        stand.spot = spot;
        stand.parked = false;
    }

    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= BQL_STAND_UNPARK : distance <= BQL_STAND_PARK;
}

bool IsBqlHoldingStand(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand &&
           (stand->kind == StandKind::Node || stand->kind == StandKind::Air || stand->kind == StandKind::Group);
}

bool IsBqlHoldingTankStand(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && (stand->kind == StandKind::Tank || stand->kind == StandKind::Mirror);
}

bool GetBqlStandWalk(PlayerbotAI* botAI, Position& spot)
{
    Stand const* stand = HeldStand(botAI);
    if (!stand || stand->parked)
        return false;

    spot = stand->spot;
    return true;
}

bool IsBqlMovementOwned(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return false;

    return HeldStand(botAI) || OnSideDuty(bot) || InShadow(*st, bot->GetPosition(), SHADOW_TRIGGER);
}
}
