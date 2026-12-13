/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenStands.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "BloodQueenBites.h"
#include "BloodQueenFear.h"
#include "BloodQueenMindControl.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "ShamanTriggers.h"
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
constexpr float GROUP_STEP = static_cast<float>(M_PI) / 3.0f;
constexpr float GROUP_PAIR_OFFSET = static_cast<float>(M_PI) / 4.0f;
constexpr float GROUP_MAX_OFFSET = 2.1f;
constexpr float GROUP_SPACING = BQL_NODE_SPACING - 0.01f;
static_assert(GROUP_SPACING < GROUP_RADIUS,
              "groups 60 degrees apart sit GROUP_RADIUS apart, and float rounding fails a test at exactly that");
constexpr float ROOM_RADIUS = 36.0f;
constexpr float HUNTER_BEHIND = 17.0f;
constexpr float VAMPIRE_TANK_CLEAR = 12.5f;
constexpr float MAIN_LEASH = 15.0f;
constexpr float MIRROR_RUSH_FROM = 15.0f;
constexpr float TANK_SHADOW_REACH = SHADOW_TRIGGER + BQL_STAND_PARK;
constexpr float TANK_SHIFTS[] = {2.0f, -2.0f, 4.0f, -4.0f, 6.0f, -6.0f};
constexpr float TANK_SHIFT_RISE = 0.5f;

constexpr float TREMOR_KEEP = 22.5f;
constexpr float TREMOR_TAKE = 21.0f;

Position const& NodeSpot(uint8 id) { return ICC_BQL_NODES[id - 1]; }

bool NodeClear(BqlState const& st, uint8 id)
{
    return id >= 1 && id <= BQL_NODE_COUNT && !InShadow(st, NodeSpot(id), SHADOW_CLEAR);
}

bool NearGroupSpot(BqlState const& st, Position const& spot)
{
    for (uint8 g = 0; g < GROUP_MAX; ++g)
        if (st.groupValid[g] && st.groupSpots[g].GetExactDist2d(spot) < GROUP_SPACING)
            return true;

    return false;
}

bool GroundNodeUsable(BqlState const& st, uint8 id)
{
    return id <= BQL_GROUND_NODES && NodeClear(st, id) && !NearGroupSpot(st, NodeSpot(id));
}

bool WalkOpen(BqlState const& st, Player* member, uint8 id)
{
    Position const from = member->GetPosition();
    Position const& to = NodeSpot(id);
    return std::none_of(st.shadows.begin(), st.shadows.end(),
                        [&](Position const& shadow)
                        {
                            return shadow.GetExactDist2d(from) >= SHADOW_TRIGGER &&
                                   shadow.GetExactDist2d(to) >= SHADOW_TRIGGER &&
                                   EncounterHelpers::SegmentCrossesCircle(from, to, {shadow, SHADOW_TRIGGER});
                        });
}

uint8 Held(RaidObs::ObsGuidMap<uint8> const& map, ObjectGuid guid)
{
    auto const itr = map.find(guid);
    return itr != map.end() ? itr->second : 0;
}

uint8 Held(RaidObs::ObsGuidMap<uint8> const& map, Player* bot) { return Held(map, bot->GetGUID()); }

bool TremorWindow(BqlState const& st, uint32 now)
{
    return st.phase == IccBqlPhase::Ground ? FearLeadOpen(st, now) : IsAirSpread(st);
}

bool TremorCovers(BqlState const& st, Player* member)
{
    TankRole const role = RoleOf(st, member);
    return role != TankRole::Main && role != TankRole::Mirror && !OnSideDuty(member);
}

Position PlannedSpot(BqlState const& st, Player* member)
{
    auto const itr = st.stands.find(member->GetGUID());
    return itr != st.stands.end() && itr->second.kind != StandKind::None ? itr->second.spot : member->GetPosition();
}

Position const* TremorSpotOf(BqlState const& st, Player* member)
{
    auto const itr = st.tremorParty.find(member->GetGUID());
    uint8 const node = itr != st.tremorParty.end() ? Held(st.tremor, itr->second) : 0;
    return node ? &NodeSpot(node) : nullptr;
}

bool OthersHold(RaidObs::ObsGuidMap<uint8> const& map, uint8 node, Player* member)
{
    return std::any_of(map.begin(), map.end(), [&](auto const& entry)
                       { return entry.second == node && entry.first != member->GetGUID(); });
}

