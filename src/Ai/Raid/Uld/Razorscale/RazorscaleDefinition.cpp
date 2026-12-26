/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "UldDefinitions.h"

#include "BossAuraActions.h"
#include "BossAuraTriggers.h"
#include "RazorscaleHarpoons.h"
#include "RazorscaleHazards.h"
#include "RazorscalePositions.h"
#include "RazorscaleState.h"
#include "RazorscaleTanks.h"
#include "RazorscaleTargets.h"
#include "Strategy.h"
#include "UldEncounterGate.h"

using namespace UldRazorscale;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
constexpr float ULDUAR_RAZORSCALE_NEAR_RADIUS = 117.0f;

bool NearRazorscale(Player* bot)
{
    return bot->GetExactDist(RAZORSCALE_ARENA_CENTER.x, RAZORSCALE_ARENA_CENTER.y, RAZORSCALE_LANDING_Z) <=
           ULDUAR_RAZORSCALE_NEAR_RADIUS;
}

void DefineRazorscale(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("razorscale avoid devouring flames", When(&FlameToLeave), "razorscale avoid devouring flames",
              Move(&LeaveFlame), ACTION_RAID + 4);
    rows.Node("razorscale pet control trigger", When(&HasPetToSend), "razorscale pet control action", Do(&SendPet),
              ACTION_RAID + 5);
    rows.Node("razorscale avoid sentinel", When(&SentinelTooClose), "razorscale avoid sentinel",
              Move(&LeaveSentinels), ACTION_RAID + 2);
    rows.Node("razorscale flying alone", When(&ArenaHoldDue), "razorscale ignore flying alone", Hold(&HoldArena),
              ACTION_MOVE + 5);
    rows.Node("razorscale avoid whirlwind", When(&WhirlwindToLeave), "razorscale avoid whirlwind",
              Move(&LeaveWhirlwind), ACTION_RAID + 3);
    rows.Node("razorscale grounded", When(&GroundedMoveDue), "razorscale grounded", Hold(&TakeGround), ACTION_RAID);
    rows.Node("razorscale harpoon trigger", When(&HarpoonToFire), "razorscale harpoon action", Move(&FireHarpoon),
              ACTION_MOVE);
    rows.Node("razorscale fuse armor trigger", When(&FuseArmorSwapDue), "razorscale fuse armor action",
              Move(&SwapMainTank), ACTION_RAID + 2);
    rows.Node("razorscale kill target trigger", WhenOffPick(&TargetToKill), "razorscale kill target action",
              AttackPick(&TargetToKill), ACTION_RAID);
    rows.Node("razorscale flame breath trigger", When(&InFlameBreath), "razorscale flame breath action",
              Move(&LeaveFlameBreath), ACTION_RAID + 1);

    e.BetweenPulls(Rule<&NearRazorscale>,
                   [](EncounterBuilder& s)
                   {
                       s.Node(
                           "razorscale fire resistance trigger",
                           [](PlayerbotAI* botAI) -> Trigger*
                           { return new BossFireResistanceTrigger(botAI, "razorscale"); },
                           "razorscale fire resistance action",
                           [](PlayerbotAI* botAI) -> Action*
                           { return new BossFireResistanceAction(botAI, "razorscale"); },
                           ACTION_RAID);
                   });

    e.OwnTargeting("razorscale targeting", Role::Any, Rule<&HasTargetToKill>);
    e.Block("razorscale", Role::Any, Rule<&FlamesHoldMovers>,
            Family::Reach | Family::ReachHeal | Family::Charge | Family::CombatFormationMove | Family::TankFace |
                Family::SetBehind | Family::RearFlank | Family::Follow | Family::AvoidAoe);

    e.Tick(&TickRazorscale);
}
}

EncounterDefinition const& UldRazorscaleDefinition()
{
    static EncounterDefinition const definition(ULD_BOSS_RAZORSCALE, BossStateGate, "razorscale", &DefineRazorscale);
    return definition;
}
