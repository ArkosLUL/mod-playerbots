/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenShadows.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "LastMovementValue.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

using namespace EncounterHelpers;

namespace IccBloodQueen
{
namespace
{
constexpr float LANE_CLEAR = SHADOW_RADIUS + 1.5f;
constexpr float LANE_STEP = 5.0f;
constexpr float LANE_REACHED = 3.0f;
constexpr float LANE_INNER_PENALTY = 6.0f;
constexpr float LANE_HER_RING = 8.0f;
constexpr float LANE_HER_PENALTY = 40.0f;
constexpr float LANE_BOOKED = 0.5f;
constexpr float DODGE_SWEEP = 15.0f;
constexpr float MELEE_KEEP = 3.0f;
constexpr float MIRROR_KEEP = 5.0f;

constexpr float DETOUR_SWEEP = 16.0f;
constexpr float DETOUR_MAX_EXTRA = 8.0f;
constexpr float DETOUR_REACHED = 2.0f;
constexpr float LINK_KEEP = 3.0f;
constexpr float LINK_MARGIN = 1.0f;
constexpr float LINK_EDGE = 0.5f;

bool IsShadowWalker(Player* member) { return IsCarrier(member) && !IsFrenzied(member); }

Position const* LanePoints(uint8 lane, int16& count)
{
    if (lane == 0)
    {
        count = static_cast<int16>(sizeof(ICC_BQL_LANE_OUTER) / sizeof(ICC_BQL_LANE_OUTER[0]));
        return ICC_BQL_LANE_OUTER;
    }

    count = static_cast<int16>(sizeof(ICC_BQL_LANE_INNER) / sizeof(ICC_BQL_LANE_INNER[0]));
    return ICC_BQL_LANE_INNER;
}

bool BookedOnLanePoint(LastMovement const& last)
{
    for (uint8 lane = 0; lane < 2; ++lane)
    {
        int16 count = 0;
        Position const* points = LanePoints(lane, count);
        for (int16 i = 0; i < count; ++i)
            if (std::fabs(last.lastMoveShort.GetPositionX() - points[i].GetPositionX()) <= LANE_BOOKED &&
                std::fabs(last.lastMoveShort.GetPositionY() - points[i].GetPositionY()) <= LANE_BOOKED)
                return true;
    }

    return false;
}

bool LanePointClear(BqlState const& st, Position const& point, ObjectGuid ignore = ObjectGuid::Empty)
{
    for (size_t i = 0; i < st.shadows.size(); ++i)
        if ((!ignore || st.shadowOwners[i] != ignore) && st.shadows[i].GetExactDist2d(point) < LANE_CLEAR)
            return false;

    return true;
}

float AuraLeftMs(Player* bot, uint32 spellId)
{
    Aura const* aura = bot->GetAura(spellId);
    return aura ? static_cast<float>(std::max(aura->GetDuration(), 0)) : 0.0f;
}

void TrailYards(Player* bot, float& dry, float& trail)
{
    float const speed = bot->GetSpeed(MOVE_RUN) / IN_MILLISECONDS;
    float const warningMs = AuraLeftMs(bot, SPELL_BQL_SHADOWS_WARNING);
    float trailMs = AuraLeftMs(bot, SPELL_BQL_SHADOWS_TRAIL);
    if (bot->HasAura(SPELL_BQL_SHADOWS_WARNING) && !bot->HasAura(SPELL_BQL_SHADOWS_TRAIL))
        if (SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_BQL_SHADOWS_TRAIL))
            trailMs = static_cast<float>(std::max(info->GetMaxDuration(), 0));

