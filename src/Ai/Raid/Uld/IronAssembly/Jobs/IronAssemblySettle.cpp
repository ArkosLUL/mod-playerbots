/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IronAssemblySettle.h"

#include "IronAssemblyFocus.h"
#include "IronAssemblyStands.h"
#include "IronAssemblyState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Timer.h"
#include "UldScripts.h"
#include "Unit.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace UldIronAssembly
{
namespace
{
constexpr uint32 IRON_ASSEMBLY_STAND_STALE_MS = 1000;
constexpr uint32 IRON_ASSEMBLY_STAND_RETRY_MS = 500;

enum class StandFit : uint8
{
    Stay,
    Keep,
    Reach,
    Best,
};

struct IronAssemblyReachOf
{
    Unit* unit;
    float yards;
};

float RuneOfDeathGap(StandFit fit)
{
    switch (fit)
    {
        case StandFit::Stay:
            return ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_DANGER_RADIUS;
        case StandFit::Keep:
            return ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_ROUTE_RADIUS;
        default:
            return ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_CLEARANCE;
    }
}

float StandSlack(StandFit fit)
{
    return fit == StandFit::Reach || fit == StandFit::Best ? ULDUAR_IRON_ASSEMBLY_STAND_REACH_SLACK : 0.0f;
}

bool IronAssemblySeenFrom(Player* bot, Unit* unit, Position const& place)
{
    return unit->IsWithinLOS(place.GetPositionX(), place.GetPositionY(),
                             place.GetPositionZ() + bot->GetCollisionHeight() - unit->GetCollisionHeight());
}

template <class Fits>
bool SweepIronAssemblyStand(Player* bot, Position const& prefer, StandFit fit, Fits const& fits, Position& goal)
{
    for (float walk = ULDUAR_IRON_ASSEMBLY_ESCAPE_SWEEP_STEP; walk <= ULDUAR_IRON_ASSEMBLY_STAND_SEARCH_RADIUS;
         walk += ULDUAR_IRON_ASSEMBLY_ESCAPE_SWEEP_STEP)
    {
        bool found = false;
        float best = 0.0f;
        for (float bearing = 0.0f; bearing < 2.0f * static_cast<float>(M_PI);
             bearing += ULDUAR_IRON_ASSEMBLY_ESCAPE_SWEEP_ANGLE_STEP)
        {
            Position const place(bot->GetPositionX() + std::cos(bearing) * walk,
                                 bot->GetPositionY() + std::sin(bearing) * walk,
                                 ULDUAR_IRON_ASSEMBLY_ANCHOR.GetPositionZ());
            float const toPrefer = place.GetExactDist2d(prefer.GetPositionX(), prefer.GetPositionY());
            if ((found && toPrefer >= best) ||
                place.GetExactDist2d(&ULDUAR_IRON_ASSEMBLY_ANCHOR) > ULDUAR_IRON_ASSEMBLY_STAND_MAX_FROM_ANCHOR ||
                !fits(place, fit) ||
                !IronAssemblyOnFloor(bot, place.GetPositionX(), place.GetPositionY(), place.GetPositionZ()))
                continue;

            goal = place;
            best = toPrefer;
            found = true;
        }

        if (found)
            return true;
    }

    return false;
}

template <class Fits>
IronAssemblyStandState SettleIronAssemblyStand(Player* bot, IronAssemblyStand& stand, Position const& prefer,
                                               Fits const& fits, Position& goal)
{
    uint32 const lastMs = stand.atMs;
    if (!FreshThisTick(stand.atMs))
    {
        if (getMSTimeDiff(lastMs, stand.atMs) > IRON_ASSEMBLY_STAND_STALE_MS)
            stand.state = IronAssemblyStandState::Hold;

        Position const here = bot->GetPosition();
        bool const walking = stand.state == IronAssemblyStandState::Walk &&
                             here.GetExactDist2d(stand.goal.GetPositionX(), stand.goal.GetPositionY()) >
                                 ULDUAR_IRON_ASSEMBLY_STAND_TOLERANCE &&
                             !fits(here, StandFit::Reach) && fits(stand.goal, StandFit::Keep);

        if (!walking && fits(here, StandFit::Stay))
            stand.state = IronAssemblyStandState::Hold;
        else if (!walking && (stand.state != IronAssemblyStandState::Nowhere ||
                              getMSTimeDiff(stand.sweptAtMs, stand.atMs) > IRON_ASSEMBLY_STAND_RETRY_MS))
        {
            stand.sweptAtMs = stand.atMs;
            stand.state = SweepIronAssemblyStand(bot, prefer, StandFit::Best, fits, stand.goal) ||
                                  SweepIronAssemblyStand(bot, prefer, StandFit::Reach, fits, stand.goal)
                              ? IronAssemblyStandState::Walk
                              : IronAssemblyStandState::Nowhere;
        }
    }

    goal = stand.goal;
    return stand.state;
}

void GatherIronAssemblyCasterReach(PlayerbotAI* botAI, Player* bot, Unit* focus,
                                   std::vector<IronAssemblyReachOf>& reaches)
{
    if (!PlayerbotAI::IsHeal(bot))
    {
        if (focus)
            reaches.push_back(
                {focus, sPlayerbotAIConfig.SpellDistance + focus->GetCombatReach() + bot->GetCombatReach()});
        return;
    }

    IronAssemblyTargets targets;
    GatherIronAssemblyTargets(botAI, targets);
    for (Unit* member : {targets.steelbreaker, targets.molgeim, targets.brundir})
    {
        Unit* const victim = member ? member->GetVictim() : nullptr;
        Player* const tank = victim ? victim->ToPlayer() : nullptr;
        if (tank && PlayerbotAI::IsTank(tank))
            reaches.push_back(
                {tank, ULDUAR_IRON_ASSEMBLY_HEALER_REACH + tank->GetCombatReach() + bot->GetCombatReach()});
    }
}
}

bool IronAssemblyOpensOnStack(PlayerbotAI* botAI, Player* bot, Position const& stack)
{
    IronAssemblyTargets targets;
    GatherIronAssemblyTargets(botAI, targets);
    IronAssemblyEncounterState const* state = IronAssemblyStateOf(bot);
    IronAssemblyStand& stand = GetIronAssemblyScan(botAI).casterStand;
    if (targets.AliveCount() < 3 || !state || !state->engagedAtMs || stand.openedFor == state->engagedAtMs ||
        GetMSTimeDiffToNow(state->engagedAtMs) >= ULDUAR_IRON_ASSEMBLY_OPENING_MS)
        return false;

    if (bot->GetExactDist2d(stack.GetPositionX(), stack.GetPositionY()) > ULDUAR_IRON_ASSEMBLY_SLOT_TOLERANCE)
        return true;

    stand.openedFor = state->engagedAtMs;
    return false;
}

IronAssemblyStandState SettleIronAssemblyCaster(PlayerbotAI* botAI, Player* bot, Position& goal)
{
    IronAssemblyScan& scan = GetIronAssemblyScan(botAI);
    std::vector<Position> const runes = scan.RunesOfDeath();
    Unit* const focus = IronAssemblyFocusTarget(botAI);
    Unit* const brundir = GetIronAssemblyMember(botAI, NPC_BRUNDIR);
    bool const tendrils = brundir && IronAssemblyTendrilsActive(brundir);
    float storm = 0.0f;
    if (tendrils)
        storm = ULDUAR_IRON_ASSEMBLY_TENDRILS_CLEARANCE;
    else if (brundir && IronAssemblyOverloadActive(brundir))
        storm = ULDUAR_IRON_ASSEMBLY_OVERLOAD_CLEARANCE;

    std::vector<IronAssemblyReachOf> reaches;
    GatherIronAssemblyCasterReach(botAI, bot, tendrils && focus == brundir ? nullptr : focus, reaches);

    auto const fits = [&](Position const& place, StandFit fit)
    {
        if (!IsIronAssemblyPositionClearOfRunes(place, runes, RuneOfDeathGap(fit)))
            return false;

        for (IronAssemblyReachOf const& reach : reaches)
            if (reach.unit->GetExactDist2d(place.GetPositionX(), place.GetPositionY()) >
                reach.yards - StandSlack(fit))
                return false;

        float const clear = fit == StandFit::Best ? std::max(storm, ULDUAR_IRON_ASSEMBLY_OVERLOAD_CLEARANCE) : storm;
        if (brundir && brundir->GetExactDist2d(place.GetPositionX(), place.GetPositionY()) < clear)
            return false;

        if (fit == StandFit::Best && focus &&
            focus->GetExactDist2d(place.GetPositionX(), place.GetPositionY()) <
                focus->GetCombatReach() + ULDUAR_IRON_ASSEMBLY_STAND_BOSS_GAP)
            return false;

        return std::all_of(reaches.begin(), reaches.end(), [&](IronAssemblyReachOf const& reach)
                           { return IronAssemblySeenFrom(bot, reach.unit, place); });
    };

    Position prefer = focus ? focus->GetPosition() : ULDUAR_IRON_ASSEMBLY_ANCHOR;
    return SettleIronAssemblyStand(bot, scan.casterStand, prefer, fits, goal);
}

IronAssemblyStandState SettleIronAssemblyMolgeimTank(PlayerbotAI* botAI, Player* bot, Unit* molgeim, Position& goal)
{
    IronAssemblyScan& scan = GetIronAssemblyScan(botAI);
    std::vector<Position> const runes = scan.RunesOfDeath();
    std::vector<IronAssemblyPowerRune> const powers = scan.RunesOfPower();
    Unit* const steelbreaker = GetIronAssemblyMember(botAI, NPC_STEELBREAKER);
    Unit* const brundir = GetIronAssemblyMember(botAI, NPC_BRUNDIR);

    Position casters;
    bool const anyCaster = scan.CastersAt(casters);
    float const trail = molgeim->GetCombatReach() + DEFAULT_COMBAT_REACH + CONTACT_DISTANCE;

    auto const bossAt = [&](Position const& place)
    {
        float const dx = molgeim->GetPositionX() - place.GetPositionX();
        float const dy = molgeim->GetPositionY() - place.GetPositionY();
        float const gap = std::sqrt(dx * dx + dy * dy);
        float const scale = gap > trail ? trail / gap : 1.0f;
        return Position(place.GetPositionX() + dx * scale, place.GetPositionY() + dy * scale, place.GetPositionZ());
    };

    auto const fits = [&](Position const& place, StandFit fit)
    {
        Position const boss = bossAt(place);
        if (!IsIronAssemblyPositionClearOfRunes(place, runes, RuneOfDeathGap(fit)) ||
            !IsIronAssemblyPositionClearOfRunes(
                boss, runes, std::max(RuneOfDeathGap(fit), ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_ROUTE_RADIUS)))
            return false;

        for (IronAssemblyPowerRune const& power : powers)
            if (power.centre.GetExactDist2d(boss.GetPositionX(), boss.GetPositionY()) <
                ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_BOSS_OFFSET + StandSlack(fit))
                return false;

        bool const picking = fit == StandFit::Reach || fit == StandFit::Best;
        if (anyCaster && casters.GetExactDist2d(boss.GetPositionX(), boss.GetPositionY()) >
                             (picking ? ULDUAR_IRON_ASSEMBLY_MOLGEIM_CASTER_PICK
                                      : ULDUAR_IRON_ASSEMBLY_MOLGEIM_CASTER_REACH))
            return false;

        if (fit != StandFit::Best)
            return true;

        return (!steelbreaker || steelbreaker->GetExactDist2d(boss.GetPositionX(), boss.GetPositionY()) >=
                                     ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_OWNER_RADIUS) &&
               (!brundir || brundir->GetExactDist2d(boss.GetPositionX(), boss.GetPositionY()) >=
                                ULDUAR_IRON_ASSEMBLY_OVERLOAD_CLEARANCE);
    };

    return SettleIronAssemblyStand(bot, scan.tankStand, anyCaster ? casters : molgeim->GetPosition(), fits, goal);
}
}
