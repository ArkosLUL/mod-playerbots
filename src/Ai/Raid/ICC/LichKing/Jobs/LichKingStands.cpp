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
#include "LichKingRound.h"
#include "LichKingSight.h"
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
constexpr float FACE_GAP = 2.5f;
constexpr float FACE_STAND = 4.0f;
constexpr float FACE_TURN_DEG = 15.0f;
constexpr float FACE_SLACK = 2.0f;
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
constexpr float SPREAD_RADIUS = 2.5f;

constexpr float COVER_REACH = 30.0f;
constexpr float COVER_MIN = 12.0f;
constexpr float COVER_SEAT_SLACK = 2.0f;
constexpr float COVER_LEASH = 15.0f;
constexpr float COVER_RANGES[] = {16.0f, 20.0f, 24.0f, 27.0f};
constexpr float COVER_OFFSETS_DEG[] = {0.0f, 15.0f, -15.0f, 30.0f, -30.0f, 45.0f, -45.0f, 60.0f, -60.0f};
constexpr float COVER_CONE_REACH = 22.0f;
constexpr float COVER_CONE_DEG = 70.0f;
constexpr float COVER_BOUNDARY = 3.5f;

constexpr float WINTER_INNER = 51.0f;
constexpr float WINTER_OUTER = 57.0f;
constexpr float WINTER_SPACING = 6.0f;
constexpr float RANGED_CLUSTER_10N = 20.5f;
constexpr float RANGED_CLUSTER = 60.0f;
constexpr float RANGED_MIN_DEG = 206.0f;
constexpr size_t SPHERE_GUARDS = 4;
constexpr size_t EAST_GUARDS_FROM = 4;
constexpr float SEAT_FIRST = 33.0f;
constexpr uint8 SHOOTER_SEATS = 6;
constexpr uint8 GUARD_SEATS = 2;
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

bool TakesSeat(LkState const& st, WinterSlot const& slot)
{
    return st.phase == IccLichKingPhaseId::Winter1 && st.winterSeatsOpen && slot.seat != NO_WINTER_SEAT;
}

Position WinterSlotSpot(LkState const& st, WinterSlot const& slot)
{
    if (TakesSeat(st, slot))
    {
        float const r = slot.seat % 2 ? WINTER_OUTER : WINTER_INNER;
        float const step = WINTER_SPACING / r * 180.0f / static_cast<float>(M_PI);
        return PolarSpot({WinterDeg(st, SEAT_FIRST + slot.seat / 2 * step), st.ringStandable ? r : SPUR_HOLD});
    }

    int column = slot.index / 2;
    float const r = slot.index % 2 ? WINTER_OUTER : WINTER_INNER;
    float const step = WINTER_SPACING / r * 180.0f / static_cast<float>(M_PI);
    float const base = slot.ranged ? (st.tenNormal ? RANGED_CLUSTER_10N : RANGED_CLUSTER) : 0.0f;
    if (slot.ranged && st.phase == IccLichKingPhaseId::Winter1)
    {
        int const last = static_cast<int>((WinterDeg(st, base) - RANGED_MIN_DEG) / step);
        column = column <= last ? column : last - column;
    }

    float const deg = slot.ranged ? base + column * step : base - column * step;
    return PolarSpot({WinterDeg(st, deg), st.ringStandable ? r : SPUR_HOLD});
}

bool AddTankStand(LkState const& st, Player* bot, bool facing, Position& out)
{
    Position const& place = PlaceOf(st, RingLine::Inner).at;
    out = AwayFrom(st, place, FACE_STAND);
    std::vector<Position> held;
    float sumX = 0.0f;
    float sumY = 0.0f;
    for (AddInfo const& add : st.adds)
    {
        if (add.entry != NPC_LK_SHAMBLING_HORROR || !add.held || add.victim != bot->GetGUID() ||
            !AtPile(st, add.pos, facing ? FACE_SLACK : 0.0f))
            continue;

        sumX += add.pos.GetPositionX();
        sumY += add.pos.GetPositionY();
        held.push_back(add.pos);
    }

    if (held.empty())
        return false;

    float const count = static_cast<float>(held.size());
    Position const centroid(sumX / count, sumY / count, FLOOR_Z);
    float lead = 0.0f;
    for (Position const& pos : held)
        lead = std::max(lead, (pos.GetPositionX() - centroid.GetPositionX()) * std::cos(st.away) +
                                  (pos.GetPositionY() - centroid.GetPositionY()) * std::sin(st.away));

    Position const face = AwayFrom(st, centroid, lead + FACE_STAND);
    if (!FloorAccepts(bot, face.GetPositionX(), face.GetPositionY(), FloorContextOf(bot)))
        return false;

    out = face;
    return true;
}

