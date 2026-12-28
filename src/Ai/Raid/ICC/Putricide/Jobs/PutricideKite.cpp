/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideKite.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <set>
#include <utility>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "PutricideState.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccPutricide
{
namespace
{
constexpr float KITE_BOOST_YD = 12.0f;
constexpr int32 KITE_BOOST_PCT = 40;
constexpr float KITE_SAFE_GAP = 16.0f;
constexpr float KITE_THIN_GAP = 12.0f;
constexpr float KITE_WIDE_GAP = 24.0f;
constexpr float KITE_STAY_SECS = 1.0f;
constexpr float KITE_CAST_SECS = 3.0f;
constexpr int32 KITE_CAST_MARGIN_MS = 500;
constexpr float KITE_SLOW_SHARE = 0.5f;
constexpr float KITE_MIN_SPEED = 1.0f;
constexpr float KITE_HEAL_MARGIN = 8.0f;
constexpr uint8 KITE_HEALERS_KEPT = 2;
constexpr float ERUPTION_RADIUS = 10.0f;
constexpr float KITE_ERUPTION_CLEAR = ERUPTION_RADIUS + 5.0f;
constexpr float CLOUD_BLOAT_STACK_SECS = 2.0f;

constexpr float ROUTE_LEG = 8.0f;
constexpr float ROUTE_ARRIVED = 3.0f;
constexpr uint8 ROUTE_HEADINGS = 16;
constexpr uint8 ROUTE_SAMPLES = 3;
constexpr uint8 ROUTE_MAX_LEGS = 12;
constexpr size_t ROUTE_BEAM = 24;
constexpr float ROUTE_CELL = 4.0f;
constexpr float ROUTE_ROOM_MARGIN = 2.0f;
constexpr float ROUTE_INWARD = 5.0f;
constexpr float ROUTE_COVER_SECS = 5.0f;
constexpr float ROUTE_COST_SLACK = 1.0f;
constexpr float ROUTE_GAP_SLACK = 2.0f;
constexpr float ROUTE_LATER_SECS = 1.0f;
constexpr uint32 ROUTE_REPLAN_MS = 400;
constexpr float FOREVER = std::numeric_limits<float>::max();

constexpr float SLIME_MARGIN = 1.0f;
constexpr float SLIME_GROWTH = 1.0f / 3.0f;
constexpr float BURST_MARGIN = 1.5f;
constexpr uint32 BOMB_BURST_MS = 10000;
constexpr float SLIME_COST = 2.0f;
constexpr float GAS_COST = 3.0f;
constexpr float ERUPTION_COST = 4.0f;
constexpr float BLAST_COST = 6.0f;
constexpr float GOO_COST = 3.0f;
constexpr float THIN_COST = 6.0f;
constexpr float CAUGHT_COST = 12.0f;
constexpr float THIN_YARD_COST = 0.5f;
constexpr float CAUGHT_SECOND_COST = 2.0f;
constexpr float TOWARD_COST = 6.0f;
constexpr float TOWARD_COS = 0.5f;
constexpr float TOWARD_GAP = 30.0f;
constexpr float WIDE_YARD_GAIN = 0.3f;
constexpr float TURN_COST = 0.25f;
constexpr float HEALER_YARD_COST = 0.01f;
constexpr float REACH_YARDS_MAX = 20.0f;

struct CloudPace
{
    float fast = 0.0f;
    float slowed = 0.0f;
    float from = 0.0f;
    float until = 0.0f;
};

struct Danger
{
    Position at;
    float radius = 0.0f;
    float growth = 0.0f;
    float burst = -1.0f;
    float until = FOREVER;
    float cost = 0.0f;
};

struct Chase
{
    CloudPace pace;
    std::vector<Danger> dangers;
    std::vector<Position> reach;
    float reachYd = 0.0f;
    bool reachTwo = false;
    float speed = 0.0f;
    float boosted = 0.0f;
    float boostSecs = 0.0f;
    float horizon = 0.0f;
};

struct Run
{
    Position at;
    Position cloud;
    float secs = 0.0f;
    float minGap = FOREVER;
    float caughtSecs = FOREVER;
    float cost = 0.0f;
    float soft = 0.0f;
    float score = 0.0f;
    float dx = 0.0f;
    float dy = 0.0f;
    size_t before = 0;
};

Add const* CloudAdd(PpState const& st, Creature* cloud)
{
    for (Add const& add : st.clouds)
        if (add.guid == cloud->GetGUID())
            return &add;

    return nullptr;
}

CloudPace PaceOf(PpState const& st, Creature* cloud)
{
    float const speed = cloud->GetSpeed(MOVE_RUN);
    Add const* add = CloudAdd(st, cloud);
    Aura const* slow = cloud->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_REGURGITATED_OOZE, cloud));
    if (add && CloudSlowCovers(*add, slow))
        return {speed / KITE_SLOW_SHARE, speed, 0.0f, FOREVER};

    auto const spit = st.spitLandsMs.find(cloud->GetGUID());
    int32 const leftMs = spit != st.spitLandsMs.end() ? static_cast<int32>(spit->second - getMSTime()) : 0;
    if (slow)
        return {speed / KITE_SLOW_SHARE, speed, 0.0f, leftMs > 0 ? FOREVER : slow->GetDuration() / 1000.0f};

    if (leftMs > 0)
        return {speed, speed * KITE_SLOW_SHARE, leftMs / 1000.0f, FOREVER};

    return {speed, speed, 0.0f, FOREVER};
}