    dry = warningMs * speed;
    trail = trailMs * speed;
}

bool TrailCrossesHer(Player* bot, Position const& point, Position const& her, float walk, float dry)
{
    if (walk <= dry)
        return false;

    float const share = dry / walk;
    Position const wet(bot->GetPositionX() + share * (point.GetPositionX() - bot->GetPositionX()),
                       bot->GetPositionY() + share * (point.GetPositionY() - bot->GetPositionY()),
                       bot->GetPositionZ());
    return SegmentCrossesCircle(wet, point, HazardCircle(her, LANE_HER_RING));
}

bool PlanLane(BqlState const& st, Player* bot, Creature* queen, LanePlan& plan)
{
    float dry = 0.0f;
    float trail = 0.0f;
    TrailYards(bot, dry, trail);
    Position const her = queen->GetPosition();

    bool found = false;
    float bestScore = 0.0f;
    for (uint8 lane = 0; lane < 2; ++lane)
    {
        int16 count = 0;
        Position const* points = LanePoints(lane, count);
        std::vector<bool> clear(static_cast<size_t>(count));
        for (int16 i = 0; i < count; ++i)
            clear[i] = LanePointClear(st, points[i]);

        for (int16 entry = 0; entry < count; ++entry)
        {
            if (!clear[entry])
                continue;

            float const walk = bot->GetExactDist2d(points[entry]);
            float const wanted = std::max(0.0f, trail - std::max(0.0f, walk - dry));
            float const cost = walk + (lane ? LANE_INNER_PENALTY : 0.0f) +
                               (TrailCrossesHer(bot, points[entry], her, walk, dry) ? LANE_HER_PENALTY : 0.0f);
            for (int8 dir : {int8(1), int8(-1)})
            {
                float run = 0.0f;
                for (int16 k = entry + dir; k >= 0 && k < count && clear[k]; k += dir)
                    run += LANE_STEP;

                float const score = cost + 2.0f * std::max(0.0f, wanted - run);
                if (!found || score < bestScore)
                {
                    found = true;
                    bestScore = score;
                    plan.lane = lane;
                    plan.dir = dir;
                    plan.next = entry;
                }
            }
        }
    }

    return found;
}
}

void UpdateLane(BqlState& st, PlayerbotAI* botAI, Creature* queen)
{
    Player* bot = botAI->GetBot();
    ObjectGuid const guid = bot->GetGUID();
    if (!IsShadowWalker(bot) && st.lanes.count(guid))
    {
        LastMovement& last = botAI->GetAiObjectContext()->GetValue<LastMovement&>("last movement")->Get();
        if (last.msTime && last.priority == MovementPriority::MOVEMENT_FORCED && BookedOnLanePoint(last))
            last.clear();
    }

    if (!IsCarrier(bot))
    {
        st.lanes.erase(guid);
        if (st.curve.count(guid))
            st.curve.erase(guid);

        return;
    }

    auto itr = st.lanes.find(guid);
    bool replan = itr == st.lanes.end();
    if (!replan)
    {
        LanePlan& plan = itr->second;
        int16 count = 0;
        Position const* points = LanePoints(plan.lane, count);
        while (plan.next >= 0 && plan.next < count && bot->GetExactDist2d(points[plan.next]) <= LANE_REACHED)
            plan.next += plan.dir;

        replan = plan.next < 0 || plan.next >= count || !LanePointClear(st, points[plan.next], guid);
    }

    if (replan)
    {
        LanePlan plan;
        if (!PlanLane(st, bot, queen, plan))
        {
            st.lanes.erase(guid);
            if (st.curve.count(guid))
                st.curve.erase(guid);

            return;
        }

        st.lanes[guid] = plan;
    }

    LanePlan const& plan = st.lanes[guid];
    st.curve[guid] = static_cast<uint8>(plan.lane * 2 + (plan.dir > 0 ? 1 : 2));
}

void BreakCarrierCasts(std::vector<Player*> const& members)
{
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || !IsShadowWalker(member) || !member->IsMovementPreventedByCasting())
            continue;

        if (PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member))
            memberAI->RequestSpellInterrupt();
    }
}

bool IsBqlShadowCarrier(PlayerbotAI* botAI) { return IsBqlLive(botAI) && IsShadowWalker(botAI->GetBot()); }

bool GetBqlShadowsWalk(PlayerbotAI* botAI, Position& spot)
{
    BqlState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsShadowWalker(bot))
        return false;

    auto const itr = st->lanes.find(bot->GetGUID());
    if (itr == st->lanes.end())
        return false;

    int16 count = 0;
    Position const* points = LanePoints(itr->second.lane, count);
    if (itr->second.next < 0 || itr->second.next >= count)
        return false;

    spot = points[itr->second.next];
    return true;
}

bool IsBqlInShadow(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || OnSideDuty(bot))
        return false;

    bool const inside = InShadow(*st, bot->GetPosition(), SHADOW_TRIGGER);
    if (!inside)
        NoteDerived(bot, "bql.dodge", "none");

    return inside;
}

