/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenPact.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "StringFormat.h"
#include "Timer.h"

namespace IccBloodQueen
{
namespace
{
constexpr float PACT_PARK = 1.0f;
constexpr float PACT_SPOT_CLEAR = SHADOW_RADIUS + 2.0f;
constexpr uint32 PACT_HUMAN_WAIT_MS = 3000;
constexpr float PACT_HUMAN_AWAY = 4.0f;
constexpr float PACT_HUMAN_PARK = 2.0f;
constexpr float PACT_LATTICE_STEP = 4.0f;
constexpr float PACT_LATTICE_RADIUS = 28.0f;
constexpr float PACT_FLOOR_RISE = 2.5f;
constexpr float PACT_HER_CLEAR = 13.5f;
constexpr float PACT_DETOUR = 8.0f;
constexpr float PACT_SPLASH = 10.0f;
constexpr float PACT_LINK = 5.0f;
constexpr float PACT_TICK_S = 0.5f;
constexpr float PACT_START_S = 0.4f;
constexpr uint8 PACT_TICKS = 24;

struct PactWalker
{
    Position from;
    float speed = 0.0f;
};

Position PactWalkAt(PactWalker const& walker, Position const& place, uint8 tick)
{
    float const length = walker.from.GetExactDist2d(place);
    if (length <= PACT_PARK)
        return walker.from;

    float const walked = walker.speed * std::max(0.0f, tick * PACT_TICK_S - PACT_START_S);
    float const share = std::min(walked, length - PACT_PARK) / length;
    float const x = walker.from.GetPositionX() + (place.GetPositionX() - walker.from.GetPositionX()) * share;
    float const y = walker.from.GetPositionY() + (place.GetPositionY() - walker.from.GetPositionY()) * share;
    return Position(x, y, place.GetPositionZ());
}

bool PactLinked(std::vector<Position> const& at)
{
    for (size_t i = 0; i < at.size(); ++i)
        for (size_t j = i + 1; j < at.size(); ++j)
            if (at[i].GetExactDist2d(at[j]) > PACT_LINK)
                return false;

    return true;
}

uint32 PactHits(std::vector<PactWalker> const& walkers, std::vector<Position> const& others, Position const& place)
{
    uint32 hits = 0;
    for (uint8 tick = 1; tick <= PACT_TICKS; ++tick)
    {
        std::vector<Position> at;
        for (PactWalker const& walker : walkers)
            at.push_back(PactWalkAt(walker, place, tick));

        bool const splashes = tick % 2 == 1;
        if (splashes)
            for (Position const& member : at)
                hits += std::count_if(others.begin(), others.end(), [&member](Position const& other)
                                      { return other.GetExactDist2d(member) <= PACT_SPLASH; });

        if (PactLinked(at))
            break;
    }

    return hits;
}

float LongestPactWalk(BqlState const& st, std::vector<PactWalker> const& walkers, Position const& place)
{
    float longest = 0.0f;
    for (PactWalker const& walker : walkers)
    {
        float const detour = IsWalkOpen(st, walker.from, place) ? 0.0f : PACT_DETOUR;
        longest = std::max(longest, walker.from.GetExactDist2d(place) + detour);
    }

    return longest;
}

Position FixedPactSpot(BqlState const& st)
{
    for (Position const& spot : ICC_BQL_PACT_SPOTS)
        if (!InShadow(st, spot, PACT_SPOT_CLEAR))
            return spot;

    return ICC_BQL_PACT_SPOTS[0];
}

Position PickPactPlace(BqlState const& st, std::vector<Player*> const& members, Creature* queen)
{
    std::vector<PactWalker> walkers;
    std::vector<Position> others;
    for (Player* member : members)
    {
        if (!member->IsAlive())
            continue;

        if (member->HasAura(SPELL_BQL_PACT))
            walkers.push_back({member->GetPosition(), member->GetSpeed(MOVE_RUN)});
        else
            others.push_back(member->GetPosition());
    }

    Position const fixed = FixedPactSpot(st);
    uint32 const hitLimit = PactHits(walkers, others, fixed);
    float const ground = ICC_BQL_ROOM_CENTER.GetPositionZ();
    int32 const steps = static_cast<int32>(PACT_LATTICE_RADIUS / PACT_LATTICE_STEP);
    Position best = fixed;
    float bestWalk = 0.0f;
    bool found = false;
    for (int32 i = -steps; i <= steps; ++i)
        for (int32 j = -steps; j <= steps; ++j)
        {
            Position place(ICC_BQL_ROOM_CENTER.GetPositionX() + i * PACT_LATTICE_STEP,
                           ICC_BQL_ROOM_CENTER.GetPositionY() + j * PACT_LATTICE_STEP, ground);
            if (place.GetExactDist2d(ICC_BQL_ROOM_CENTER) > PACT_LATTICE_RADIUS ||
                queen->GetExactDist2d(place) < PACT_HER_CLEAR ||
                queen->HasInArc(static_cast<float>(M_PI), &place) || InShadow(st, place, PACT_SPOT_CLEAR))
                continue;

            float const walk = LongestPactWalk(st, walkers, place);
            if ((found && walk >= bestWalk) || PactHits(walkers, others, place) > hitLimit)
                continue;

            float const z = queen->GetMapHeight(place.GetPositionX(), place.GetPositionY(), ground + 2.0f);
            if (z <= INVALID_HEIGHT || std::fabs(z - ground) > PACT_FLOOR_RISE)
                continue;

            place.m_positionZ = z;
            best = place;
            bestWalk = walk;
            found = true;
        }

    return best;
}

bool PactGoal(BqlState const& st, Player* bot, Position& goal)
{
    if (!st.pactPlaced || !IsPactWalker(bot))
        return false;

    if (Player* human = st.pactHuman ? ObjectAccessor::GetPlayer(*bot, st.pactHuman) : nullptr)
    {
        goal = human->GetPosition();
        return human->IsAlive() && IccSameInstance(bot, human) && bot->GetExactDist2d(human) > PACT_HUMAN_PARK;
    }

    goal = st.pactPlace;
    return bot->GetExactDist2d(goal) > PACT_PARK;
}
}

void UpdatePactPlace(BqlState& st, std::vector<Player*> const& members, Creature* queen, uint32 now)
{
    bool const up = std::any_of(members.begin(), members.end(),
                                [](Player* member) { return member->HasAura(SPELL_BQL_PACT); });
    if (!up)
    {
        st.pactPlaced = false;
        st.pactSinceMs = 0;
        st.pactHuman.Clear();
        return;
    }

    if (!st.pactSinceMs)
        st.pactSinceMs = now;

    if (!st.pactPlaced || InShadow(st, st.pactPlace, PACT_SPOT_CLEAR))
    {
        st.pactPlace = PickPactPlace(st, members, queen);
        st.pactPlaced = true;
    }

    if (st.pactHuman)
    {
        auto const held = std::find_if(members.begin(), members.end(),
                                       [&st](Player* member) { return member->GetGUID() == st.pactHuman; });
        if (held == members.end() || !(*held)->HasAura(SPELL_BQL_PACT))
            st.pactHuman.Clear();
    }

    if (st.pactHuman || getMSTimeDiff(st.pactSinceMs, now) < PACT_HUMAN_WAIT_MS)
        return;

    for (Player* member : members)
        if (!IsDutyBot(member) && member->HasAura(SPELL_BQL_PACT) &&
            member->GetExactDist2d(st.pactPlace) > PACT_HUMAN_AWAY &&
            (!st.pactHuman || member->GetGUID() < st.pactHuman))
            st.pactHuman = member->GetGUID();
}

void BreakPactCasts(BqlState const& st, std::vector<Player*> const& members)
{
    Position goal;
    for (Player* member : members)
        if (IsDutyBot(member) && PactGoal(st, member, goal) && member->IsMovementPreventedByCasting())
            if (PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member))
                memberAI->RequestSpellInterrupt();
}

void NotePact(BqlState const& st, Player* bot)
{
    if (!RaidObs::Active() || !IsDutyBot(bot))
        return;

    std::string value = "none";
    if (IsPactWalker(bot) && st.pactPlaced)
        value = st.pactHuman ? "human"
                             : Acore::StringFormat("{:.1f} {:.1f}", st.pactPlace.GetPositionX(),
                                                   st.pactPlace.GetPositionY());

    NoteDerived(bot, "bql.pact", value);
}

bool IsBqlPactMember(PlayerbotAI* botAI) { return IsBqlLive(botAI) && IsPactWalker(botAI->GetBot()); }

bool GetBqlPactWalk(PlayerbotAI* botAI, Position& spot)
{
    BqlState const* st = LiveState(botAI);
    return st && PactGoal(*st, botAI->GetBot(), spot);
}
}