bool PaceSlowed(CloudPace const& pace) { return pace.slowed < pace.fast && pace.until == FOREVER; }

float CloudTravel(CloudPace const& pace, float secs)
{
    float const slowed = std::max(0.0f, std::min(secs, pace.until) - pace.from);
    return pace.slowed * slowed + pace.fast * (secs - slowed);
}

float SafeSecs(CloudPace const& pace, float gap)
{
    float const room = gap - KITE_SAFE_GAP;
    if (room <= 0.0f)
        return 0.0f;

    float const early = pace.fast * pace.from;
    if (room <= early)
        return room / std::max(pace.fast, KITE_MIN_SPEED);

    return pace.from + (room - early) / std::max(pace.slowed, KITE_MIN_SPEED);
}

std::vector<Danger> DangersFor(PpState const& st, Player* bot)
{
    uint32 const now = getMSTime();
    std::vector<Danger> dangers;
    for (Puddle const& puddle : st.puddles)
        dangers.push_back({puddle.at, puddle.radius + SLIME_MARGIN, puddle.guid == st.eating ? 0.0f : SLIME_GROWTH,
                           -1.0f, FOREVER, SLIME_COST});

    for (Bomb const& bomb : st.bombs)
    {
        float const burst = bomb.ageMs < BOMB_BURST_MS ? (BOMB_BURST_MS - bomb.ageMs) / 1000.0f : 0.1f;
        dangers.push_back({bomb.at, PP_GAS_RADIUS + SLIME_MARGIN, 0.0f, -1.0f, burst, GAS_COST});
        dangers.push_back({bomb.at, PP_BLAST_RADIUS + BURST_MARGIN, 0.0f, burst, FOREVER, BLAST_COST});
    }

    for (Goo const& goo : st.goo)
    {
        int32 const leftMs = static_cast<int32>(goo.landsMs - now);
        if (leftMs > 0)
            dangers.push_back({goo.at, PP_GOO_RADIUS + BURST_MARGIN, 0.0f, leftMs / 1000.0f, FOREVER, GOO_COST});
    }

    for (Add const& ooze : st.oozes)
        if (ooze.victim != bot->GetGUID())
            if (Player* victim = MemberOf(bot, ooze.victim))
                dangers.push_back({victim->GetPosition(), KITE_ERUPTION_CLEAR, 0.0f, -1.0f, FOREVER, ERUPTION_COST});

    return dangers;
}

float BurstLeadSecs(std::vector<Danger> const& dangers, Position const& at, float speed)
{
    float secs = FOREVER;
    for (Danger const& danger : dangers)
    {
        float const inside = danger.radius - danger.at.GetExactDist2d(at);
        if (danger.burst >= 0.0f && inside > 0.0f)
            secs = std::min(secs, danger.burst - inside / std::max(speed, KITE_MIN_SPEED));
    }

    return secs;
}

