/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IronAssemblyTanks.h"

#include "Group.h"
#include "IronAssemblyLastRune.h"
#include "IronAssemblyFocus.h"
#include "IronAssemblySettle.h"
#include "IronAssemblyStands.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "ThreatManager.h"
#include "UldHardMode.h"
#include "UldScripts.h"
#include "Unit.h"

#include <algorithm>
#include <cmath>

namespace UldIronAssembly
{
namespace
{
void GatherIronAssemblyTankOrder(IronAssemblyTargets const& targets, std::vector<Unit*>& bosses)
{
    if (targets.brundir)
        bosses.push_back(targets.brundir);
    if (targets.steelbreaker)
        bosses.push_back(targets.steelbreaker);
    if (targets.molgeim)
        bosses.push_back(targets.molgeim);
}
}

void GatherIronAssemblyTanks(PlayerbotAI* botAI, Player* bot, std::vector<Player*>& tanks)
{
    Group* group = bot->GetGroup();
    if (!group)
        return;

    uint32 const instanceId = bot->GetInstanceId();
    Unit* steelbreaker = GetIronAssemblyMember(botAI, NPC_STEELBREAKER);

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (IronAssemblyMemberCounts(member, instanceId) && GET_PLAYERBOT_AI(member) &&
            PlayerbotAI::IsTank(member) && !IronAssemblySwappedOut(member, steelbreaker))
            tanks.push_back(member);
    }

    std::sort(tanks.begin(), tanks.end(),
              [](Player* lhs, Player* rhs) { return lhs->GetGUID() < rhs->GetGUID(); });
}

static Unit* DeriveIronAssemblyAssignedBoss(PlayerbotAI* botAI, Player* bot, char const*& how)
{
    std::vector<Player*> tanks;
    GatherIronAssemblyTanks(botAI, bot, tanks);

    size_t rank = tanks.size();
    for (size_t i = 0; i < tanks.size(); ++i)
        if (tanks[i] == bot)
            rank = i;

    if (rank >= tanks.size())
    {
        how = "none:nobottank";
        return nullptr;
    }

    IronAssemblyTargets targets;
    GatherIronAssemblyTargets(botAI, targets);

    if (IsSteelbreakerEmpowered(botAI, targets.steelbreaker, targets.molgeim, targets.brundir) &&
        targets.steelbreaker)
    {
        if (rank < 2)
        {
            how = "swap";
            return targets.steelbreaker;
        }

        how = "none:surplus";
        return nullptr;
    }

    std::vector<Unit*> bosses;
    GatherIronAssemblyTankOrder(targets, bosses);
    if (bosses.empty())
    {
        how = "none:nobosses";
        return nullptr;
    }

    if (tanks.size() == 2 && bosses.size() > 2 && rank == 1)
    {
        Unit* focus = IronAssemblyFocusTarget(botAI);
        if (focus && focus != targets.brundir)
        {
            how = "focus";
            return focus;
        }
    }

    if (rank >= bosses.size())
    {
        how = "none:surplus";
        return nullptr;
    }

    Unit* boss = bosses[rank];
    switch (boss->GetEntry())
    {
        case NPC_BRUNDIR:
            how = "brundir";
            break;
        case NPC_STEELBREAKER:
            how = "steelbreaker";
            break;
        case NPC_MOLGEIM:
            how = "molgeim";
            break;
        default:
            how = "member";
            break;
    }

    return boss;
}

Unit* IronAssemblyAssignedBoss(PlayerbotAI* botAI, Player* bot)
{
    if (!botAI || !bot || !PlayerbotAI::IsTank(bot))
        return nullptr;

    char const* how = "none:nobosses";
    Unit* boss = DeriveIronAssemblyAssignedBoss(botAI, bot, how);

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "ironassembly.tank",
                             boss ? RaidObs::DescribeAssignment(boss->GetGUID()) + " " + how : how);

    return boss;
}

