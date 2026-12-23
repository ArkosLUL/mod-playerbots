/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IronAssemblyLastRune.h"

#include "CellImpl.h"
#include "DynamicObject.h"
#include "GameTime.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Group.h"
#include "IronAssemblyStands.h"
#include "IronAssemblyTanks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "Timer.h"
#include "UldHardMode.h"
#include "UldScripts.h"
#include "Unit.h"

#include <algorithm>
#include <cmath>
#include <list>
#include <string>
#include <vector>

namespace UldIronAssembly
{
namespace
{
constexpr uint32 IRON_ASSEMBLY_LAST_RUNE_ELECT_MS = 250;

std::vector<Position> IronAssemblyRunesOfDeathOutlasting(Player* bot, int32 waitMs)
{
    std::list<WorldObject*> found;
    Acore::AllWorldObjectsInRange check(bot, ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_SWEEP_RADIUS);
    Acore::WorldObjectListSearcher<Acore::AllWorldObjectsInRange> searcher(bot, found, check,
                                                                           GRID_MAP_TYPE_MASK_DYNAMICOBJECT);
    Cell::VisitObjects(bot, searcher, ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_SWEEP_RADIUS);

    std::vector<Position> runes;
    for (WorldObject* object : found)
    {
        DynamicObject* const rune = object->ToDynObject();
        if (rune && (rune->GetSpellId() == SPELL_RUNE_OF_DEATH_10_MAN ||
                     rune->GetSpellId() == SPELL_RUNE_OF_DEATH_25_MAN) &&
            rune->GetDuration() > waitMs)
            runes.push_back(rune->GetPosition());
    }

    return runes;
}

bool PickIronAssemblyMeltdownPoint(Player* bot, Position const& tank, Position& point)
{
    float const dx = ULDUAR_IRON_ASSEMBLY_ANCHOR.GetPositionX() - tank.GetPositionX();
    float const dy = ULDUAR_IRON_ASSEMBLY_ANCHOR.GetPositionY() - tank.GetPositionY();
    float const across =
        dx * dx + dy * dy < 0.25f ? ULDUAR_IRON_ASSEMBLY_MELTDOWN_POINT_BEARING : std::atan2(dy, dx);

    for (float radius : {30.0f, 34.0f, 38.0f, 42.0f})
    {
        for (int8 turn : {0, 1, -1, 2, -2, 3, -3, 4, -4})
        {
            point = IronAssemblyPositionAt(across + ULDUAR_IRON_ASSEMBLY_LAST_RUNE_HEADING_STEP * turn, radius);
            if (point.GetExactDist2d(tank.GetPositionX(), tank.GetPositionY()) >=
                    ULDUAR_IRON_ASSEMBLY_EMPOWERED_SPREAD_RING_RADIUS + ULDUAR_IRON_ASSEMBLY_MELTDOWN_CLEARANCE &&
                IronAssemblyOnFloor(bot, point.GetPositionX(), point.GetPositionY(), point.GetPositionZ()))
                return true;
        }
    }

    return false;
}

Position AlongIronAssemblyHeading(Position const& rune, float heading, float yards)
{
    return Position(rune.GetPositionX() + std::cos(heading) * yards, rune.GetPositionY() + std::sin(heading) * yards,
                    rune.GetPositionZ());
}

char const* PlaceIronAssemblyLastRune(Player* bot, Unit* steelbreaker, std::vector<Position> const& runesOfDeath,
                                      float heading, IronAssemblyLastRune& place)
{
    float const stop = steelbreaker->GetCombatReach() + DEFAULT_COMBAT_REACH + CONTACT_DISTANCE;
    Position const boss = AlongIronAssemblyHeading(place.rune, heading, ULDUAR_IRON_ASSEMBLY_LAST_RUNE_BOSS_OFFSET);
    place.heading = heading;
    place.pull =
        AlongIronAssemblyHeading(place.rune, heading, ULDUAR_IRON_ASSEMBLY_LAST_RUNE_BOSS_OFFSET - stop);
    place.tank = AlongIronAssemblyHeading(
        place.rune, heading, ULDUAR_IRON_ASSEMBLY_LAST_RUNE_BOSS_OFFSET + ULDUAR_IRON_ASSEMBLY_LAST_RUNE_TANK_GAP);

    if (!IsIronAssemblyPositionClearOfRunes(place.rune, runesOfDeath,
                                            ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_MIN_FROM_DEATH))
        return "death";

    for (Position const& spot : {place.pull, boss, place.tank})
        if (!IsIronAssemblyPositionClearOfRunes(spot, runesOfDeath, ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_ROUTE_RADIUS))
            return "death";

    if (place.tank.GetExactDist2d(&ULDUAR_IRON_ASSEMBLY_ANCHOR) > ULDUAR_IRON_ASSEMBLY_LAST_RUNE_MAX_FROM_ANCHOR)
        return "wall";

    for (Position const& spot : {place.pull, boss, place.tank})
        if (!IronAssemblyOnFloor(bot, spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ()))
            return "floor";

    if (!IronAssemblyFillsRing(bot, place.tank))
        return "ring";

    return PickIronAssemblyMeltdownPoint(bot, place.tank, place.meltdown) ? nullptr : "meltdown";
}

char const* PickIronAssemblyLastRunePlace(Player* bot, Unit* steelbreaker, std::vector<Position> const& runesOfDeath,
                                          IronAssemblyLastRune& place)
{
    if (IronAssemblyLastRuneLeftS(place) < ULDUAR_IRON_ASSEMBLY_LAST_RUNE_MIN_LEFT_S)
        return "late";

    float const dx = steelbreaker->GetPositionX() - place.rune.GetPositionX();
    float const dy = steelbreaker->GetPositionY() - place.rune.GetPositionY();
    float const home =
        dx * dx + dy * dy < 0.25f ? ULDUAR_IRON_ASSEMBLY_STEELBREAKER_BEARING : std::atan2(dy, dx);

    char const* reason = nullptr;
    for (int8 turn : {0, 1, -1, 2, -2, 3, -3, 4, -4, 5, -5, 6, -6, 7, -7, 8})
    {
        char const* const refusal = PlaceIronAssemblyLastRune(
            bot, steelbreaker, runesOfDeath, home + ULDUAR_IRON_ASSEMBLY_LAST_RUNE_HEADING_STEP * turn, place);
        if (!refusal)
            return nullptr;

        if (!reason)
            reason = refusal;
    }

    return reason;
}

void ElectIronAssemblyLastRune(IronAssemblyLastRune& place, PlayerbotAI* botAI, Player* bot, Unit* steelbreaker,
                               float molgeimPct)
{
    std::vector<Position> const runesOfDeath = IronAssemblyRunesOfDeathOutlasting(
        bot, static_cast<int32>(molgeimPct * ULDUAR_IRON_ASSEMBLY_LAST_RUNE_MOLGEIM_PCT_MS));
    std::vector<IronAssemblyPowerRune> runes = GetIronAssemblyScan(botAI).RunesOfPower();
    std::sort(runes.begin(), runes.end(),
              [](IronAssemblyPowerRune const& lhs, IronAssemblyPowerRune const& rhs)
              { return lhs.laidAt > rhs.laidAt; });

    IronAssemblyLastRune picked;
    std::string verdict = "none";
    for (IronAssemblyPowerRune const& rune : runes)
    {
        bool const same = place.taken && place.laidAt == rune.laidAt &&
                          place.rune.GetExactDist2d(rune.centre.GetPositionX(), rune.centre.GetPositionY()) < 1.0f;
        IronAssemblyLastRune next = same ? place : IronAssemblyLastRune();
        next.rune = rune.centre;
        next.laidAt = rune.laidAt;

        char const* const refusal =
            same ? PlaceIronAssemblyLastRune(bot, steelbreaker, runesOfDeath, place.heading, next)
                 : PickIronAssemblyLastRunePlace(bot, steelbreaker, runesOfDeath, next);
        if (refusal && verdict != "none")
            continue;

        verdict = std::string(refusal ? refusal : "take") + " " + RaidObs::DescribeDerived(rune.centre);
        if (refusal)
            continue;

        picked = next;
        picked.taken = true;
        verdict += " tank " + RaidObs::DescribeDerived(picked.tank) + " melt " +
                   RaidObs::DescribeDerived(picked.meltdown);
        break;
    }

    picked.electedAtMs = place.electedAtMs;
    place = picked;

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "ironassembly.lastrune", verdict);
}
}