float BoostSecs(Player* bot)
{
    int32 leftMs = 0;
    for (AuraEffect const* effect : bot->GetAuraEffectsByType(SPELL_AURA_MOD_INCREASE_SPEED))
        if (effect->GetAmount() >= KITE_BOOST_PCT)
            leftMs = std::max(leftMs, effect->GetBase()->GetDuration());

    return leftMs / 1000.0f;
}

Chase ChaseFor(PpState const& st, Player* bot, Creature* cloud)
{
    Chase chase;
    chase.pace = PaceOf(st, cloud);
    chase.dangers = DangersFor(st, bot);
    chase.boosted = std::max(KITE_MIN_SPEED, bot->GetSpeed(MOVE_RUN));
    chase.boostSecs = BoostSecs(bot);
    chase.speed = chase.boostSecs > 0.0f ? std::min(chase.boosted, baseMoveSpeed[MOVE_RUN]) : chase.boosted;
    Add const* add = CloudAdd(st, cloud);
    chase.horizon = std::max<uint8>(add ? add->stacks : 1, 1) * CLOUD_BLOAT_STACK_SECS;
    chase.reachYd = sPlayerbotAIConfig.HealDistance - KITE_HEAL_MARGIN;
    for (Player* member : MembersOnMap(bot))
        if (member != bot && member->IsAlive() && IcecrownHelpers::IsHealer(member))
            chase.reach.push_back(member->GetPosition());

    chase.reachTwo = chase.reach.size() >= KITE_HEALERS_KEPT;
    return chase;
}

float ReachExcess(Chase const& chase, Position const& at)
{
    if (chase.reach.empty())
        return 0.0f;

    float nearest = FOREVER;
    float second = FOREVER;
    for (Position const& spot : chase.reach)
    {
        float const distance = spot.GetExactDist2d(at);
        if (distance < nearest)
        {
            second = nearest;
            nearest = distance;
        }
        else
            second = std::min(second, distance);
    }

    return std::clamp((chase.reachTwo ? second : nearest) - chase.reachYd, 0.0f, REACH_YARDS_MAX);
}

void Step(Chase const& chase, Run& run, Position const& to, float secs)
{
    float const after = run.secs + secs;
    float const travel = CloudTravel(chase.pace, after) - CloudTravel(chase.pace, run.secs);
    float const gap = run.cloud.GetExactDist2d(to);
    float const share = gap > travel ? travel / gap : 1.0f;
    run.cloud.Relocate(run.cloud.GetPositionX() + (to.GetPositionX() - run.cloud.GetPositionX()) * share,
                       run.cloud.GetPositionY() + (to.GetPositionY() - run.cloud.GetPositionY()) * share);
    run.minGap = std::min(run.minGap, gap - gap * share);
    if (run.minGap < KITE_THIN_GAP)
        run.caughtSecs = std::min(run.caughtSecs, after);

    for (Danger const& danger : chase.dangers)
    {
        float const distance = danger.at.GetExactDist2d(to);
        if (danger.burst >= 0.0f)
        {
            if (danger.burst > run.secs && danger.burst <= after && distance < danger.radius)
                run.cost += danger.cost;
        }
        else if (after <= danger.until && distance < danger.radius + danger.growth * after)
            run.cost += danger.cost * secs;
    }

    run.at = to;
    run.secs = after;
}