Unit* IronAssemblyUnheldMemberToTaunt(PlayerbotAI* botAI, Player* bot)
{
    if (!botAI || !bot || !PlayerbotAI::IsTank(bot) || !IronAssemblyFormationActive(botAI))
        return nullptr;

    std::vector<Player*> tanks;
    GatherIronAssemblyTanks(botAI, bot, tanks);
    if (tanks.size() != 2 || tanks.front() != bot)
        return nullptr;

    IronAssemblyTargets targets;
    GatherIronAssemblyTargets(botAI, targets);
    if (targets.AliveCount() != 3)
        return nullptr;

    char const* how = nullptr;
    Unit* const own = DeriveIronAssemblyAssignedBoss(botAI, tanks[0], how);
    Unit* const partner = DeriveIronAssemblyAssignedBoss(botAI, tanks[1], how);

    for (Unit* member : {targets.steelbreaker, targets.molgeim, targets.brundir})
    {
        if (member == own || member == partner)
            continue;

        Unit* const victim = member->GetVictim();
        Player* const holder = victim ? victim->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        if (!holder || holder == bot || holder->GetGroup() != bot->GetGroup())
            return nullptr;

        return victim == holder && PlayerbotAI::IsTank(holder) ? nullptr : member;
    }

    return nullptr;
}

bool IronAssemblyDesignedTankSpot(Unit* boss, Position& spot, float& bearing)
{
    if (!boss)
        return false;

    float radius = 0.0f;
    switch (boss->GetEntry())
    {
        case NPC_BRUNDIR:
            bearing = ULDUAR_IRON_ASSEMBLY_BRUNDIR_BEARING;
            radius = ULDUAR_IRON_ASSEMBLY_BRUNDIR_RADIUS;
            break;
        case NPC_STEELBREAKER:
            bearing = ULDUAR_IRON_ASSEMBLY_STEELBREAKER_BEARING;
            radius = ULDUAR_IRON_ASSEMBLY_MELEE_BOSS_RADIUS;
            break;
        case NPC_MOLGEIM:
            bearing = ULDUAR_IRON_ASSEMBLY_MOLGEIM_BEARING;
            radius = ULDUAR_IRON_ASSEMBLY_MELEE_BOSS_RADIUS;
            break;
        default:
            return false;
    }

    spot = IronAssemblyPositionAt(bearing, radius);
    return true;
}

static bool TryGetIronAssemblyRaidRune(PlayerbotAI* botAI, Unit* boss, Position& rune, float& gap)
{
    IronAssemblySoakRune soak;
    if (!boss || boss->GetEntry() != NPC_MOLGEIM || IronAssemblyFocusTarget(botAI) != boss ||
        !TryGetIronAssemblySoakRune(botAI, soak))
        return false;

    rune = soak.centre;
    gap = boss->GetExactDist2d(rune.GetPositionX(), rune.GetPositionY());
    return gap <= ULDUAR_IRON_ASSEMBLY_RUNE_PULL_START || IronAssemblyRuneRepaysWalk(boss, soak, gap);
}

bool TryGetIronAssemblyBossRuneOfPower(PlayerbotAI* botAI, Unit* boss, Position& rune)
{
    IronAssemblyLastRune const* const held =
        boss && boss->GetEntry() == NPC_STEELBREAKER ? IronAssemblyHeldPlace(botAI->GetBot()) : nullptr;
    if (held)
    {
        rune = held->rune;
        return IronAssemblyLastRuneLeftS(*held) > 0.0f;
    }

    float gap = 0.0f;
    if (TryGetIronAssemblyRaidRune(botAI, boss, rune, gap))
        return true;

    Position designed;
    float bearing = 0.0f;
    if (!IronAssemblyDesignedTankSpot(boss, designed, bearing))
        return false;

    float best = ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_OWNER_RADIUS;
    bool found = false;
    for (IronAssemblyPowerRune const& candidate : GetIronAssemblyScan(botAI).RunesOfPower())
    {
        float const distance = candidate.centre.GetExactDist2d(designed.GetPositionX(), designed.GetPositionY());
        if (distance < best)
        {
            best = distance;
            rune = candidate.centre;
            found = true;
        }
    }

    return found;
}