static bool IronAssemblyAtLastRune(IronAssemblyLastRune const& place, Unit* steelbreaker)
{
    if (steelbreaker->GetExactDist2d(place.rune.GetPositionX(), place.rune.GetPositionY()) <=
        ULDUAR_IRON_ASSEMBLY_LAST_RUNE_ARRIVED)
        return true;

    Unit* const victim = steelbreaker->GetVictim();
    return victim && !steelbreaker->isMoving() && steelbreaker->IsWithinMeleeRange(victim) &&
           victim->GetExactDist2d(place.pull.GetPositionX(), place.pull.GetPositionY()) <=
               ULDUAR_IRON_ASSEMBLY_RUNE_PULL_TOLERANCE * 2.0f;
}

float IronAssemblyLastRuneLeftS(IronAssemblyLastRune const& place)
{
    return static_cast<float>(static_cast<int64>(place.laidAt) - GameTime::GetGameTime().count()) +
           ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_LIFETIME_S;
}

void UpdateIronAssemblyLastRune(IronAssemblyEncounterState& state, PlayerbotAI* botAI, Player* bot,
                                IronAssemblyTargets const& targets)
{
    IronAssemblyLastRune& place = state.lastRune;
    if (targets.AliveCount() == 3)
    {
        place = IronAssemblyLastRune();
        state.steelbreakerAloneAtMs = 0;
        return;
    }

    Unit* const steelbreaker = targets.steelbreaker;
    if (!steelbreaker)
        return;

    if (place.taken && !place.arrived && IronAssemblyAtLastRune(place, steelbreaker))
        place.arrived = true;

    if (IsSteelbreakerEmpowered(botAI, targets.steelbreaker, targets.molgeim, targets.brundir))
    {
        if (!state.steelbreakerAloneAtMs)
            state.steelbreakerAloneAtMs = std::max<uint32>(getMSTime(), 1);

        return;
    }

    if (targets.brundir || !targets.molgeim ||
        targets.molgeim->GetHealthPct() > ULDUAR_IRON_ASSEMBLY_LAST_RUNE_MOLGEIM_PCT || !PlayerbotAI::IsTank(bot) ||
        steelbreaker->GetVictim() != bot || IronAssemblyAssignedBoss(botAI, bot) != steelbreaker)
        return;

    if (place.electedAtMs && GetMSTimeDiffToNow(place.electedAtMs) < IRON_ASSEMBLY_LAST_RUNE_ELECT_MS)
        return;

    place.electedAtMs = std::max<uint32>(getMSTime(), 1);
    ElectIronAssemblyLastRune(place, botAI, bot, steelbreaker, targets.molgeim->GetHealthPct());
}

