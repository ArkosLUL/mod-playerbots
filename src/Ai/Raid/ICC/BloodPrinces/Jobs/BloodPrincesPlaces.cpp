/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesPlaces.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <unordered_set>
#include <utility>
#include <vector>

#include "BloodPrincesBombs.h"
#include "BloodPrincesFlames.h"
#include "BloodPrincesTanks.h"
#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
#include "ModelIgnoreFlags.h"
#include "MotionMaster.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Spell.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccBloodPrinces
{
namespace
{
constexpr float PLACE_LEAVE = VORTEX_RADIUS + BPC_STAND_PARK;
constexpr float PLACE_CLEAR = PLACE_LEAVE + BPC_STAND_PARK;
constexpr uint32 PLACE_URGENT_MS = 2000;
constexpr float PLACE_CASTER_REACH = 33.0f;
constexpr float PLACE_HUNTER_REACH = 38.0f;
constexpr float PLACE_HUNTER_NEAR = 7.0f;
constexpr float PLACE_HEALER_REACH = 38.0f;
constexpr float PLACE_REACH_SLACK = 2.0f;
constexpr uint32 PLACE_OUT_MS = 1000;
constexpr float PLACE_SEARCH = 45.0f;
constexpr float PLACE_STRIDE = 20.0f;
constexpr float PLACE_NODE_REACH = 8.0f;
constexpr float PLACE_EYE = 2.0f;

constexpr float SCATTER_REACH = 28.0f;
constexpr float SCATTER_RING = 1.5f;
constexpr uint8 SCATTER_ROUNDS = 2;
constexpr uint32 SCATTER_LAG_MS = 250;
constexpr uint32 SCATTER_TAIL_MS = 500;
constexpr float VORTEX_TARGETS = 30.0f + 1.5f;
constexpr float VORTEX_SHARED = VORTEX_RADIUS + BPC_STAND_PARK;

struct Runner
{
    Player* member = nullptr;
    Position spot;
    bool free = false;
};

struct SharedHits
{
    uint8 taken = 0;
    uint8 all = 0;
};

bool Thrown(Player* member)
{
    return member->GetMotionMaster()->GetMotionSlotType(MOTION_SLOT_CONTROLLED) == EFFECT_MOTION_TYPE;
}

bool KeepsOwnPlace(BpcState const& st, Player* member)
{
    return IsDutyBot(member) && !IsTankPlayer(member) && !OwnedBy(st, member) &&
           (PlayerbotAI::IsHeal(member) || PlayerbotAI::IsRanged(member));
}

uint8 RingAngles(float ring) { return static_cast<uint8>(std::clamp(ring * 2.0f, 8.0f, 24.0f)); }

Position OnRing(Position const& from, float ring, uint8 step)
{
    float const angle = 2.0f * static_cast<float>(M_PI) * step / RingAngles(ring);
    return Position(from.GetPositionX() + ring * std::cos(angle), from.GetPositionY() + ring * std::sin(angle),
                    from.GetPositionZ());
}

bool NearNode(Position const& pos)
{
    auto const close = [&](Position const& node) { return node.GetExactDist2d(pos) <= PLACE_NODE_REACH; };
    return close(ICC_BPC_KELESETH_SPOT) || std::any_of(std::begin(ICC_BPC_NODES), std::end(ICC_BPC_NODES), close);
}

bool Standable(Player* bot, Position const& candidate, Unit* seen, Position& spot)
{
    Position floor;
    if (!OnRoomFloor(bot, candidate.GetPositionX(), candidate.GetPositionY(), floor) ||
        !bot->IsWithinLOS(floor.GetPositionX(), floor.GetPositionY(), floor.GetPositionZ()))
        return false;

    if (seen && !bot->GetMap()->isInLineOfSight(floor.GetPositionX(), floor.GetPositionY(),
                                                floor.GetPositionZ() + PLACE_EYE, seen->GetPositionX(),
                                                seen->GetPositionY(), seen->GetPositionZ() + PLACE_EYE,
                                                bot->GetPhaseMask(), LINEOFSIGHT_ALL_CHECKS,
                                                VMAP::ModelIgnoreFlags::Nothing))
        return false;

    spot = floor;
    return true;
}

template <typename Fits>
bool FindPlace(BpcState const& st, Player* bot, Unit* seen, Position& spot, Fits const& fits)
{
    Position const from = bot->GetPosition();
    for (float ring = 1.0f; ring <= PLACE_SEARCH; ring += ring < 6.0f ? 1.0f : 2.0f)
        for (uint8 step = 0; step < RingAngles(ring); ++step)
        {
            Position const candidate = OnRing(from, ring, step);
            if (NearNode(candidate) && !InVortex(st, candidate, PLACE_CLEAR) && fits(candidate) &&
                Standable(bot, candidate, seen, spot))
                return true;
        }

    return false;
}

Position MemberSpot(BpcState const& st, Player* member)
{
    auto const place = st.places.find(member->GetGUID());
    return place != st.places.end() && place->second.walk != PlaceWalk::None ? place->second.goal
                                                                             : member->GetPosition();
}

Player* PrinceHolder(BpcState const& st, Player* bot, uint8 bit)
{
    if (Player* owner = OwnerOf(st, bot, bit))
        return owner;

    Creature* prince = LivePrince(bot, bit);
    return prince && prince->GetVictim() ? prince->GetVictim()->ToPlayer() : nullptr;
}

bool HealerReaches(BpcState const& st, std::vector<Player*> const& members, Player* bot, uint8 empowered,
                   Position const& pos, float slack)
{
    float const reach = PLACE_HEALER_REACH - slack;
    size_t others = 0;
    size_t reached = 0;
    for (Player* member : members)
        if (member != bot)
        {
            ++others;
            reached += MemberSpot(st, member).GetExactDist2d(pos) <= reach ? 1 : 0;
        }

    if (reached * 2 < others)
        return false;

    for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_KELESETH, BPC_PRINCE_TALDARAM})
    {
        Player* holder = PrinceHolder(st, bot, bit);
        if (!holder || holder == bot)
            continue;

        Position const spot = MemberSpot(st, holder);
        if (spot.GetExactDist2d(pos) <= reach)
            continue;

        auto const cover = std::count_if(members.begin(), members.end(),
                                         [&](Player* member)
                                         {
                                             return member != bot && member != holder && PlayerbotAI::IsHeal(member) &&
                                                    MemberSpot(st, member).GetExactDist2d(spot) <= PLACE_HEALER_REACH;
                                         });
        if (cover < (bit == empowered ? 2 : 1))
            return false;
    }

    return true;
}