bool FindBqlDodgeSpot(PlayerbotAI* botAI, Position& spot)
{
    BqlState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return false;

    std::vector<HazardCircle> hazards;
    for (Position const& shadow : st->shadows)
        hazards.emplace_back(shadow, SHADOW_CLEAR);

    Unit* keep = nullptr;
    float reach = 0.0f;
    char const* kind = "clear";
    if (st->phase == IccBqlPhase::Ground)
    {
        Player* main = RoleOf(*st, bot) == TankRole::Mirror ? MainTank(*st, bot) : nullptr;
        Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
        if (main && main != bot)
        {
            keep = main;
            reach = MIRROR_KEEP;
            kind = "mirror";
        }
        else if (target && !PlayerbotAI::IsRanged(bot))
        {
            keep = target;
            reach = target->GetCombatReach() + MELEE_KEEP;
            kind = "melee";
        }
    }

    Position found;
    if (keep)
        found = FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  nullptr, [keep, reach](float x, float y)
                                                  { return keep->GetExactDist2d(x, y) <= reach; });

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
        found = FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP, nullptr);

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
    {
        NoteDerived(bot, "bql.dodge", "blocked");
        return false;
    }

    NoteDerived(bot, "bql.dodge", kind);
    spot = found;
    return true;
}

Position GetBqlWalkVia(PlayerbotAI* botAI, Position const& goal, Position const* held, bool* blocked)
{
    if (blocked)
        *blocked = false;

    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    Player* bot = botAI->GetBot();
    if (!st)
        return goal;

    std::vector<HazardCircle> crossings;
    std::vector<HazardCircle> spots;
    Position const from = bot->GetPosition();
    for (Position const& shadow : st->shadows)
    {
        spots.emplace_back(shadow, SHADOW_CLEAR);
        if (shadow.GetExactDist2d(from) >= SHADOW_TRIGGER && shadow.GetExactDist2d(goal) >= SHADOW_TRIGGER)
            crossings.emplace_back(shadow, SHADOW_TRIGGER);
    }

    size_t const shadowCrossings = crossings.size();
    Unit* victim = queen->GetVictim();
    if (victim && victim != bot && victim->IsPlayer() && RoleOf(*st, bot) != TankRole::Mirror)
    {
        Player* mirror = MirrorTank(*st, bot);
        float const room = std::min(victim->GetExactDist2d(from), victim->GetExactDist2d(goal)) - LINK_EDGE;
        float const wanted = mirror && mirror != victim ? victim->GetExactDist2d(mirror) + LINK_MARGIN : LINK_KEEP;
        float const keep = std::min(std::max(wanted, LINK_KEEP), room);
        if (keep >= LINK_KEEP)
        {
            spots.emplace_back(victim->GetPosition(), keep);
            crossings.emplace_back(victim->GetPosition(), keep);
        }
    }

    auto const clear = [&crossings](Position const& a, Position const& b)
    {
        return std::none_of(crossings.begin(), crossings.end(),
                            [&](HazardCircle const& shadow) { return SegmentCrossesCircle(a, b, shadow); });
    };

    if (held && bot->GetExactDist2d(*held) > DETOUR_REACHED && clear(from, *held) && clear(*held, goal))
        return *held;

    if (clear(from, goal))
    {
        NoteDerived(bot, "bql.detour", "none");
        return goal;
    }

    float const straight = from.GetExactDist2d(goal);
    Position const via = FindNearestPositionClearOfHazards(
        bot, spots, DETOUR_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f, &goal,
        [&](float x, float y)
        {
            Position const point(x, y, from.GetPositionZ());
            return from.GetExactDist2d(point) + point.GetExactDist2d(goal) <= straight + DETOUR_MAX_EXTRA &&
                   clear(from, point) && clear(point, goal);
        });

    if (via.GetPositionX() == 0.0f && via.GetPositionY() == 0.0f)
    {
        NoteDerived(bot, "bql.detour", "blocked");
        for (size_t i = 0; blocked && !*blocked && i < shadowCrossings; ++i)
            *blocked = SegmentCrossesCircle(from, goal, crossings[i]);

        return goal;
    }

    NoteDerived(bot, "bql.detour", "via");
    return via;
}
}