bool OthersTremorNode(BqlState const& st, uint8 node, Player* member) { return OthersHold(st.tremor, node, member); }

uint8 PickTremorNode(BqlState const& st, Player* shaman, std::vector<Position> const& spots, bool const* used, uint8 own)
{
    uint8 best = 0;
    bool bestCovers = false;
    float bestWorst = 0.0f;
    float bestWalk = 0.0f;
    for (uint8 node = 1; node <= BQL_NODE_COUNT; ++node)
    {
        if ((used[node] && node != own) || !NodeClear(st, node))
            continue;

        float worst = 0.0f;
        for (Position const& spot : spots)
            worst = std::max(worst, NodeSpot(node).GetExactDist2d(spot));

        float const walk = shaman->GetExactDist2d(NodeSpot(node));
        bool const covers = worst <= TREMOR_KEEP;
        bool const better = covers != bestCovers ? covers
                            : covers             ? walk < bestWalk
                                                 : worst < bestWorst || (worst == bestWorst && walk < bestWalk);
        if (!best || better)
        {
            best = node;
            bestCovers = covers;
            bestWorst = worst;
            bestWalk = walk;
        }
    }

    return best;
}

float DefaultGroupOffset(uint8 index, uint8 count)
{
    if (count == 2)
        return index == 0 ? GROUP_PAIR_OFFSET : -GROUP_PAIR_OFFSET;

    float const side = GROUP_STEP * static_cast<float>((index + 1) / 2);
    return index % 2 ? side : -side;
}

bool SpotOffHer(BqlState const& st, Creature* queen, float angle, float radius, Position& spot)
{
    float const x = st.herLatch.GetPositionX() + radius * std::cos(angle);
    float const y = st.herLatch.GetPositionY() + radius * std::sin(angle);
    float const z = queen->GetMapHeight(x, y, st.herLatch.GetPositionZ() + 2.0f);
    spot.Relocate(x, y, z);
    return z > INVALID_HEIGHT && std::fabs(z - st.herLatch.GetPositionZ()) < 2.5f &&
           spot.GetExactDist2d(ICC_BQL_ROOM_CENTER) <= ROOM_RADIUS && !InShadow(st, spot, SHADOW_CLEAR);
}

float VampireBehind(Position const& latch, float angle, float behind)
{
    float const dx = latch.GetPositionX() - ICC_BQL_TANK_SPOT.GetPositionX();
    float const dy = latch.GetPositionY() - ICC_BQL_TANK_SPOT.GetPositionY();
    float const along = dx * std::cos(angle) + dy * std::sin(angle);
    float const room = along * along - (dx * dx + dy * dy) + VAMPIRE_TANK_CLEAR * VAMPIRE_TANK_CLEAR;
    if (room <= 0.0f)
        return behind;

    return std::max(behind, -along + std::sqrt(room));
}

bool TankSpotClear(BqlState const& st, Position const& spot)
{
    Position const mirror(spot.GetPositionX(), spot.GetPositionY() + BQL_MIRROR_OFFSET, spot.GetPositionZ());
    return !InShadow(st, spot, TANK_SHADOW_REACH) && !InShadow(st, mirror, TANK_SHADOW_REACH);
}

bool TankStandSpot(BqlState const& st, Creature* queen, Position& spot, bool& shifted)
{
    shifted = false;
    spot = ICC_BQL_TANK_SPOT;
    if (TankSpotClear(st, spot))
        return true;

    float const ground = ICC_BQL_TANK_SPOT.GetPositionZ();
    for (float shift : TANK_SHIFTS)
    {
        float const x = ICC_BQL_TANK_SPOT.GetPositionX();
        float const y = ICC_BQL_TANK_SPOT.GetPositionY() + shift;
        float const z = queen->GetMapHeight(x, y, ground + 2.0f);
        Position const candidate(x, y, z);
        if (z > INVALID_HEIGHT && std::fabs(z - ground) < TANK_SHIFT_RISE && TankSpotClear(st, candidate))
        {
            spot = candidate;
            shifted = true;
            return true;
        }
    }

    return false;
}

