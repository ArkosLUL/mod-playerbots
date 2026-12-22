/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionTanks.h"

#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "Log.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SartharionDrakes.h"
#include "SartharionState.h"
#include "SartharionWindows.h"
#include "SharedDefines.h"
#include "Strategy.h"

#include <cmath>
#include <list>

namespace OsSartharion
{
namespace
{
constexpr float TANK_LANE_SLACK_X = 3.0f;
constexpr float BOSS_TAUNT_RANGE = 30.0f;
constexpr float REGAIN_WALK_SLACK = 3.0f;

bool InTankLane(Player* bot)
{
    return std::abs(bot->GetPositionX() - TANK_HOLD_LEFT_X) <= TANK_LANE_SLACK_X &&
           bot->GetPositionY() <= TANK_CORRIDOR_LEFT_Y + TANK_ARRIVAL_TOLERANCE;
}
}

bool MainTankDragDone(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state && state->mainTankDragged;
}

uint32 MainTankDragArrivedMs(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state ? state->mainTankDragArrivedMs : 0;
}

uint32 MainTankDragStartedMs(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state ? state->mainTankDragStartedMs : 0;
}

bool MainTankAwaitsBoss(Player* bot)
{
    if (!PlayerbotAI::IsMainTank(bot) || !MainTankDragDone(bot) || !InTankLane(bot))
        return false;

    Unit* boss = GetSartharion(bot);
    if (!boss || !InMainTankTauntReach(bot, boss))
        return false;

    Unit* victim = boss->GetVictim();
    if (victim == bot)
        return boss->isMoving() || !bot->IsWithinMeleeRange(boss);

    Player* holder = victim ? victim->ToPlayer() : nullptr;
    return !holder || !PlayerbotAI::IsTank(holder);
}

Player* HumanTankOn(Unit* unit)
{
    Player* holder = unit->GetVictim() ? unit->GetVictim()->ToPlayer() : nullptr;
    return holder && PlayerbotAI::IsTank(holder) && !IsOsDutyBot(holder) ? holder : nullptr;
}

bool MainTankMustRegain(Player* bot)
{
    if (!PlayerbotAI::IsMainTank(bot) || !SartharionStateOf(bot) || EncounterElapsedMs(bot) >= PULL_FALLBACK_MS)
        return false;

    Unit* boss = GetSartharion(bot);
    return boss && boss->GetVictim() && boss->GetVictim() != bot && !HumanTankOn(boss);
}

bool InMainTankTauntReach(Player* bot, Unit* boss) { return bot->IsWithinCombatRange(boss, BOSS_TAUNT_RANGE); }

Position MainTankRegainStand(Player* bot, Unit* boss)
{
    float const reach = BOSS_TAUNT_RANGE + bot->GetCombatReach() + boss->GetCombatReach() - REGAIN_WALK_SLACK;
    float const bearing = boss->GetAngle(bot);
    float x = boss->GetPositionX() + reach * std::cos(bearing);
    float y = boss->GetPositionY() + reach * std::sin(bearing);
    ClampDestination(x, y);
    return Position(x, y, bot->GetPositionZ(), 0.0f);
}

Unit* DemoralizeTargetFor(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_WARRIOR || !PlayerbotAI::IsMainTank(bot) || !OnThePlatform(bot) ||
        !SartharionEncounterActive(bot))
        return nullptr;

    Unit* boss = GetSartharion(bot);
    if (!boss || boss->GetVictim() != bot || !bot->IsWithinMeleeRange(boss) ||
        boss->GetMaxNegativeAuraModifier(SPELL_AURA_MOD_ATTACK_POWER) < 0)
        return nullptr;

    return botAI->CanCastSpell("demoralizing shout", boss) ? boss : nullptr;
}

bool MainTankKeepsTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return LoneOffTankRaid(bot) && OnThePlatform(bot) && SartharionDamageImmune(bot);
}

bool RaidHasSecondOffTank(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && PlayerbotAI::IsAssistTankOfIndex(member, 1))
            return true;
    }
    return false;
}

bool LeavesDrakesToOffTank(Player* bot)
{
    if (!SartharionStateOf(bot) || !OnThePlatform(bot) || !PlayerbotAI::IsAssistTank(bot) || IsOffTank(bot))
        return false;

    Player* offTank = GetOffTank(bot);
    return offTank && offTank != bot && OnThePlatform(offTank);
}

bool DrakeTauntWasted(Player* bot, Unit* drake)
{
    return drake->GetVictim() == bot || drake->GetDiminishing(DIMINISHING_TAUNT) >= DIMINISHING_LEVEL_TAUNT_IMMUNE;
}

bool OffTankAtPile(Player* bot)
{
    return bot && PlayerbotAI::IsAssistTank(bot) && OnThePlatform(bot) && DrakesGone(bot);
}

Unit* PileAddFor(Player* bot)
{
    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, OFFTANK_PICKUP_ENTRIES, LAVA_BLAZE_TAUNT_RANGE);

    Unit* pick = nullptr;
    bool pickLoose = false;
    float best = 0.0f;
    for (Creature* add : found)
    {
        if (!add || !add->IsAlive() || add->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) || !InsideRoom(add))
            continue;

        Unit* victim = add->GetVictim();
        Player* holder = victim ? victim->ToPlayer() : nullptr;
        if (holder && holder != bot && PlayerbotAI::IsAssistTank(holder))
            continue;

        bool const loose = victim != bot;
        float const distance = bot->GetExactDist2d(add);
        if (!pick || (loose != pickLoose ? loose : distance < best))
        {
            pick = add;
            pickLoose = loose;
            best = distance;
        }
    }
    return pick;
}

void AppendSartharionTargetExclusions(PlayerbotAI* botAI, GuidSet& exclusions, TargetValueExclusionType type)
{
    Player* bot = botAI->GetBot();
    if (type != TargetValueExclusionType::TankTarget)
        return;

    if (OffTankAtPile(bot))
    {
        std::list<Creature*> found;
        bot->GetCreatureListWithEntryInGrid(found, OFFTANK_PICKUP_ENTRIES, ROOM_SEARCH_RADIUS);
        for (Creature* add : found)
        {
            Player* holder = add->GetVictim() ? add->GetVictim()->ToPlayer() : nullptr;
            if (holder && holder != bot && PlayerbotAI::IsAssistTank(holder))
                exclusions.insert(add->GetGUID());
        }
    }
    else if (!LeavesDrakesToOffTank(bot))
        return;

    for (Unit* drake : LandedDrakes(bot))
        exclusions.insert(drake->GetGUID());

    if (Unit* boss = GetSartharion(bot))
        exclusions.insert(boss->GetGUID());
}

void WarnWithoutOffTank(SartharionEncounterState& state, Player* bot)
{
    if (state.offTankWarned || GetOffTank(bot))
        return;

    state.offTankWarned = true;
    LOG_WARN("playerbots", "Obsidian Sanctum: raid has no assist tank, every off-tank behaviour stays inactive");
}
}
