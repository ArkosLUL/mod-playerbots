/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingStands.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <tuple>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "LichKingSpirits.h"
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

constexpr Polar HOLDER_SPOT{180.0f, 12.0f};
constexpr Polar OPENING_SPOT{180.0f, 14.0f};
constexpr Polar LATTICE_CUT{90.0f, 17.0f};
constexpr Polar RANGED_ROUND{0.0f, 8.0f};
constexpr float FACE_REACH = 8.0f;
constexpr float FACE_GAP = 2.5f;
constexpr float FETCH_FROM = 8.0f;
constexpr float FETCH_NEAR = 5.0f;
constexpr float TAUNT_REACH = TAUNT_RANGE - 3.0f;
constexpr float REACH_WALK_HELD = 12.0f;
constexpr float LATTICE_SPACING = 6.0f;
constexpr float LATTICE_REACH = 12.0f;
constexpr float LATTICE_PILE_MIN = 12.0f;
constexpr float LATTICE_HOLDER_MAX = 28.0f;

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

std::vector<Position> const& Lattice()
{
    static std::vector<Position> const nodes = []
    {
        Position const round = PolarSpot(RANGED_ROUND);
        Position const pile = PolarSpot(LATTICE_CUT);
        Position const holder = PolarSpot(HOLDER_SPOT);
        std::vector<std::tuple<int, float, float>> found;
        for (int i = -3; i <= 3; ++i)
            for (int j = -3; j <= 3; ++j)
            {
                float const x = round.GetPositionX() + LATTICE_SPACING * (static_cast<float>(i) + 0.5f * j);
                float const y = round.GetPositionY() + LATTICE_SPACING * 0.8660254f * static_cast<float>(j);
                Position const node(x, y, FLOOR_Z);
                float const distance = node.GetExactDist2d(round);
                if (distance <= LATTICE_REACH + 0.01f && node.GetExactDist2d(pile) >= LATTICE_PILE_MIN &&
                    node.GetExactDist2d(holder) <= LATTICE_HOLDER_MAX)
                    found.emplace_back(static_cast<int>(std::lround(distance * 10.0f)), x, y);
            }

        std::sort(found.begin(), found.end());
        std::vector<Position> out;
        for (auto const& node : found)
            out.emplace_back(std::get<1>(node), std::get<2>(node), FLOOR_Z);

        return out;
    }();

    return nodes;
}

Position WinterSlotSpot(WinterSlot const& slot, bool tenNormal, bool standable)
{
    uint8 const column = slot.index / 2;
    float const r = slot.index % 2 ? WINTER_OUTER : WINTER_INNER;
    float const step = WINTER_SPACING / r * 180.0f / static_cast<float>(M_PI);
    float const base = slot.ranged ? (tenNormal ? RANGED_CLUSTER_10N : RANGED_CLUSTER) : 0.0f;
    float const deg = slot.ranged ? base + column * step : base - column * step;
    return PolarSpot({deg, standable ? r : DAMAGED_HOLD});
}

bool AddTankStand(LkState const& st, Player* bot, Position& out)
{
    out = PolarSpot(ADD_TANK_SPOT);
    AddInfo const* held = nullptr;
    for (AddInfo const& add : st.adds)
        if (add.entry == NPC_LK_SHAMBLING_HORROR && add.held && add.victim == bot->GetGUID() &&
            add.pos.GetExactDist2d(out) <= FACE_REACH && (!held || add.guid < held->guid))
            held = &add;

    if (!held || held->pos.GetExactDist2d(LK_CENTER) < FACE_GAP)
        return false;

    Position const facing = Toward(held->pos, LK_CENTER, -FACE_GAP);
    out = Position(facing.GetPositionX(), facing.GetPositionY(), FLOOR_Z);
    return true;
}

AddInfo const* FetchShambling(LkState const& st, LkBotState& bs, Player* bot)
{
    AddInfo const* latched = nullptr;
    AddInfo const* astray = nullptr;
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

bool AddTankReach(LkState const& st, Player* bot, Position& out, AddInfo const*& kept)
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

    Position const spot = Toward(add->pos, out, TAUNT_REACH);
    out = Position(spot.GetPositionX(), spot.GetPositionY(), FLOOR_Z);
    return true;
}