AddInfo const* FetchShambling(LkState const& st, LkBotState& bs, Player* bot)
{
    AddInfo const* latched = nullptr;
    AddInfo const* astray = nullptr;
    bool holding = false;
    for (AddInfo const& add : st.adds)
    {
        if (add.entry != NPC_LK_SHAMBLING_HORROR || !add.emerged || add.victim != bot->GetGUID())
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
                                       { return FacesAway(st, at, spot, FACE_PICK_DEG); });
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
    if (!melee(bot) || !IsEngaging(st, boss))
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
            RingPlace const& place = PlaceOf(st, RingLine::Outer);
            note = "holder " + std::to_string(place.stop) + (place.slid ? " slid" : "");
        }
        else if (bot->GetGUID() == st.freeTank)
        {
            kind = StandKind::AddTank;
            note = AddTankStand(st, bot, bs.standNote == FACE_NOTE, wanted) ? FACE_NOTE : "addtank";
            faced = live ? TankedShambling(st, bot) : nullptr;
            auto const pickup = live ? st.pickups.find(bot->GetGUID()) : st.pickups.end();
            if (pickup != st.pickups.end() && pickup->second.walk)
            {
                wanted = pickup->second.spot;
                note = PICKUP_NOTE;
            }
            else if (live)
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
                                              ? Toward(fetched->pos, PlaceOf(st, RingLine::Inner).at, FACE_GAP)
                                              : AwayFrom(st, fetched->pos, FACE_GAP);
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
        else if (!live && CircleSpot(st, bot, wanted))
        {
            kind = StandKind::Opening;
            note = "circle";
            return;
        }
        else if (CampSpot(st, bs, bot, boss, wanted, note))
            kind = StandKind::Ranged;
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
    wanted = WinterSlotSpot(st, itr->second);
    WinterSlot const& slot = itr->second;
    bool const seated = TakesSeat(st, slot);
    char const* cluster = slot.guard ? "guard " : seated ? "seat " : slot.ranged ? "ranged " : "tank ";
    note = std::string("winter ") + cluster + std::to_string((seated ? slot.seat : slot.index) + 1);
}

bool InShamblingCone(Player* bot, AddInfo const& add, Position const& spot)
{
    float const apart = add.pos.GetExactDist2d(spot);
    if (apart < COVER_BOUNDARY)
        return true;

    Unit* victim = add.victim && apart < COVER_CONE_REACH ? ObjectAccessor::GetUnit(*bot, add.victim) : nullptr;
    return victim && OffDeg(add.pos, spot, victim->GetPosition()) < COVER_CONE_DEG;
}

bool CoverHolds(LkState const& st, Player* bot, AddInfo const& add, Position const& spot, float nearest = COVER_MIN)
{
    float const apart = spot.GetExactDist2d(add.pos);
    if (apart > COVER_REACH || apart < nearest || NearestTrap(st, spot) < TRAP_CLEAR + PARK)
        return false;

    for (AddInfo const& other : st.adds)
        if (other.entry == NPC_LK_SHAMBLING_HORROR && InShamblingCone(bot, other, spot))
            return false;

    return true;
}