void RunLeg(Chase const& chase, Run& run, Position const& to)
{
    Position const from = run.at;
    float const length = from.GetExactDist2d(to);
    if (length < 0.1f)
        return;

    float const dx = (to.GetPositionX() - from.GetPositionX()) / length;
    float const dy = (to.GetPositionY() - from.GetPositionY()) / length;
    float const gap = run.cloud.GetExactDist2d(from);
    if (gap > 0.1f && gap < TOWARD_GAP)
    {
        float const cloudCos = (dx * (run.cloud.GetPositionX() - from.GetPositionX()) +
                                dy * (run.cloud.GetPositionY() - from.GetPositionY())) /
                               gap;
        run.cost += TOWARD_COST * std::max(0.0f, cloudCos - TOWARD_COS) / (1.0f - TOWARD_COS);
    }

    for (uint8 sample = 1; sample <= ROUTE_SAMPLES; ++sample)
    {
        float const share = static_cast<float>(sample) / ROUTE_SAMPLES;
        Step(chase, run,
             Position(from.GetPositionX() + (to.GetPositionX() - from.GetPositionX()) * share,
                      from.GetPositionY() + (to.GetPositionY() - from.GetPositionY()) * share, to.GetPositionZ()),
             length / (run.secs < chase.boostSecs ? chase.boosted : chase.speed) / ROUTE_SAMPLES);
    }

    if (run.dx != 0.0f || run.dy != 0.0f)
        run.soft += TURN_COST * std::acos(std::clamp(dx * run.dx + dy * run.dy, -1.0f, 1.0f));

    run.soft += HEALER_YARD_COST * ReachExcess(chase, to);
    run.dx = dx;
    run.dy = dy;
}

float Score(Chase const& chase, Run const& run)
{
    float score = run.cost + run.soft;
    if (run.minGap >= KITE_SAFE_GAP)
        score -= WIDE_YARD_GAIN * (std::min(run.minGap, KITE_WIDE_GAP) - KITE_SAFE_GAP);
    else if (run.minGap >= KITE_THIN_GAP)
        score += THIN_COST + THIN_YARD_COST * (KITE_SAFE_GAP - run.minGap);
    else
        score += CAUGHT_COST + CAUGHT_SECOND_COST * std::max(0.0f, chase.horizon - run.caughtSecs);

    return score;
}

bool LegOnFloor(Position const& from, Position const& to)
{
    return OnPpFloor(to, ROUTE_ROOM_MARGIN) ||
           to.GetExactDist2d(ICC_PP_CENTER) <= from.GetExactDist2d(ICC_PP_CENTER) - ROUTE_INWARD;
}

bool PlanRoute(Chase const& chase, Run const& start, KiteRoute& route, Run& best)
{
    std::vector<std::vector<Run>> layers{{start}};
    while (layers.size() <= ROUTE_MAX_LEGS && layers.back().front().secs < chase.horizon)
    {
        std::vector<Run> const& runs = layers.back();
        std::vector<Run> next;
        next.reserve(runs.size() * ROUTE_HEADINGS);
        for (size_t index = 0; index < runs.size(); ++index)
            for (uint8 heading = 0; heading < ROUTE_HEADINGS; ++heading)
            {
                float const angle = 2.0f * PI_F * heading / ROUTE_HEADINGS;
                Position const to(runs[index].at.GetPositionX() + ROUTE_LEG * std::cos(angle),
                                  runs[index].at.GetPositionY() + ROUTE_LEG * std::sin(angle),
                                  ICC_PP_CENTER.GetPositionZ());
                if (!LegOnFloor(runs[index].at, to))
                    continue;

                Run run = runs[index];
                run.before = index;
                RunLeg(chase, run, to);
                run.score = Score(chase, run);
                next.push_back(run);
            }

        if (next.empty())
            break;

        std::sort(next.begin(), next.end(), [](Run const& a, Run const& b) { return a.score < b.score; });
        std::set<std::pair<int32, int32>> cells;
        std::vector<Run> kept;
        for (Run const& run : next)
        {
            std::pair<int32, int32> const cell{static_cast<int32>(std::lround(run.at.GetPositionX() / ROUTE_CELL)),
                                               static_cast<int32>(std::lround(run.at.GetPositionY() / ROUTE_CELL))};
            if (kept.size() < ROUTE_BEAM && cells.insert(cell).second)
                kept.push_back(run);
        }

        layers.push_back(std::move(kept));
    }

    if (layers.size() < 2)
        return false;

    best = layers.back().front();
    route.legs.clear();
    size_t index = 0;
    for (size_t layer = layers.size() - 1; layer > 0; --layer)
    {
        route.legs.push_back(layers[layer][index].at);
        index = layers[layer][index].before;
    }

    std::reverse(route.legs.begin(), route.legs.end());
    route.minGap = best.minGap;
    route.cost = best.cost;
    route.plannedMs = getMSTime();
    return true;
}