bool RangedReaches(Player* bot, Unit* prince, Position const& pos, float slack)
{
    bool const hunter = bot->getClass() == CLASS_HUNTER;
    float const distance = prince->GetExactDist2d(pos);
    return distance <= (hunter ? PLACE_HUNTER_REACH : PLACE_CASTER_REACH) - slack &&
           (!hunter || distance >= PLACE_HUNTER_NEAR + slack);
}

bool StepNearer(BpcState const& st, Player* bot, Unit* empowered, Position& spot)
{
    float const apart = empowered ? bot->GetExactDist2d(empowered) : 0.0f;
    return apart > PLACE_SEARCH &&
           FindPlace(st, bot, nullptr, spot,
                     [&](Position const& pos)
                     {
                         return empowered->GetExactDist2d(pos) <= apart - PLACE_STRIDE && ReachesDutyBomb(st, bot, pos);
                     });
}

void Walk(Place& place, PlaceWalk walk, Position const& goal, uint32 now)
{
    if (place.walk != walk)
        place.walkMs = now;

    place.walk = walk;
    place.goal = goal;
    place.partway = false;
}

void UpdatePlace(BpcState& st, std::vector<Player*> const& members, Player* bot, Creature* empowered, uint32 now,
                 Place& place)
{
    Position const from = bot->GetPosition();
    bool const late = ShotOutOfReach(st, bot);
    if (BallChasing(st, bot) || st.soak.count(bot->GetGUID()) || Thrown(bot) ||
        (late && (st.scatterUntilMs || InVortex(st, from, PLACE_LEAVE))))
    {
        place = Place();
        return;
    }

    if (place.walk != PlaceWalk::None && from.GetExactDist2d(place.goal) <= BPC_STAND_PARK)
        place.walk = PlaceWalk::None;

    bool const goalClear = place.walk != PlaceWalk::None && !InVortex(st, place.goal, PLACE_LEAVE);
    if (place.walk == PlaceWalk::Vortex && goalClear && !late)
        return;

    bool const healer = PlayerbotAI::IsHeal(bot);
    Unit* const seen = healer ? nullptr : empowered;
    auto const reaches = [&](Position const& pos, float slack)
    {
        return !empowered || (healer ? HealerReaches(st, members, bot, PrinceBit(empowered), pos, slack)
                                     : RangedReaches(bot, empowered, pos, slack));
    };
    auto const find = [&](float slack, Position& goal)
    {
        return FindPlace(st, bot, seen, goal, [&](Position const& pos)
                         { return reaches(pos, slack) && ReachesDutyBomb(st, bot, pos); });
    };

    Position goal;
    if (InVortex(st, from, PLACE_LEAVE))
    {
        place.outMs = 0;
        place.stuck =
            !find(0.0f, goal) && !FindPlace(st, bot, nullptr, goal, [](Position const& /*pos*/) { return true; });
        if (place.stuck)
            place.walk = PlaceWalk::None;
        else
            Walk(place, PlaceWalk::Vortex, goal, now);

        return;
    }

    place.stuck = false;
    if (st.scatterUntilMs)
    {
        place.walk = PlaceWalk::None;
        place.outMs = 0;
        return;
    }

    Position const* const held = place.walk == PlaceWalk::Bomb && goalClear ? &place.goal : nullptr;
    if (BombPlace(st, bot, held, PLACE_CLEAR, goal))
    {
        place.outMs = 0;
        Walk(place, PlaceWalk::Bomb, goal, now);
        return;
    }

    if (late)
    {
        place = Place();
        return;
    }

    if (place.walk == PlaceWalk::Reach && goalClear && (place.partway || reaches(place.goal, 0.0f)))
        return;

    place.walk = PlaceWalk::None;
    if (reaches(from, 0.0f) && (!seen || bot->IsWithinLOSInMap(seen)))
    {
        place.outMs = 0;
        return;
    }

    uint32 const stamp = now ? now : 1;
    if (!place.outMs)
        place.outMs = stamp;

    if (getMSTimeDiff(place.outMs, now) < PLACE_OUT_MS)
        return;

    if (find(PLACE_REACH_SLACK, goal) || find(0.0f, goal))
        Walk(place, PlaceWalk::Reach, goal, now);
    else if (StepNearer(st, bot, empowered, goal))
    {
        Walk(place, PlaceWalk::Reach, goal, now);
        place.partway = true;
    }
    else
        place.outMs = stamp;
}

