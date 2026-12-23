/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazorscalePositions.h"

#include "AiObjectContext.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Group.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RazorscaleCommon.h"
#include "RtiTargetValue.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <list>
#include <vector>

using namespace EncounterHelpers;

namespace UldRazorscale
{
namespace
{

bool GetRazorscaleLandingStance(Unit* boss, Position& stance)
{
    using Helper = RazorscaleBossHelper;

    if (!Helper::IsGroundPhaseFor(boss))
    {
        stance.Relocate(Helper::RAZORSCALE_LANDING_X, Helper::RAZORSCALE_LANDING_Y, Helper::RAZORSCALE_LANDING_Z,
                        Helper::RAZORSCALE_LANDING_FACING);
        return true;
    }

    if (boss->GetExactDist2d(Helper::RAZORSCALE_LANDING_X, Helper::RAZORSCALE_LANDING_Y) >
        Helper::RAZORSCALE_LANDING_TOLERANCE)
        return false;

    stance = boss->GetPosition();
    return true;
}

bool IsOnRazorscaleStand(Player* bot, Position const& stance)
{
    float const distance = bot->GetExactDist2d(&stance);
    return distance >= RazorscaleBossHelper::RAZORSCALE_STAND_MIN &&
           distance <= RazorscaleBossHelper::RAZORSCALE_STAND_MAX &&
           !stance.HasInArc(RazorscaleBossHelper::FLAME_BREATH_CONE, bot);
}

float RazorscaleStackSlotAngle(Player* bot)
{
    Group* group = bot->GetGroup();
    uint32 const members = group ? group->GetMembersCount() : 0;
    if (!members)
        return 0.0f;

    uint32 index = 0;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next(), ++index)
        if (ref->GetSource() == bot)
            return 2.0f * static_cast<float>(M_PI) * static_cast<float>(index) / static_cast<float>(members);

    return 0.0f;
}

std::vector<HazardCircle> CollectFlamesOnTheWay(Player* bot, float x, float y, float radius)
{
    using Helper = RazorscaleBossHelper;

    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, Helper::UNIT_DEVOURING_FLAME,
                                        bot->GetExactDist2d(x, y) + radius + Helper::DEVOURING_FLAME_CLEAR_RADIUS +
                                            Helper::DEVOURING_FLAME_STAND_MARGIN);

    std::vector<HazardCircle> flames;
    for (Creature* flame : found)
    {
        if (!flame || !flame->IsAlive())
            continue;

        flames.emplace_back(flame->GetPosition(), Helper::DEVOURING_FLAME_CLEAR_RADIUS + bot->GetObjectSize() +
                                                      flame->GetObjectSize());
    }

    return flames;
}

bool IsFouledByFlames(Player* bot, Position const& candidate, std::vector<HazardCircle> const& flames)
{
    Position const from = bot->GetPosition();
    return std::any_of(flames.begin(), flames.end(),
        [&](HazardCircle const& flame)
        {
            return candidate.GetExactDist2d(flame.first.GetPositionX(), flame.first.GetPositionY()) <
                       flame.second + RazorscaleBossHelper::DEVOURING_FLAME_STAND_MARGIN ||
                   SegmentCrossesCircle(from, candidate, flame);
        });
}

bool FindRazorscaleStand(Player* bot, Position const& stance, Position& spot)
{
    using Helper = RazorscaleBossHelper;

    float const x = stance.GetPositionX();
    float const y = stance.GetPositionY();
    std::vector<HazardCircle> const flames = CollectFlamesOnTheWay(bot, x, y, Helper::RAZORSCALE_STAND_RADIUS);

    float best = std::numeric_limits<float>::max();
    for (int i = 0; i < Helper::RAZORSCALE_STANDS; ++i)
    {
        float const angle = stance.GetOrientation() + Helper::RAZORSCALE_STAND_FIRST_BEARING +
                            static_cast<float>(i) * Helper::RAZORSCALE_STAND_STEP;
        Position const candidate(x + std::cos(angle) * Helper::RAZORSCALE_STAND_RADIUS,
                                 y + std::sin(angle) * Helper::RAZORSCALE_STAND_RADIUS, stance.GetPositionZ());

        float const distance = bot->GetExactDist2d(&candidate);
        if (distance >= best || IsFouledByFlames(bot, candidate, flames))
            continue;

        best = distance;
        spot = candidate;
    }

    return best < std::numeric_limits<float>::max();
}

bool FindRazorscaleStackSpot(Player* bot, Position& spot)
{
    constexpr float x = RazorscaleBossHelper::RAZORSCALE_ARENA_CENTER_X;
    constexpr float y = RazorscaleBossHelper::RAZORSCALE_ARENA_CENTER_Y;
    constexpr float radius = RazorscaleBossHelper::RAZORSCALE_RANGED_STACK_RADIUS;

    std::vector<HazardCircle> const flames = CollectFlamesOnTheWay(bot, x, y, radius);
    float const slot = RazorscaleStackSlotAngle(bot);

    constexpr int TURN_STEPS = 6;
    constexpr float TURN_STEP = static_cast<float>(M_PI) / 12.0f;
    for (int i = 0; i <= TURN_STEPS; ++i)
    {
        for (float sign : {1.0f, -1.0f})
        {
            if (i == 0 && sign < 0.0f)
                continue;

            float const angle = slot + sign * static_cast<float>(i) * TURN_STEP;
            Position const candidate(x + std::cos(angle) * radius, y + std::sin(angle) * radius, bot->GetPositionZ());

            if (!IsFouledByFlames(bot, candidate, flames))
            {
                spot = candidate;
                return true;
            }
        }
    }

    return false;
}

}