static Position IronAssemblyRuneTankSpot(PlayerbotAI* botAI, Unit* boss, Position const& rune, Position const& designed,
                                         float bearing)
{
    float const dx = designed.GetPositionX() - rune.GetPositionX();
    float const dy = designed.GetPositionY() - rune.GetPositionY();
    float const away = dx * dx + dy * dy < 0.25f ? bearing : std::atan2(dy, dx);
    float const reach = ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_BOSS_OFFSET + boss->GetCombatReach() +
                        DEFAULT_COMBAT_REACH + CONTACT_DISTANCE;

    bool brundirLast = false;
    Position const stack = IronAssemblyStackPoint(botAI, brundirLast);
    float const minStack = boss->GetEntry() == NPC_BRUNDIR ? ULDUAR_IRON_ASSEMBLY_RUNE_SHIFT_BRUNDIR_MIN_STACK
                                                           : ULDUAR_IRON_ASSEMBLY_RUNE_SHIFT_MELEE_MIN_STACK;
    float const nearStop = ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_BOSS_OFFSET;
    float const farStop = nearStop + ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_BOSS_OVERSHOOT;
    bool const raidRune = boss->GetEntry() == NPC_MOLGEIM && IronAssemblyFocusTarget(botAI) == boss;
    std::vector<Position> const runesOfDeath =
        raidRune ? GetIronAssemblyScan(botAI).RunesOfDeath() : std::vector<Position>();
    auto const miss = [&](float heading)
    {
        float yards = 0.0f;
        if (raidRune)
        {
            for (float off : {nearStop, farStop, reach})
                for (Position const& death : runesOfDeath)
                    yards += std::max(ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_ROUTE_RADIUS -
                                          death.GetExactDist2d(rune.GetPositionX() + std::cos(heading) * off,
                                                               rune.GetPositionY() + std::sin(heading) * off),
                                      0.0f);

            return yards;
        }

        for (float off : {nearStop, farStop})
        {
            float const fromStack = stack.GetExactDist2d(rune.GetPositionX() + std::cos(heading) * off,
                                                         rune.GetPositionY() + std::sin(heading) * off);
            yards += std::max(minStack - fromStack, 0.0f) +
                     std::max(fromStack - ULDUAR_IRON_ASSEMBLY_RUNE_SHIFT_MAX_STACK, 0.0f);
        }

        return yards;
    };

    float heading = away;
    float best = miss(away);
    float const quarter = static_cast<float>(M_PI) / 4.0f;
    for (int8 turn : {1, -1, 2, -2, 3, -3, 4})
    {
        if (best <= 0.0f)
            break;

        float const candidate = away + quarter * turn;
        float const yards = miss(candidate);
        if (yards < best)
        {
            heading = candidate;
            best = yards;
        }
    }

    return Position(rune.GetPositionX() + std::cos(heading) * reach, rune.GetPositionY() + std::sin(heading) * reach,
                    designed.GetPositionZ());
}

static bool TryGetIronAssemblyRunePullStop(PlayerbotAI* botAI, Unit* boss, Position const& rune, float gap,
                                           Position& spot)
{
    Position designed;
    float bearing = 0.0f;
    if (!IronAssemblyDesignedTankSpot(boss, designed, bearing))
        return false;

    float const past = boss->GetCombatReach() + DEFAULT_COMBAT_REACH + CONTACT_DISTANCE;
    spot = Position(rune.GetPositionX() + (rune.GetPositionX() - boss->GetPositionX()) / gap * past,
                    rune.GetPositionY() + (rune.GetPositionY() - boss->GetPositionY()) / gap * past,
                    rune.GetPositionZ());

    std::vector<Position> const runesOfDeath = GetIronAssemblyScan(botAI).RunesOfDeath();
    Position const rest = IronAssemblyRuneTankSpot(botAI, boss, rune, designed, bearing);
    for (Position const& stop : {spot, rest})
        if (!IsIronAssemblyPositionClearOfRunes(stop, runesOfDeath, ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_ROUTE_RADIUS) ||
            !IronAssemblyOnFloor(botAI->GetBot(), stop.GetPositionX(), stop.GetPositionY(), stop.GetPositionZ()))
            return false;

    return true;
}