bool PickCover(LkState const& st, Player* bot, AddInfo const& add, Position const& seat, Position& out)
{
    FloorContext const ctx = FloorContextOf(bot);
    Creature* boss = BossUnit(bot);
    Position const from = bot->GetPosition();
    Position const& at = add.pos;
    float const base = at.GetAbsoluteAngle(seat);
    float const pi = static_cast<float>(M_PI);
    bool found = false;
    float best = COVER_LEASH;
    for (float const range : COVER_RANGES)
        for (float const offset : COVER_OFFSETS_DEG)
        {
            float const angle = base + offset * pi / 180.0f;
            Position const spot(at.GetPositionX() + range * std::cos(angle), at.GetPositionY() + range * std::sin(angle),
                                FLOOR_Z);
            float const distance = seat.GetExactDist2d(spot);
            if (distance >= best || !FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx) ||
                !CoverHolds(st, bot, add, spot) ||
                (!st.traps.empty() && !SegmentClearOfTraps(st, from, spot)) || !SeesFight(st, bot, spot, boss))
                continue;

            found = true;
            best = distance;
            out = spot;
        }

    return found;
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
    if (add && CoverHolds(st, bot, *add, wanted, bs.coverValid ? COVER_MIN + COVER_SEAT_SLACK : COVER_MIN))
        add = nullptr;

    if (!add || bs.coverAdd != add->guid)
    {
        bs.coverValid = false;
        bs.coverBlockedMs = 0;
        bs.coverAdd = add ? add->guid : ObjectGuid::Empty;
        if (!add)
            return;
    }

    if (bs.coverValid &&
        (bs.coverSpot.GetExactDist2d(wanted) > COVER_LEASH || !CoverHolds(st, bot, *add, bs.coverSpot)))
        bs.coverValid = false;

    if (!bs.coverValid && (!bs.coverBlockedMs || getMSTimeDiff(bs.coverBlockedMs, now) >= SWEEP_RETRY_MS))
    {
        bs.coverValid = PickCover(st, bot, *add, wanted, bs.coverSpot);
        bs.coverBlockedMs = bs.coverValid ? 0 : now;
    }

    if (!bs.coverValid)
        return;

    wanted = bs.coverSpot;
    note = Tag("cover", add->guid);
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
        st.winterSeats = 0;
        st.winterSeatsOpen = false;
    }

    AddInfo const* leftover = HeldLeftover(st);
    st.winterSeatsOpen = st.winterSeatsOpen || (leftover && leftover->entry == NPC_LK_SHAMBLING_HORROR) ||
                         std::none_of(st.adds.begin(), st.adds.end(),
                                      [](AddInfo const& add) { return add.entry == NPC_LK_SHAMBLING_HORROR; });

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

    std::stable_sort(ranged.begin(), ranged.end(), [](Player* a, Player* b)
                     { return a->getClass() == CLASS_HUNTER && b->getClass() != CLASS_HUNTER; });
    size_t const guardCount = std::min(SPHERE_GUARDS, (ranged.size() + 1) / 2);
    std::vector<Player*> const guards(ranged.begin(), ranged.begin() + guardCount);
    std::vector<Player*> east;
    std::vector<Player*> west(guards);
    ranged.erase(ranged.begin(), ranged.begin() + guardCount);
    if (!st.tenNormal)
    {
        west.clear();
        for (size_t i = 0; i < guards.size(); ++i)
            (i % 2 ? west : east).push_back(guards[i]);
    }

    size_t const tankHealers = st.tenNormal ? healers.size() : (healers.size() + 1) / 2;
    std::vector<Player*> rest(tanks);
    rest.insert(rest.end(), melee.begin(), melee.end());

    std::vector<Player*> cluster;
    auto filler = rest.begin();
    for (size_t i = 0; i < tankHealers; ++i)
    {
        cluster.push_back(healers[i]);
        if (filler != rest.end())
            cluster.push_back(*filler++);
    }
    cluster.insert(cluster.end(), filler, rest.end());
    cluster.insert(cluster.begin() + std::min(EAST_GUARDS_FROM, cluster.size()), east.begin(), east.end());

    auto const place = [&](Player* member, bool rangedCluster, bool guard, uint8 seat = NO_WINTER_SEAT)
    {
        if (st.winterSlots.count(member->GetGUID()))
            return;

        uint8& next = st.winterNext[rangedCluster ? 1 : 0];
        st.winterSlots[member->GetGUID()] = {rangedCluster, next, guard, seat};
        ++next;
    };

    std::unordered_set<ObjectGuid> guardOf;
    for (Player* member : guards)
        guardOf.insert(member->GetGUID());

    for (Player* member : cluster)
        place(member, false, guardOf.count(member->GetGUID()) != 0);
    for (size_t i = tankHealers; i < healers.size(); ++i)
        place(healers[i], true, false);
    for (size_t i = 0; i < west.size(); ++i)
        place(west[i], true, true,
              !st.tenNormal && i < GUARD_SEATS ? static_cast<uint8>(SHOOTER_SEATS + i) : NO_WINTER_SEAT);
    for (Player* member : ranged)
    {
        bool const fresh = !st.winterSlots.count(member->GetGUID());
        bool const seat = !st.tenNormal && fresh && st.winterSeats < SHOOTER_SEATS;
        place(member, true, false, seat ? st.winterSeats : NO_WINTER_SEAT);
        st.winterSeats += seat ? 1 : 0;
    }
}

bool IsSphereGuard(LkState const& st, Player* bot)
{
    auto const itr = st.winterSlots.find(bot->GetGUID());
    return itr != st.winterSlots.end() && itr->second.guard;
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

    bool const turned = kind == StandKind::AddTank && faced && note == FACE_NOTE &&
                        !FacesAway(st, faced->pos, bot->GetPosition(), FACE_TURN_DEG);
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
        (bs.standDetour || ((!anchor || bs.standSpot.GetExactDist2d(*anchor) <= within) &&
                            (!add || FacesAway(st, *add, bs.standSpot, FACE_KEEP_DEG)))))
        return;

    if (bs.standBlockedMs && getMSTimeDiff(bs.standBlockedMs, now) < SWEEP_RETRY_MS)
        return;

    Position clear;
    bs.standDetour = NearestTrap(st, bs.standWanted) >= TRAP_CLEAR && DetourTo(st, bot, bs.standWanted, true, clear);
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
        bool const faces = !add || FacesAway(st, *add, clear, FACE_PICK_DEG);
        bs.standBlockedMs = (anchor && !reaches) || !faces ? now : 0;
        return;
    }

    Position seat;
    bs.standDetour = SweepAround(st, bot, bs.standWanted, seat, nullptr, 0.0f, nullptr, false) &&
                     DetourTo(st, bot, seat, true, clear);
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