bool IsRazorscaleRangedMoveDue(Player* bot, Unit* boss)
{
    Position stance;
    if (GetRazorscaleLandingStance(boss, stance))
        return !IsOnRazorscaleStand(bot, stance);

    return bot->GetDistance2d(RazorscaleBossHelper::RAZORSCALE_ARENA_CENTER_X,
                              RazorscaleBossHelper::RAZORSCALE_ARENA_CENTER_Y) >
           RazorscaleBossHelper::RAZORSCALE_RANGED_STACK_RADIUS;
}

bool FindRazorscaleRangedSpot(Player* bot, Unit* boss, Position& spot)
{
    Position stance;
    return GetRazorscaleLandingStance(boss, stance) ? FindRazorscaleStand(bot, stance, spot)
                                                    : FindRazorscaleStackSpot(bot, spot);
}

bool IsRazorscaleFlyingAlone(PlayerbotAI* botAI)
{
    AiObjectContext* context = botAI->GetAiObjectContext();
    Unit* boss = GetRazorscaleScan(botAI).Boss();
    if (!boss)
        return false;

    if (boss->GetPositionZ() < RazorscaleBossHelper::RAZORSCALE_FLYING_Z_THRESHOLD)
        return false;

    GuidVector attackers = context->GetValue<GuidVector>("attackers")->Get();
    if (attackers.empty())
        return true;

    std::vector<Unit*> dark_rune_adds;

    for (ObjectGuid const& guid : attackers)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit)
            continue;

        uint32 entry = unit->GetEntry();

        if (entry == RazorscaleBossHelper::UNIT_DARK_RUNE_WATCHER ||
            entry == RazorscaleBossHelper::UNIT_DARK_RUNE_GUARDIAN ||
            entry == RazorscaleBossHelper::UNIT_DARK_RUNE_SENTINEL)
            dark_rune_adds.push_back(unit);
    }

    return dark_rune_adds.empty();
}

bool IsRazorscaleLanded(PlayerbotAI* botAI)
{
    Unit* boss = GetRazorscaleScan(botAI).Boss();
    if (!boss)
        return false;

    return boss->GetPositionZ() < RazorscaleBossHelper::RAZORSCALE_FLYING_Z_THRESHOLD;
}

bool IsRazorscaleArenaHoldDue(PlayerbotAI* botAI, Player* bot)
{
    AiObjectContext* context = botAI->GetAiObjectContext();
    Unit* boss = GetRazorscaleScan(botAI).Boss();
    if (!boss)
        return false;

    if (boss->GetPositionZ() >= RazorscaleBossHelper::RAZORSCALE_FLYING_Z_THRESHOLD)
    {
        if (bot->GetDistance2d(RazorscaleBossHelper::RAZORSCALE_ARENA_CENTER_X,
                               RazorscaleBossHelper::RAZORSCALE_ARENA_CENTER_Y) >
            RazorscaleBossHelper::RAZORSCALE_ARENA_RADIUS + RazorscaleBossHelper::RAZORSCALE_ARENA_LEASH_MARGIN)
            return true;

        if (!PlayerbotAI::IsTank(bot))
            return false;

        Group* group = bot->GetGroup();
        if (!group)
            return false;

        ObjectGuid currentMoonTarget = group->GetTargetIcon(RtiTargetValue::moonIndex);
        if (currentMoonTarget == boss->GetGUID())
            return false;

        Unit* mainTankUnit = AI_VALUE(Unit*, "main tank");
        Player* mainTank = mainTankUnit ? mainTankUnit->ToPlayer() : nullptr;

        if (mainTankUnit == bot)
            return true;

        if (mainTank && !GET_PLAYERBOT_AI(mainTank))
        {
            for (int i = 0; i < RazorscaleBossHelper::RAZORSCALE_ASSIST_TANK_SLOTS; ++i)
                if (PlayerbotAI::IsAssistTankOfIndex(bot, i) && GET_PLAYERBOT_AI(bot))
                    return true;
        }
    }

    return false;
}

bool IsRazorscaleGroundedMoveDue(PlayerbotAI* botAI, Player* bot)
{
    Unit* boss = GetRazorscaleScan(botAI).Boss();
    if (!boss || !boss->IsAlive() || boss->GetPositionZ() > RazorscaleBossHelper::RAZORSCALE_FLYING_Z_THRESHOLD)
        return false;

    if (PlayerbotAI::IsMainTank(bot))
    {
        Group* group = bot->GetGroup();
        if (!group)
            return false;

        ObjectGuid currentMoonTarget = group->GetTargetIcon(RtiTargetValue::moonIndex);

        return currentMoonTarget == boss->GetGUID();
    }

    if (PlayerbotAI::IsTank(bot) && !PlayerbotAI::IsMainTank(bot))
    {
        Group* group = bot->GetGroup();
        if (!group)
            return false;

        Player* mainTank = nullptr;
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        {
            Player* member = ref->GetSource();
            if (member && PlayerbotAI::IsMainTank(member))
            {
                mainTank = member;
                break;
            }
        }

        if (mainTank)
        {
            constexpr float maxDistance = 2.0f;
            float distanceToMainTank = bot->GetDistance2d(mainTank);
            return (distanceToMainTank > maxDistance);
        }
    }

    if (PlayerbotAI::IsMelee(bot))
        return false;

    return PlayerbotAI::IsRanged(bot) && IsRazorscaleRangedMoveDue(bot, boss);
}
}