bool IronAssemblyRuneReachesFocus(PlayerbotAI* botAI, IronAssemblySoakRune const& soak)
{
    Unit* focus = IronAssemblyFocusTarget(botAI);
    if (!focus || focus->GetEntry() == NPC_BRUNDIR ||
        focus->GetExactDist2d(soak.stand.GetPositionX(), soak.stand.GetPositionY()) <=
            ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_CAST_REACH)
        return true;

    float const gap = focus->GetExactDist2d(soak.centre.GetPositionX(), soak.centre.GetPositionY());
    Position spot;
    if (focus->GetEntry() != NPC_MOLGEIM || !IronAssemblyRuneRepaysWalk(focus, soak, gap) ||
        !TryGetIronAssemblyRunePullStop(botAI, focus, soak.centre, gap, spot))
        return false;

    std::vector<Player*> tanks;
    GatherIronAssemblyTanks(botAI, botAI->GetBot(), tanks);
    return std::any_of(tanks.begin(), tanks.end(),
                       [&](Player* tank)
                       {
                           char const* how = nullptr;
                           return DeriveIronAssemblyAssignedBoss(botAI, tank, how) == focus;
                       });
}

bool TryGetIronAssemblyRunePullSpot(PlayerbotAI* botAI, Player* bot, Unit* boss, bool& pulling, Position& spot)
{
    Position rune;
    float gap = 0.0f;
    if (!boss || boss->GetVictim() != bot || !TryGetIronAssemblyRaidRune(botAI, boss, rune, gap))
    {
        pulling = false;
        return false;
    }

    if (gap > ULDUAR_IRON_ASSEMBLY_RUNE_PULL_START)
        pulling = true;
    else if (gap <= ULDUAR_IRON_ASSEMBLY_RUNE_PULL_DONE)
        pulling = false;

    return pulling && TryGetIronAssemblyRunePullStop(botAI, boss, rune, gap, spot);
}

bool TryGetIronAssemblyBossTankSpot(PlayerbotAI* botAI, Unit* boss, Position& position)
{
    float bearing = 0.0f;
    if (!IronAssemblyDesignedTankSpot(boss, position, bearing))
        return false;

    if (boss->GetEntry() == NPC_STEELBREAKER)
    {
        if (IronAssemblyLastRune const* held = IronAssemblyHeldPlace(botAI->GetBot()))
        {
            position = held->tank;
            return true;
        }
    }

    Position rune;
    if (!TryGetIronAssemblyBossRuneOfPower(botAI, boss, rune))
        return true;

    Position const shifted = IronAssemblyRuneTankSpot(botAI, boss, rune, position, bearing);
    if (boss->GetEntry() != NPC_MOLGEIM ||
        IronAssemblyOnFloor(botAI->GetBot(), shifted.GetPositionX(), shifted.GetPositionY(), shifted.GetPositionZ()))
        position = shifted;

    return true;
}

bool TryGetIronAssemblyTankSpot(PlayerbotAI* botAI, Player* bot, Position& position, float* tolerance)
{
    if (tolerance)
        *tolerance = ULDUAR_IRON_ASSEMBLY_TANK_SPOT_TOLERANCE;

    Unit* const boss = IronAssemblyAssignedBoss(botAI, bot);
    Position rune;
    float gap = 0.0f;
    if (boss && boss->GetEntry() == NPC_MOLGEIM && boss->GetVictim() == bot &&
        IronAssemblyFocusTarget(botAI) == boss && !TryGetIronAssemblyRaidRune(botAI, boss, rune, gap))
    {
        IronAssemblyStandState const stand = SettleIronAssemblyMolgeimTank(botAI, bot, boss, position);
        if (stand == IronAssemblyStandState::Hold)
            position = bot->GetPosition();
        else if (stand == IronAssemblyStandState::Walk && tolerance)
            *tolerance = ULDUAR_IRON_ASSEMBLY_STAND_TOLERANCE;

        if (stand != IronAssemblyStandState::Nowhere)
            return true;
    }

    return TryGetIronAssemblyBossTankSpot(botAI, boss, position);
}

bool IronAssemblyHeldByOtherTank(Player* bot, Unit* boss)
{
    Unit* const victim = boss ? boss->GetVictim() : nullptr;
    Player* const holder = victim ? victim->ToPlayer() : nullptr;
    return holder && holder != bot && holder->GetGroup() == bot->GetGroup() && PlayerbotAI::IsTank(holder);
}