IronAssemblyLastRune const* IronAssemblyHeldPlace(Player const* bot)
{
    IronAssemblyEncounterState const* state = IronAssemblyStateOf(bot);
    return state && state->lastRune.taken ? &state->lastRune : nullptr;
}

bool TryGetIronAssemblyLastRuneTankSpot(Player const* bot, Unit* boss, IronAssemblyLastRuneTankSpot& tank)
{
    IronAssemblyLastRune const* const place =
        boss && boss->GetEntry() == NPC_STEELBREAKER ? IronAssemblyHeldPlace(bot) : nullptr;
    if (!place)
        return false;

    tank.backpedal = boss->GetVictim() == bot && !place->arrived && IronAssemblyLastRuneLeftS(*place) > 0.0f;
    tank.spot = tank.backpedal ? place->pull : place->tank;
    if (tank.backpedal)
        tank.tolerance = ULDUAR_IRON_ASSEMBLY_RUNE_PULL_TOLERANCE;

    return true;
}

bool IronAssemblyHealerWaits(Player* bot)
{
    IronAssemblyEncounterState const* state = IronAssemblyStateOf(bot);
    Group* group = bot->GetGroup();
    if (!group || !state || !state->lastRune.taken || !state->steelbreakerAloneAtMs || !PlayerbotAI::IsHeal(bot))
        return false;

    uint32 ahead = 0;
    uint32 const instanceId = bot->GetInstanceId();
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member != bot && IronAssemblyMemberCounts(member, instanceId) && PlayerbotAI::IsHeal(member) &&
            member->GetGUID() < bot->GetGUID())
            ++ahead;
    }

    return GetMSTimeDiffToNow(state->steelbreakerAloneAtMs) < ahead * ULDUAR_IRON_ASSEMBLY_LAST_RUNE_HEALER_STEP_MS;
}
}
