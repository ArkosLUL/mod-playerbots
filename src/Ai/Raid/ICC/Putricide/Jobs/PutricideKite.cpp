/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideKite.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iterator>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "PutricideDodge.h"
#include "PutricideStack.h"
#include "PutricideState.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccPutricide
{
namespace
{
constexpr float KITE_LEG = 10.0f;
constexpr float KITE_MIN_TRAVEL = 4.0f;
constexpr float KITE_HAZARD_MARGIN = 1.5f;
constexpr float KITE_CONTINUITY = 0.3f;
constexpr int KITE_TURNS_DEG[] = {0, 20, -20, 40, -40, 60, -60, 80, -80, 100, -100, 120, -120};
constexpr float KITE_KEEP_DOT = -0.2f;
constexpr float KITE_SAFE_GAP = 16.0f;
constexpr float KITE_STAY_SECS = 1.0f;
constexpr int32 KITE_CAST_MARGIN_MS = 500;
constexpr float KITE_SLOW_SHARE = 0.5f;
constexpr float KITE_MIN_SPEED = 1.0f;
constexpr float KITE_HEAL_MARGIN = 8.0f;
constexpr size_t KITE_HEALERS_KEPT = 2;
constexpr float KITE_REACH_STEP = 2.0f;
constexpr uint8 KITE_HEADINGS = 18;
constexpr uint8 KITE_GAP_SAMPLES = 4;
constexpr float ERUPTION_RADIUS = 10.0f;
constexpr float ERUPTION_REACH = 5.0f;
constexpr float KITE_ERUPTION_CLEAR = ERUPTION_RADIUS + ERUPTION_REACH;

struct CloudPace
{
    float speed = 0.0f;
    float slowed = 0.0f;
    float untilSecs = 0.0f;
};

bool SlowedPace(PpState const& st, Creature* cloud, CloudPace& pace)
{
    auto const add = std::find_if(st.clouds.begin(), st.clouds.end(),
                                  [cloud](Add const& each) { return each.guid == cloud->GetGUID(); });
    if (add == st.clouds.end())
        return false;

    float const speed = cloud->GetSpeed(MOVE_RUN);
    Aura const* slow = cloud->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_REGURGITATED_OOZE, cloud));
    if (CloudSlowCovers(*add, slow))
    {
        pace = {speed, speed, 0.0f};
        return true;
    }

    auto const spit = st.spitLandsMs.find(cloud->GetGUID());
    int32 const leftMs = spit != st.spitLandsMs.end() ? static_cast<int32>(spit->second - getMSTime()) : 0;
    if (leftMs <= 0)
        return false;

    pace = {slow ? speed / KITE_SLOW_SHARE : speed, slow ? speed : speed * KITE_SLOW_SHARE, leftMs / 1000.0f};
    return true;
}

float CloudTravel(CloudPace const& pace, float secs)
{
    float const early = std::min(secs, pace.untilSecs);
    return pace.speed * early + pace.slowed * (secs - early);
}

float SafeSecs(CloudPace const& pace, float gap)
{
    float const room = gap - KITE_SAFE_GAP;
    if (room <= 0.0f)
        return 0.0f;

    float const early = pace.speed * pace.untilSecs;
    if (room <= early)
        return room / std::max(pace.speed, KITE_MIN_SPEED);

    return pace.untilSecs + (room - early) / std::max(pace.slowed, KITE_MIN_SPEED);
}

bool GapHolds(Position const& from, Position const& to, Position const& cloud, CloudPace const& pace, float speed)
{
    float const travel = from.GetExactDist2d(to);
    for (uint8 sample = 1; sample <= KITE_GAP_SAMPLES; ++sample)
    {
        float const share = static_cast<float>(sample) / KITE_GAP_SAMPLES;
        Position const at(from.GetPositionX() + (to.GetPositionX() - from.GetPositionX()) * share,
                          from.GetPositionY() + (to.GetPositionY() - from.GetPositionY()) * share,
                          from.GetPositionZ());
        if (cloud.GetExactDist2d(at) - CloudTravel(pace, travel * share / speed) < KITE_SAFE_GAP)
            return false;
    }

    return true;
}

std::vector<Hazard> EruptionZones(PpState const& st, Player* bot)
{
    std::vector<Hazard> zones;
    for (Add const& ooze : st.oozes)
        if (ooze.victim != bot->GetGUID())
            if (Player* victim = MemberOf(bot, ooze.victim))
                zones.push_back({victim->GetPosition(), KITE_ERUPTION_CLEAR, "eruption", false});

    return zones;
}