SharedHits HitsAt(std::vector<Runner> const& raid, Creature* valanar, Player* self, Position const& pos)
{
    bool const own = valanar->GetExactDist2d(pos) <= VORTEX_TARGETS;
    SharedHits hits;
    hits.taken = own ? 1 : 0;
    for (Runner const& other : raid)
        if (other.member != self && other.spot.GetExactDist2d(pos) < VORTEX_SHARED)
        {
            uint8 const passed = valanar->GetExactDist2d(other.spot) <= VORTEX_TARGETS ? 1 : 0;
            hits.taken += passed;
            hits.all += passed + (own ? 1 : 0);
        }

    return hits;
}

void SpreadRunner(BpcState const& st, std::vector<Runner> const& raid, Creature* valanar, float reach, Runner& runner)
{
    Player* bot = runner.member;
    Position const from = bot->GetPosition();
    bool const ranged = PlayerbotAI::IsRanged(bot) && !PlayerbotAI::IsHeal(bot);
    bool const bomb = ranged && ReachesDutyBomb(st, bot, from);
    uint8 best = HitsAt(raid, valanar, bot, runner.spot).all;
    for (float ring = 1.0f; best && ring <= reach; ring += SCATTER_RING)
        for (uint8 step = 0; step < RingAngles(ring); ++step)
        {
            Position const candidate = OnRing(from, ring, step);
            if (!NearNode(candidate) || InVortex(st, candidate, PLACE_CLEAR) ||
                (ranged && !RangedReaches(bot, valanar, candidate, 0.0f)) ||
                (bomb && !ReachesDutyBomb(st, bot, candidate)))
                continue;

            uint8 const shared = HitsAt(raid, valanar, bot, candidate).all;
            if (shared < best && Standable(bot, candidate, nullptr, runner.spot))
                best = shared;
        }
}
}

bool OnSideDuty(BpcState const& st, Player* bot)
{
    return (PlaceWalkOf(st, bot) != PlaceWalk::Bomb && ShotOutOfReach(st, bot)) || BallChasing(st, bot) ||
           st.soak.count(bot->GetGUID());
}

PlaceWalk PlaceWalkOf(BpcState const& st, Player* member)
{
    auto const place = st.places.find(member->GetGUID());
    return place != st.places.end() ? place->second.walk : PlaceWalk::None;
}