Run Follow(Chase const& chase, Run run, std::vector<Position> const& legs)
{
    for (Position const& leg : legs)
        RunLeg(chase, run, leg);

    return run;
}

bool RouteKept(Chase const& chase, Run const& start, KiteRoute const& route)
{
    if (route.legs.empty())
        return false;

    Run const run = Follow(chase, start, route.legs);
    return run.secs >= std::min(chase.horizon, ROUTE_COVER_SECS) && run.cost <= route.cost + ROUTE_COST_SLACK &&
           (run.minGap >= KITE_SAFE_GAP || run.minGap >= route.minGap - ROUTE_GAP_SLACK);
}

bool ReplanDue(KiteRoute const& route)
{
    return !route.plannedMs || getMSTimeDiff(route.plannedMs, getMSTime()) >= ROUTE_REPLAN_MS;
}

bool Safer(Run const& run, Run const& than)
{
    if (run.minGap >= KITE_SAFE_GAP)
        return than.minGap < KITE_SAFE_GAP;

    if (run.minGap >= KITE_THIN_GAP)
        return run.minGap >= than.minGap + ROUTE_GAP_SLACK;

    return run.caughtSecs > than.caughtSecs + ROUTE_LATER_SECS;
}

bool Clean(Run const& run, float gap) { return run.minGap >= gap && run.cost <= 0.0f; }

KiteRoute StoredRoute(PpState const& st, Player* bot, Creature* cloud)
{
    auto const stored = st.kiteRoutes.find(bot->GetGUID());
    if (stored == st.kiteRoutes.end() || stored->second.cloud != cloud->GetGUID())
    {
        KiteRoute fresh;
        fresh.cloud = cloud->GetGUID();
        return fresh;
    }

    KiteRoute route = stored->second;
    while (!route.legs.empty() && route.legs.front().GetExactDist2d(bot) <= ROUTE_ARRIVED)
        route.legs.erase(route.legs.begin());

    return route;
}

Run StartRun(Player* bot, Creature* cloud, KiteRoute const& route)
{
    Run start;
    start.at = bot->GetPosition();
    start.cloud = cloud->GetPosition();
    float const length = route.legs.empty() ? 0.0f : start.at.GetExactDist2d(route.legs.front());
    if (length > 0.1f)
    {
        start.dx = (route.legs.front().GetPositionX() - start.at.GetPositionX()) / length;
        start.dy = (route.legs.front().GetPositionY() - start.at.GetPositionY()) / length;
    }

    return start;
}

bool HoldsHere(Chase const& chase, Player* bot, Run const& start, KiteRoute& route)
{
    if (!PaceSlowed(chase.pace))
        return false;

    Spell* cast = bot->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    bool const casting = cast && cast->getState() == SPELL_STATE_PREPARING;
    if (!casting && BurstLeadSecs(chase.dangers, start.at, chase.speed) < KITE_CAST_SECS)
        return false;

    float const stay = casting ? (cast->GetCastTimeRemaining() + KITE_CAST_MARGIN_MS) / 1000.0f : KITE_STAY_SECS;
    Run idle = start;
    for (uint8 sample = 0; sample < ROUTE_SAMPLES; ++sample)
        Step(chase, idle, start.at, stay / ROUTE_SAMPLES);

    if (!Clean(idle, route.holding ? KITE_SAFE_GAP : KITE_WIDE_GAP) || !OnPpFloor(start.at))
        return false;

    float const excess = ReachExcess(chase, start.at);
    if (idle.secs >= chase.horizon)
        return excess <= 0.0f;

    if (!route.legs.empty() && Clean(Follow(chase, idle, route.legs), KITE_SAFE_GAP) && RouteKept(chase, idle, route))
        return excess <= 0.0f || ReachExcess(chase, route.legs.front()) >= excess;

    if (!ReplanDue(route))
        return false;

    KiteRoute planned;
    planned.cloud = route.cloud;
    Run after;
    if (!PlanRoute(chase, idle, planned, after))
        return false;

    bool const holds =
        Clean(after, KITE_SAFE_GAP) && (excess <= 0.0f || ReachExcess(chase, planned.legs.front()) >= excess);
    if (holds || !RouteKept(chase, start, route))
        route = planned;
    else
        route.plannedMs = planned.plannedMs;

    return holds;
}
}