std::vector<Position> HealerSpots(Player* bot)
{
    std::vector<Position> spots;
    for (Player* member : MembersOnMap(bot))
        if (member != bot && member->IsAlive() && IcecrownHelpers::IsHealer(member))
            spots.push_back(member->GetPosition());

    return spots;
}

int32 ReachBucket(std::vector<Position> const& healers, Position const& at)
{
    if (healers.empty())
        return 0;

    std::vector<float> dists;
    dists.reserve(healers.size());
    for (Position const& healer : healers)
        dists.push_back(healer.GetExactDist2d(at));

    size_t const kept = std::min(KITE_HEALERS_KEPT, dists.size());
    std::nth_element(dists.begin(), dists.begin() + (kept - 1), dists.end());
    float const excess = dists[kept - 1] - (sPlayerbotAIConfig.HealDistance - KITE_HEAL_MARGIN);
    return excess > 0.0f ? static_cast<int32>(excess / KITE_REACH_STEP) + 1 : 0;
}

int32 StackBucket(Position const& stack, Position const& at)
{
    float const excess = stack.GetExactDist2d(at) - ERUPTION_RADIUS;
    return excess > 0.0f ? static_cast<int32>(excess / KITE_REACH_STEP) + 1 : 0;
}

Position KiteEnd(Position const& here, float dx, float dy, bool& clamped)
{
    float const cx = ICC_PP_CENTER.GetPositionX();
    float const cy = ICC_PP_CENTER.GetPositionY();
    float px = here.GetPositionX() + dx * KITE_LEG;
    float py = here.GetPositionY() + dy * KITE_LEG;
    float const out = std::sqrt((px - cx) * (px - cx) + (py - cy) * (py - cy));
    clamped = out > PP_KITE_RADIUS;
    if (clamped)
    {
        px = cx + (px - cx) * PP_KITE_RADIUS / out;
        py = cy + (py - cy) * PP_KITE_RADIUS / out;
    }

    return Position(px, py, ICC_PP_CENTER.GetPositionZ());
}

struct LegPass
{
    bool forward;
    bool overSoft;
    bool endInSoft;
    bool strict;
    char const* branch;
};

constexpr LegPass KITE_PASSES[] = {{true, false, false, true, nullptr},
                                   {true, true, false, true, "puddle"},
                                   {true, true, true, true, "wade"},
                                   {false, false, false, true, "back"},
                                   {false, false, false, false, "cross"}};

bool IsSoftHazard(Hazard const& hazard)
{
    return std::strcmp(hazard.kind, "puddle") == 0 || std::strcmp(hazard.kind, "gas") == 0;
}

bool LegCrosses(std::vector<Hazard> const& hazards, Position const& from, Position const& to, float margin)
{
    return std::any_of(hazards.begin(), hazards.end(),
                       [&](Hazard const& hazard)
                       {
                           return hazard.at.GetExactDist2d(from) >= hazard.radius + margin &&
                                  SegmentCrossesCircle(from, to, {hazard.at, hazard.radius + margin});
                       });
}

void AwayFrom(Position const& here, Creature* cloud, float& ax, float& ay)
{
    ax = here.GetPositionX() - cloud->GetPositionX();
    ay = here.GetPositionY() - cloud->GetPositionY();
    float length = std::sqrt(ax * ax + ay * ay);
    if (length < 0.5f)
    {
        ax = here.GetPositionX() - ICC_PP_CENTER.GetPositionX();
        ay = here.GetPositionY() - ICC_PP_CENTER.GetPositionY();
        length = std::max(0.5f, std::sqrt(ax * ax + ay * ay));
    }

    ax /= length;
    ay /= length;
}

Position LastKiteDir(PpState const& st, Player* bot)
{
    auto const dir = st.kiteDir.find(bot->GetGUID());
    return dir != st.kiteDir.end() ? dir->second : Position();
}

bool SlowedLegOpen(std::vector<Hazard> const& hazards, std::vector<Hazard> const& zones, Position const& from,
                   Position const& to)
{
    return from.GetExactDist2d(to) >= KITE_MIN_TRAVEL && !Covered(hazards, to, KITE_HAZARD_MARGIN) &&
           !LegCrosses(hazards, from, to, KITE_HAZARD_MARGIN) && !Covered(zones, to, 0.0f) &&
           !LegCrosses(zones, from, to, 0.0f);
}