void UpdateScatter(BpcState& st, std::vector<Player*> const& members, Creature* valanar, uint32 now)
{
    uint32 const vortexId = sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_EMPOWERED_SHOCK_VORTEX, valanar);
    if (Spell* cast = valanar->FindCurrentSpellBySpellId(vortexId))
        st.scatterUntilMs = now + static_cast<uint32>(std::max(0, cast->GetCastTimeRemaining())) + SCATTER_TAIL_MS;

    if (!st.scatterUntilMs || static_cast<int32>(st.scatterUntilMs - now) <= 0)
    {
        st.scatterUntilMs = 0;
        st.scatterHits.clear();
        for (auto& entry : st.places)
            if (entry.second.walk == PlaceWalk::Scatter)
                entry.second.walk = PlaceWalk::None;

        return;
    }

    std::vector<Runner> raid;
    std::vector<size_t> order;
    for (Player* member : members)
    {
        PlaceWalk const walk = PlaceWalkOf(st, member);
        Runner runner;
        runner.member = member;
        runner.spot = walk == PlaceWalk::Vortex || walk == PlaceWalk::Scatter ? MemberSpot(st, member)
                                                                              : member->GetPosition();
        runner.free = IsDutyBot(member) && !IsTankPlayer(member) && !OwnedBy(st, member) &&
                      !st.scatterHits.count(member->GetGUID()) && !OnSideDuty(st, member) &&
                      !ShotOutOfReach(st, member) && !Thrown(member);
        if (runner.free)
            order.push_back(raid.size());

        raid.push_back(runner);
    }

    int32 const castLeftMs = static_cast<int32>(st.scatterUntilMs - now - SCATTER_TAIL_MS - SCATTER_LAG_MS);
    float const reach = std::min(SCATTER_REACH, BOT_SPEED * static_cast<float>(std::max(0, castLeftMs)) / 1000.0f);
    for (uint8 round = 0; round < SCATTER_ROUNDS; ++round)
    {
        std::vector<std::pair<uint8, size_t>> crowded;
        for (size_t const index : order)
            if (uint8 const shared = HitsAt(raid, valanar, raid[index].member, raid[index].spot).all)
                crowded.emplace_back(shared, index);

        std::sort(crowded.begin(), crowded.end(),
                  [&](auto const& a, auto const& b)
                  {
                      return a.first != b.first
                                 ? a.first > b.first
                                 : raid[a.second].member->GetGUID() < raid[b.second].member->GetGUID();
                  });
        for (auto const& entry : crowded)
            SpreadRunner(st, raid, valanar, reach, raid[entry.second]);
    }

    for (size_t const index : order)
    {
        Runner const& runner = raid[index];
        st.scatterHits[runner.member->GetGUID()] = HitsAt(raid, valanar, runner.member, runner.spot).taken;
        if (runner.member->GetExactDist2d(runner.spot) > BPC_STAND_PARK)
            Walk(st.places[runner.member->GetGUID()], PlaceWalk::Scatter, runner.spot, now);
    }
}

void UpdatePlaces(BpcState& st, std::vector<Player*> const& members, Creature* empowered, uint32 now)
{
    std::unordered_set<ObjectGuid> keepers;
    for (Player* member : members)
    {
        if (!KeepsOwnPlace(st, member))
            continue;

        keepers.insert(member->GetGUID());
        Place& place = st.places[member->GetGUID()];
        if (place.walk != PlaceWalk::Scatter)
            UpdatePlace(st, members, member, empowered, now, place);
    }

    for (auto itr = st.places.begin(); itr != st.places.end();)
        itr = keepers.count(itr->first) || itr->second.walk == PlaceWalk::Scatter ? std::next(itr)
                                                                                  : st.places.erase(itr);
}

bool PlaceStand(BpcState const& st, Player* bot, Position& spot)
{
    auto const place = st.places.find(bot->GetGUID());
    if (place == st.places.end())
        return false;

    PlaceWalk const walk = place->second.walk;
    if (walk != PlaceWalk::Scatter && OnSideDuty(st, bot))
        return false;

    spot = walk != PlaceWalk::None ? place->second.goal : bot->GetPosition();
    return true;
}

void NotePlace(BpcState const& st, Player* bot)
{
    constexpr char const* WALKS[] = {"stay", "vortex", "bomb", "reach", "scatter"};
    auto const place = st.places.find(bot->GetGUID());
    char const* value = "none";
    if (place != st.places.end())
    {
        PlaceWalk const walk = place->second.walk;
        value = walk != PlaceWalk::Scatter && OnSideDuty(st, bot) ? "duty"
                : place->second.stuck                             ? "stuck"
                                                                  : WALKS[static_cast<uint8>(walk)];
    }

    NoteDerived(bot, "bpc.place", value);
}

bool IsBpcUrgentWalk(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return false;

    auto const place = st->places.find(bot->GetGUID());
    if (place == st->places.end())
        return false;

    return place->second.walk == PlaceWalk::Scatter ||
           (place->second.walk == PlaceWalk::Bomb && ShotOutOfReach(*st, bot)) ||
           (place->second.walk == PlaceWalk::Vortex &&
            getMSTimeDiff(place->second.walkMs, getMSTime()) >= PLACE_URGENT_MS &&
            InVortex(*st, bot->GetPosition(), VORTEX_TRIGGER));
}

bool IsBpcPlaceWalkOver(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !bot->isMoving() || Thrown(bot) || OnSideDuty(*st, bot))
        return false;

    auto const place = st->places.find(bot->GetGUID());
    return place != st->places.end() && place->second.walk == PlaceWalk::None && !place->second.stuck;
}
}