bool StandsOnLattice(Player* member)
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
    bool const live = boss->IsInCombat();
    IccLichKingPhaseId const phase = live ? st.phase : IccLichKingPhaseId::One;
    if (phase == IccLichKingPhaseId::One)
    {
        if (bot->GetGUID() == st.holder)
        {
            kind = live ? StandKind::Holder : StandKind::Opening;
            wanted = PolarSpot(live ? HOLDER_SPOT : OPENING_SPOT);
            note = "holder";
        }
        else if (bot->GetGUID() == st.freeTank || bot->GetGUID() == st.standIn)
        {
            kind = StandKind::AddTank;
            wanted = PolarSpot(ADD_TANK_SPOT);
            note = live && AddTankStand(st, bot, wanted) ? "addtank face" : "addtank";
            faced = live ? TankedShambling(st, bot) : nullptr;
            if (live && bot->GetGUID() == st.freeTank)
            {
                AddInfo const* fetched = FetchShambling(st, bs, bot);
                if (AddTankReach(st, bot, wanted, reach))
                    note = "addtank reach";
                else if (fetched)
                {
                    Position const past = Toward(fetched->pos, LK_CENTER, -FACE_GAP);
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
        else if (StandsOnLattice(bot))
        {
            auto const itr = st.rangedNode.find(bot->GetGUID());
            if (itr != st.rangedNode.end() && itr->second < Lattice().size())
            {
                kind = StandKind::Ranged;
                wanted = Lattice()[itr->second];
                note = "ranged " + std::to_string(itr->second + 1);
            }
        }

        if (!live && kind != StandKind::None)
            note = "opening";

        return;
    }

    if (!IsWinter(phase) || st.quake)
        return;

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

float OffDeg(Position const& at, Position const& a, Position const& b)
{
    float const pi = static_cast<float>(M_PI);
    float const diff = Position::NormalizeOrientation(at.GetAbsoluteAngle(a) - at.GetAbsoluteAngle(b));
    return std::min(diff, 2.0f * pi - diff) * 180.0f / pi;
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

void UpdateCover(LkState const& st, LkBotState& bs, Player* bot, Position& wanted, std::string& note, uint32 now)
{
    auto const itr = st.addHunter.find(bot->GetGUID());
    AddInfo const* add = nullptr;
    if (itr != st.addHunter.end())
        for (AddInfo const& entry : st.adds)
            if (entry.guid == itr->second)
                add = &entry;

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

void AssignRangedNodes(LkState& st, std::vector<Player*> const& members)
{
    std::vector<Player*> ranged;
    std::unordered_set<ObjectGuid> roster;
    for (Player* member : members)
        if (StandsOnLattice(member))
        {
            ranged.push_back(member);
            roster.insert(member->GetGUID());
        }

    for (auto itr = st.rangedNode.begin(); itr != st.rangedNode.end();)
        itr = roster.count(itr->first) ? std::next(itr) : st.rangedNode.erase(itr);

    std::sort(ranged.begin(), ranged.end(), IccGuidLess());
    size_t const count = Lattice().size();
    if (!count)
        return;

    std::vector<uint8> used(count, 0);
    for (auto const& entry : st.rangedNode)
        if (entry.second < count)
            ++used[entry.second];

    for (Player* member : ranged)
    {
        if (st.rangedNode.count(member->GetGUID()))
            continue;

        size_t pick = 0;
        for (size_t node = 1; node < count; ++node)
            if (used[node] < used[pick])
                pick = node;

        ++used[pick];
        st.rangedNode[member->GetGUID()] = static_cast<uint8>(pick);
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
        bs.fetchAdd.Clear();

    if (kind == StandKind::Ranged && boss->IsInCombat())
        UpdateCover(st, bs, bot, wanted, note, now);
    else
    {
        bs.coverValid = false;
        bs.coverAdd.Clear();
    }

    if (kind != bs.stand || (kind != StandKind::None && bs.standWanted.GetExactDist2d(wanted) > RELATCH))
    {
        bs.stand = kind;
        bs.standWanted = wanted;
        bs.standSpot = wanted;
        bs.standHeld = false;
        bs.standSinceMs = now;
        bs.standResting = false;
        bs.standBlockedMs = 0;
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
    else if (getMSTimeDiff(bs.standSinceMs, now) > STAND_CAP_MS)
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
        return;
    }

    Position const* anchor = reach ? &reach->pos : nullptr;
    Position const* add = faced ? &faced->pos : nullptr;
    if (!bs.standHeld && bs.standSpot.GetExactDist2d(bs.standWanted) > 0.1f && !fouled(bs.standSpot) &&
        (!anchor || bs.standSpot.GetExactDist2d(*anchor) <= within) &&
        (!add || FacesOutward(*add, bs.standSpot, OUTWARD_KEEP_DEG)))
        return;

    if (bs.standBlockedMs && getMSTimeDiff(bs.standBlockedMs, now) < SWEEP_RETRY_MS)
        return;

    Position clear;
    bool const reaches = anchor && SweepAround(st, bot, bs.standWanted, clear, anchor, within, add);
    if (reaches || SweepAround(st, bot, bs.standWanted, clear, nullptr, 0.0f, add))
    {
        bs.standSpot = clear;
        bs.standHeld = false;
        bool const outward = !add || FacesOutward(*add, clear, OUTWARD_PICK_DEG);
        bs.standBlockedMs = (anchor && !reaches) || !outward ? now : 0;
        return;
    }

    bs.standHeld = true;
    bs.standBlockedMs = now;
}
}