bool OnwardLeg(std::vector<Hazard> const& hazards, std::vector<Hazard> const& zones, Position const& at,
               Position const& cloud, CloudPace const& pace, float afterSecs, float speed)
{
    float const gap = cloud.GetExactDist2d(at);
    float const share = gap > 0.01f ? std::min(gap, CloudTravel(pace, afterSecs)) / gap : 0.0f;
    Position const closer(cloud.GetPositionX() + (at.GetPositionX() - cloud.GetPositionX()) * share,
                          cloud.GetPositionY() + (at.GetPositionY() - cloud.GetPositionY()) * share,
                          cloud.GetPositionZ());
    CloudPace const later = {pace.speed, pace.slowed, std::max(0.0f, pace.untilSecs - afterSecs)};
    for (uint8 heading = 0; heading < KITE_HEADINGS; ++heading)
    {
        float const angle = 2.0f * PI_F * heading / KITE_HEADINGS;
        bool clamped = false;
        Position const to = KiteEnd(at, std::cos(angle), std::sin(angle), clamped);
        if (SlowedLegOpen(hazards, zones, at, to) && GapHolds(at, to, closer, later, speed))
            return true;
    }

    return false;
}

bool SlowedKite(PlayerbotAI* botAI, PpState const& st, Creature* cloud, Position& spot, char const*& branch)
{
    CloudPace pace;
    if (!SlowedPace(st, cloud, pace))
        return false;

    Player* bot = botAI->GetBot();
    Position const here = bot->GetPosition();
    Position const from = cloud->GetPosition();
    float const speed = std::max(KITE_MIN_SPEED, bot->GetSpeed(MOVE_RUN));
    std::vector<Hazard> const& hazards = HazardsFor(botAI, st);
    Position stack;
    bool const through = TransitionStackAt(st, bot, stack);
    std::vector<Hazard> const zones = through ? std::vector<Hazard>() : EruptionZones(st, bot);
    std::vector<Position> const healers = through ? std::vector<Position>() : HealerSpots(bot);
    auto const bucket = [&](Position const& at) { return through ? StackBucket(stack, at) : ReachBucket(healers, at); };
    Position const last = LastKiteDir(st, bot);
    float ax = 0.0f;
    float ay = 0.0f;
    AwayFrom(here, cloud, ax, ay);

    Spell* cast = bot->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    float const stay = cast && cast->getState() == SPELL_STATE_PREPARING
                           ? (cast->GetCastTimeRemaining() + KITE_CAST_MARGIN_MS) / 1000.0f
                           : KITE_STAY_SECS;
    bool found = false;
    std::tuple<bool, int32, uint8, float> best;
    if (SafeSecs(pace, here.GetExactDist2d(from)) >= stay && !Covered(hazards, here, KITE_HAZARD_MARGIN) &&
        !Covered(zones, here, 0.0f))
    {
        found = true;
        best = std::make_tuple(!OnwardLeg(hazards, zones, here, from, pace, stay, speed), bucket(here), uint8(0), 0.0f);
        spot = here;
        branch = "hold";
    }

    for (uint8 heading = 0; heading < KITE_HEADINGS; ++heading)
    {
        float const angle = 2.0f * PI_F * heading / KITE_HEADINGS;
        bool clamped = false;
        Position const to = KiteEnd(here, std::cos(angle), std::sin(angle), clamped);
        if (!SlowedLegOpen(hazards, zones, here, to) || !GapHolds(here, to, from, pace, speed))
            continue;

        float const travel = here.GetExactDist2d(to);
        float const lx = (to.GetPositionX() - here.GetPositionX()) / travel;
        float const ly = (to.GetPositionY() - here.GetPositionY()) / travel;
        float const score = lx * ax + ly * ay + KITE_CONTINUITY * (lx * last.GetPositionX() + ly * last.GetPositionY());
        auto const key = std::make_tuple(!OnwardLeg(hazards, zones, to, from, pace, travel / speed, speed), bucket(to),
                                         uint8(1), -score);
        if (!found || key < best)
        {
            found = true;
            best = key;
            spot = to;
            branch = "reach";
        }
    }

    return found;
}
}