bool IsPpKiter(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    return st && KiteCloud(*st, botAI->GetBot()) != nullptr;
}

bool IsPpSpreeHeld(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    return st && (KiteCloud(*st, botAI->GetBot()) ||
                  std::any_of(st->clouds.begin(), st->clouds.end(), &CloudRepicking));
}

char const* GetPpKiteBoost(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* cloud = st ? KiteCloud(*st, bot) : nullptr;
    if (!cloud || bot->GetExactDist2d(cloud) - cloud->GetCombatReach() > KITE_BOOST_YD ||
        bot->HasAura(NITRO_BOOSTS_SPEED_SPELL) || botAI->HasAura("sprint", bot) || botAI->HasAura("dash", bot))
        return nullptr;

    if (NitroBoostsReady(bot))
        return "nitro boosts";

    if (bot->getClass() == CLASS_ROGUE && botAI->CanCastSpell("sprint", bot))
        return "sprint";

    if (bot->GetShapeshiftForm() == FORM_CAT && botAI->CanCastSpell("dash", bot))
        return "dash";

    return nullptr;
}

bool UsePpKiteBoost(PlayerbotAI* botAI)
{
    char const* boost = GetPpKiteBoost(botAI);
    if (!boost)
        return false;

    if (!std::strcmp(boost, "nitro boosts"))
        return UseNitroBoosts(botAI->GetBot());

    return botAI->CastSpell(boost, botAI->GetBot());
}

bool GetPpKiteLeg(PlayerbotAI* botAI, Position& spot, char const*& branch, KiteRoute& route)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* cloud = st ? KiteCloud(*st, bot) : nullptr;
    if (!cloud)
        return false;

    Chase const chase = ChaseFor(*st, bot, cloud);
    route = StoredRoute(*st, bot, cloud);
    Run const start = StartRun(bot, cloud, route);
    if (HoldsHere(chase, bot, start, route))
    {
        route.holding = true;
        spot = start.at;
        branch = "hold";
        return true;
    }

    Run ahead = Follow(chase, start, route.legs);
    if (!RouteKept(chase, start, route))
    {
        if (!PlanRoute(chase, start, route, ahead))
        {
            branch = "none";
            return false;
        }
    }
    else if (ahead.minGap < KITE_SAFE_GAP && ReplanDue(route))
    {
        KiteRoute planned;
        planned.cloud = route.cloud;
        Run best;
        route.plannedMs = getMSTime();
        if (PlanRoute(chase, start, planned, best) && Safer(best, ahead))
        {
            route = planned;
            ahead = best;
        }
    }

    route.holding = false;
    spot = route.legs.front();
    branch = ahead.minGap >= KITE_SAFE_GAP ? "route" : "thin";
    return true;
}

bool IsPpKiteLegSafe(PlayerbotAI* botAI, Position const& spot)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* cloud = st ? KiteCloud(*st, bot) : nullptr;
    if (!cloud)
        return false;

    KiteRoute const route = StoredRoute(*st, bot, cloud);
    if (route.legs.empty() || route.legs.front().GetExactDist2d(spot) >= 0.5f)
        return false;

    Chase const chase = ChaseFor(*st, bot, cloud);
    Run const start = StartRun(bot, cloud, route);
    return RouteKept(chase, start, route) &&
           (!ReplanDue(route) || Follow(chase, start, route.legs).minGap >= KITE_SAFE_GAP);
}

int32 PpKiterCastSlackMs(PpState const& st, Player* kiter)
{
    Creature* cloud = KiteCloud(st, kiter);
    CloudPace const pace = cloud ? PaceOf(st, cloud) : CloudPace();
    if (!cloud || !PaceSlowed(pace))
        return 0;

    float const lead = BurstLeadSecs(DangersFor(st, kiter), kiter->GetPosition(), kiter->GetSpeed(MOVE_RUN));
    float const safe = std::min(SafeSecs(pace, kiter->GetExactDist2d(cloud)), lead);
    return std::max(0, static_cast<int32>(safe * 1000.0f) - KITE_CAST_MARGIN_MS);
}
}