bool IronAssemblyTankHolds(Unit* boss, Player* tank)
{
    if (!boss || !tank || boss->GetVictim() != tank)
        return false;

    float own = 0.0f;
    float others = 0.0f;
    bool taunting = false;
    for (ThreatReference const* ref : boss->GetThreatMgr().GetUnsortedThreatList())
    {
        if (ref->GetVictim() == tank)
        {
            own = ref->GetThreat();
            taunting = ref->IsTaunting();
        }
        else if (ref->IsAvailable())
            others = std::max(others, ref->GetThreat());
    }

    return !taunting || own >= others * ULDUAR_IRON_ASSEMBLY_HOLD_THREAT_LEAD;
}

bool IronAssemblyTankWalking(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !IronAssemblyFormationActive(botAI))
        return false;

    Unit* boss = IronAssemblyAssignedBoss(botAI, bot);
    return boss && !boss->HasUnitState(UNIT_STATE_CASTING) && IronAssemblyTankHolds(boss, bot) &&
           IsIronAssemblyTankAssignmentDue(botAI, bot);
}

static Player* IronAssemblyTankOf(PlayerbotAI* botAI, std::vector<Player*> const& tanks, Unit* boss)
{
    for (Player* tank : tanks)
    {
        char const* how = nullptr;
        if (DeriveIronAssemblyAssignedBoss(botAI, tank, how) == boss)
            return tank;
    }

    return nullptr;
}

bool IronAssemblyAreaThreatHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !PlayerbotAI::IsTank(bot) || !IronAssemblyFormationActive(botAI))
        return false;

    IronAssemblyTargets targets;
    GatherIronAssemblyTargets(botAI, targets);
    if (targets.AliveCount() < 2)
        return false;

    std::vector<Player*> tanks;
    GatherIronAssemblyTanks(botAI, bot, tanks);
    char const* how = nullptr;
    Unit* const own = DeriveIronAssemblyAssignedBoss(botAI, bot, how);

    for (Unit* member : {targets.steelbreaker, targets.molgeim, targets.brundir})
    {
        if (!member || member == own || !member->GetVictim())
            continue;

        if (bot->GetExactDist2d(member) > ULDUAR_IRON_ASSEMBLY_AREA_THREAT_REACH &&
            (!own || own->GetExactDist2d(member) > ULDUAR_IRON_ASSEMBLY_AREA_THREAT_REACH))
            continue;

        Player* const tank = IronAssemblyTankOf(botAI, tanks, member);
        if (!tank)
            continue;

        Position spot;
        bool const walking = targets.AliveCount() == 3 && TryGetIronAssemblyBossTankSpot(botAI, member, spot) &&
                             tank->GetExactDist2d(spot.GetPositionX(), spot.GetPositionY()) >
                                 ULDUAR_IRON_ASSEMBLY_TANK_SPOT_TOLERANCE * 2.0f;
        if (walking || !IronAssemblyTankHolds(member, tank))
            return true;
    }

    return false;
}

bool IsIronAssemblyTankAssignmentDue(PlayerbotAI* botAI, Player* bot)
{
    if (!IronAssemblyFormationActive(botAI))
        return false;

    Unit* boss = IronAssemblyAssignedBoss(botAI, bot);
    if (!boss)
        return false;

    if (boss->GetVictim() != bot)
        return true;

    IronAssemblyLastRuneTankSpot held;
    if (TryGetIronAssemblyLastRuneTankSpot(bot, boss, held))
        return bot->GetExactDist2d(held.spot.GetPositionX(), held.spot.GetPositionY()) > held.tolerance;

    Position spot;
    bool pulling = false;
    if (TryGetIronAssemblyRunePullSpot(botAI, bot, boss, pulling, spot))
        return true;

    float tolerance = 0.0f;
    return TryGetIronAssemblyTankSpot(botAI, bot, spot, &tolerance) &&
           bot->GetExactDist2d(spot.GetPositionX(), spot.GetPositionY()) > tolerance;
}
}