bool IsPpKiter(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    return st && KiteCloud(*st, botAI->GetBot()) != nullptr;
}

bool GetPpKiteLeg(PlayerbotAI* botAI, Position& spot, char const*& branch)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* cloud = st ? KiteCloud(*st, bot) : nullptr;
    if (!cloud)
        return false;

    if (SlowedKite(botAI, *st, cloud, spot, branch))
        return true;

    Position const here = bot->GetPosition();
    float ax = 0.0f;
    float ay = 0.0f;
    AwayFrom(here, cloud, ax, ay);
    Position const last = LastKiteDir(*st, bot);

    std::vector<Hazard> hazards;
    FloorHazards(*st, getMSTime(), hazards);
    std::vector<Hazard> hard;
    std::copy_if(hazards.begin(), hazards.end(), std::back_inserter(hard),
                 [](Hazard const& hazard) { return !IsSoftHazard(hazard); });

    for (LegPass const& pass : KITE_PASSES)
    {
        std::vector<Hazard> const& crossed = pass.overSoft ? hard : hazards;
        std::vector<Hazard> const& landed = pass.endInSoft ? hard : hazards;
        bool found = false;
        float bestScore = 0.0f;
        for (int const turn : KITE_TURNS_DEG)
        {
            float const angle = turn * PI_F / 180.0f;
            float const dx = ax * std::cos(angle) - ay * std::sin(angle);
            float const dy = ax * std::sin(angle) + ay * std::cos(angle);
            bool clamped = false;
            Position const to = KiteEnd(here, dx, dy, clamped);
            float const travel = here.GetExactDist2d(to);
            if (travel < KITE_MIN_TRAVEL)
                continue;

            if (pass.strict &&
                (Covered(landed, to, KITE_HAZARD_MARGIN) || LegCrosses(crossed, here, to, KITE_HAZARD_MARGIN)))
                continue;

            float const lx = (to.GetPositionX() - here.GetPositionX()) / travel;
            float const ly = (to.GetPositionY() - here.GetPositionY()) / travel;
            float const away = lx * ax + ly * ay;
            float const continuity = lx * last.GetPositionX() + ly * last.GetPositionY();
            if (pass.forward && (continuity < 0.0f || away <= KITE_KEEP_DOT))
                continue;

            float const score = away + KITE_CONTINUITY * continuity;
            if (!found || score > bestScore)
            {
                found = true;
                bestScore = score;
                spot = to;
                branch = pass.branch ? pass.branch : (clamped ? "wall" : "away");
            }
        }

        if (found)
            return true;
    }

    branch = "none";
    return false;
}

bool IsPpKiteLegSafe(PlayerbotAI* botAI, Position const& spot)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* cloud = st ? KiteCloud(*st, bot) : nullptr;
    if (!cloud)
        return false;

    std::vector<Hazard> hazards;
    FloorHazards(*st, getMSTime(), hazards);
    if (Covered(hazards, spot, 0.0f))
        return false;

    CloudPace pace;
    if (SlowedPace(*st, cloud, pace))
    {
        Position const here = bot->GetPosition();
        if (!InHeroicTransition(*st) && LegCrosses(EruptionZones(*st, bot), here, spot, 0.0f))
            return false;

        if (GapHolds(here, spot, cloud->GetPosition(), pace, std::max(KITE_MIN_SPEED, bot->GetSpeed(MOVE_RUN))))
            return true;
    }

    float const ax = bot->GetPositionX() - cloud->GetPositionX();
    float const ay = bot->GetPositionY() - cloud->GetPositionY();
    float const lx = spot.GetPositionX() - bot->GetPositionX();
    float const ly = spot.GetPositionY() - bot->GetPositionY();
    float const norm = std::sqrt(ax * ax + ay * ay) * std::sqrt(lx * lx + ly * ly);
    return norm < 0.01f || (ax * lx + ay * ly) / norm > KITE_KEEP_DOT;
}

int32 PpKiterCastSlackMs(PpState const& st, Player* kiter)
{
    Creature* cloud = KiteCloud(st, kiter);
    CloudPace pace;
    if (!cloud || !SlowedPace(st, cloud, pace))
        return 0;

    int32 const safeMs = static_cast<int32>(SafeSecs(pace, kiter->GetExactDist2d(cloud)) * 1000.0f);
    return std::max(0, safeMs - KITE_CAST_MARGIN_MS);
}
}