Position const* GroupSpotFor(BqlState const& st, uint8 group, Player* bot)
{
    if (st.groupValid[group - 1])
        return &st.groupSpots[group - 1];

    Position const* nearest = nullptr;
    for (uint8 g = 0; g < GROUP_MAX; ++g)
        if (st.groupValid[g] && (!nearest || bot->GetExactDist2d(st.groupSpots[g]) < bot->GetExactDist2d(*nearest)))
            nearest = &st.groupSpots[g];

    return nearest;
}

float RangedReach(Player* member, bool keep)
{
    bool const hunter = member->getClass() == CLASS_HUNTER;
    return keep ? (hunter ? HUNTER_KEEP : RANGED_KEEP) : (hunter ? HUNTER_TAKE : RANGED_TAKE);
}

Stand const* TankStandOf(BqlState const& st, ObjectGuid guid)
{
    auto const itr = st.stands.find(guid);
    return itr != st.stands.end() && itr->second.kind == StandKind::Tank ? &itr->second : nullptr;
}

Position TankAnchor(BqlState const& st, Player* bot)
{
    Player* main = MainTank(st, bot);
    if (!main)
        return ICC_BQL_TANK_SPOT;

    Stand const* held = TankStandOf(st, main->GetGUID());
    return held ? held->spot : main->GetPosition();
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
    Player* planned = st.vampireSeen || st.firstVampire.empty()
                          ? nullptr
                          : ObjectAccessor::GetPlayer(*queen, *st.firstVampire.begin());
    if (!planned || planned->GetGUID() != st.vampireSpotFor || st.phase != IccBqlPhase::Ground || !st.herLatched)
        st.vampireSpotValid = false;

    Unit* victim = queen->GetVictim();
    if (st.phase != IccBqlPhase::Ground || !st.herLatched || !victim ||
        st.herLatch.GetExactDist2d(queen->GetPosition()) > GROUP_DRIFT)
        return;

    float const back = std::atan2(st.herLatch.GetPositionY() - victim->GetPositionY(),
                                  st.herLatch.GetPositionX() - victim->GetPositionX());
    if (planned)
    {
        float const centre = std::atan2(ICC_BQL_ROOM_CENTER.GetPositionY() - st.herLatch.GetPositionY(),
                                        ICC_BQL_ROOM_CENTER.GetPositionX() - st.herLatch.GetPositionX());
        float const behind = planned->getClass() == CLASS_HUNTER ? HUNTER_BEHIND : GROUP_RADIUS;
        st.vampireSpotValid =
            SpotOffHer(st, queen, centre, VampireBehind(st.herLatch, centre, behind), st.vampireSpot);
        st.vampireSpotFor = planned->GetGUID();
    }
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
            Position spot;
            bool clear = SpotOffHer(st, queen, back + offset, GROUP_RADIUS, spot);
            for (uint8 other = 0; clear && other < g; ++other)
                clear = !st.groupValid[other] || st.groupSpots[other].GetExactDist2d(spot) >= GROUP_SPACING;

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
        bool const holdable = GroundNodeUsable(st, id) && !used[id] && (frozen || keeps(NodeSpot(id)));
        if (holdable && WalkOpen(st, member, id))
        {
            used[id] = true;
            return;
        }

        uint8 best = 0;
        bool bestOpen = false;
        float bestDistance = 0.0f;
        for (uint8 node = 1; node <= BQL_GROUND_NODES; ++node)
        {
            if (used[node] || !GroundNodeUsable(st, node) || !takes(NodeSpot(node)) || OthersTremorNode(st, node, member))
                continue;

            if (holdable && (OthersHold(st.slot, node, member) || OthersHold(st.airslot, node, member)))
                continue;

            bool const open = WalkOpen(st, member, node);
            float const distance = member->GetExactDist2d(NodeSpot(node));
            if (!best || (open != bestOpen ? open : distance < bestDistance))
            {
                best = node;
                bestOpen = open;
                bestDistance = distance;
            }
        }

        if (holdable && !bestOpen)
            best = id;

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

void AssignTremor(BqlState& st, std::vector<Player*> const& members, uint32 now)
{
    bool const open = TremorWindow(st, now);
    std::vector<Player*> shamans;
    for (Player* member : members)
        if (open && IsDutyBot(member) && member->getClass() == CLASS_SHAMAN &&
            member->HasSpell(SPELL_TREMOR_TOTEM_RANK_1) && (st.tremor.count(member->GetGUID()) || !OnSideDuty(member)))
            shamans.push_back(member);

    std::sort(shamans.begin(), shamans.end(), IccGuidLess());
    std::unordered_set<ObjectGuid> roster;
    for (Player* shaman : shamans)
        roster.insert(shaman->GetGUID());

    std::vector<ObjectGuid> gone;
    for (auto const& entry : st.tremor)
        if (!roster.count(entry.first))
            gone.push_back(entry.first);

    for (ObjectGuid const& guid : gone)
        st.tremor.erase(guid);

    bool used[BQL_NODE_COUNT + 1] = {};
    for (auto const& entry : st.slot)
        if (entry.second >= 1 && entry.second <= BQL_NODE_COUNT)
            used[entry.second] = true;

    std::unordered_map<ObjectGuid, ObjectGuid> party;
    for (Player* shaman : shamans)
    {
        std::vector<Position> spots;
        for (Player* member : members)
        {
            if (member == shaman || !shaman->IsInSameGroupWith(member) || !TremorCovers(st, member))
                continue;

            party[member->GetGUID()] = shaman->GetGUID();
            spots.push_back(PlannedSpot(st, member));
        }

        uint8 const own = Held(st.slot, shaman);
        uint8 const held = Held(st.tremor, shaman);
        if (held && (HasFreshTremor(shaman) || (NodeClear(st, held) && (!used[held] || held == own))))
        {
            used[held] = true;
            continue;
        }

        if (uint8 const node = PickTremorNode(st, shaman, spots, used, own))
        {
            used[node] = true;
            st.tremor[shaman->GetGUID()] = node;
        }
        else
            st.tremor.erase(shaman->GetGUID());
    }

    std::vector<ObjectGuid> left;
    for (auto const& entry : st.tremorParty)
        if (!party.count(entry.first))
            left.push_back(entry.first);

    for (ObjectGuid const& guid : left)
        st.tremorParty.erase(guid);

    for (auto const& [member, shaman] : party)
        st.tremorParty[member] = shaman;
}

void AssignAirSlots(BqlState& st, std::vector<Player*> const& members)
{
    if (!IsAirSpread(st))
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

    for (auto const& entry : st.tremor)
        used[entry.second] = true;

    auto const outOfReach = [&](Player* member)
    {
        Position const* reach = TremorSpotOf(st, member);
        uint8 const ground = Held(st.slot, member);
        return reach && ground && NodeSpot(ground).GetExactDist2d(*reach) > TREMOR_KEEP;
    };

    std::vector<Player*> wanted;
    for (Player* member : members)
    {
        ObjectGuid const guid = member->GetGUID();
        if (IsDutyBot(member) && RoleOf(st, member) != TankRole::Main && !st.tremor.count(guid) &&
            (!st.slot.count(guid) || st.airslot.count(guid) || outOfReach(member)))
            wanted.push_back(member);
    }

    std::sort(wanted.begin(), wanted.end(), IccGuidLess());
    std::unordered_set<ObjectGuid> roster;
    for (Player* member : wanted)
        roster.insert(member->GetGUID());

    for (auto itr = st.airslot.begin(); itr != st.airslot.end();)
        itr = roster.count(itr->first) ? std::next(itr) : st.airslot.erase(itr);

    for (Player* member : wanted)
    {
        Position const* reach = TremorSpotOf(st, member);
        bool const ground = st.slot.count(member->GetGUID());
        auto const inReach = [reach](uint8 node, float range)
        { return !reach || NodeSpot(node).GetExactDist2d(*reach) <= range; };

        uint8 const id = Held(st.airslot, member);
        bool const holdable = NodeClear(st, id) && !used[id] && inReach(id, TREMOR_KEEP);
        if (holdable && WalkOpen(st, member, id))
        {
            used[id] = true;
            continue;
        }

        uint8 best = 0;
        bool bestCovered = false;
        bool bestOpen = false;
        float bestDistance = 0.0f;
        for (uint8 node = 1; node <= BQL_NODE_COUNT; ++node)
        {
            if (used[node] || !NodeClear(st, node) || (holdable && OthersHold(st.airslot, node, member)))
                continue;

            bool const covered = inReach(node, TREMOR_TAKE);
            if (ground && !covered)
                continue;

            bool const open = WalkOpen(st, member, node);
            float const distance = member->GetExactDist2d(NodeSpot(node));
            if (!best || (covered != bestCovered ? covered : (open != bestOpen ? open : distance < bestDistance)))
            {
                best = node;
                bestCovered = covered;
                bestOpen = open;
                bestDistance = distance;
            }
        }

        if (holdable && !(bestOpen && bestCovered))
            best = id;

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
    char const* groupSpot = "none";
    char const* tankSpot = "none";
    bool shadowChecked = false;
    TankRole const role = RoleOf(st, bot);
    if (!OnSideDuty(bot) && !KillTarget(st, bot))
    {
        uint8 const ground = Held(st.slot, bot);
        uint8 const air = Held(st.airslot, bot);
        uint8 const group = Held(st.group, bot);
        uint8 const tremor = Held(st.tremor, bot);
        Unit* victim = queen->GetVictim();
        if (role == TankRole::Main)
        {
            bool shifted = false;
            if (st.phase != IccBqlPhase::Ground || !victim || victim == bot ||
                queen->GetExactDist2d(ICC_BQL_TANK_SPOT) <= MAIN_LEASH)
            {
                tankSpot = "fouled";
                if (TankStandSpot(st, queen, spot, shifted))
                {
                    kind = StandKind::Tank;
                    shadowChecked = true;
                    tankSpot = shifted ? "shift" : "spot";
                }
            }
        }
        else if (tremor)
        {
            kind = StandKind::Tremor;
            spot = NodeSpot(tremor);
        }
        else if (air && IsAirSpread(st))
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
                Stand const* held = TankStandOf(st, main->GetGUID());
                shadowChecked = held != nullptr;
                spot = held ? Position(held->spot.GetPositionX(), held->spot.GetPositionY() + BQL_MIRROR_OFFSET,
                                       held->spot.GetPositionZ())
                            : main->GetPosition();
                respot = 1.5f;
            }
        }
        else if (st.vampireSpotValid && st.firstVampire.count(bot->GetGUID()))
        {
            kind = StandKind::Group;
            spot = st.vampireSpot;
        }
        else if (ground)
        {
            kind = StandKind::Node;
            spot = NodeSpot(ground);
        }
        else if (Position const* home = group && group <= GROUP_MAX ? GroupSpotFor(st, group, bot) : nullptr)
        {
            kind = StandKind::Group;
            spot = *home;
            groupSpot = st.groupValid[group - 1] ? "own" : "shared";
        }
    }

    if (kind != StandKind::None && !shadowChecked && InShadow(st, spot, SHADOW_CLEAR))
        kind = StandKind::None;

    stand.waits = kind != StandKind::None && IsBiteTargetWaiting(st, bot, stand.waits);
    if (IsDutyBot(bot))
    {
        NoteDerived(bot, "bql.bitewait", stand.waits ? "1" : "0");
        if (Held(st.group, bot))
            NoteDerived(bot, "bql.groupspot", kind == StandKind::Group ? groupSpot : "none");
        if (role == TankRole::Main)
            NoteDerived(bot, "bql.tankstand", tankSpot);
    }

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
    return stand && (stand->kind == StandKind::Node || stand->kind == StandKind::Air ||
                     stand->kind == StandKind::Group || stand->kind == StandKind::Tremor);
}

bool IsBqlHoldingTankStand(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && (stand->kind == StandKind::Tank || stand->kind == StandKind::Mirror);
}

bool IsBqlMirrorRush(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    Stand const* stand = HeldStand(botAI);
    Player* bot = botAI->GetBot();
    Player* main = st ? MainTank(*st, bot) : nullptr;
    return st && st->mirrorLinked && stand && stand->kind == StandKind::Mirror && main && main != bot &&
           bot->GetExactDist2d(stand->spot) > MIRROR_RUSH_FROM && bot->GetExactDist2d(main) > MIRROR_RUSH_FROM;
}

bool GetBqlStandWalk(PlayerbotAI* botAI, Position& spot)
{
    Stand const* stand = HeldStand(botAI);
    if (!stand || stand->parked || stand->waits)
        return false;

    spot = stand->spot;
    return true;
}

bool IsBqlStandPaused(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && stand->waits;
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
