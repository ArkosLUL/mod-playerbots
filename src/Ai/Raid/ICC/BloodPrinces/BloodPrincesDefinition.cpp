/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCDefinitions.h"

#include "BloodPrincesActions.h"
#include "BloodPrincesDefensives.h"
#include "BloodPrincesFlames.h"
#include "BloodPrincesMultipliers.h"
#include "BloodPrincesNuclei.h"
#include "BloodPrincesStands.h"
#include "BloodPrincesState.h"
#include "BloodPrincesTanks.h"
#include "BloodPrincesTargets.h"
#include "BloodPrincesTriggers.h"
#include "BloodPrincesVortex.h"
#include "ICCEncounterGate.h"
#include "ICCRaidWideActions.h"
#include "ICCSeams.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace IccBloodPrinces;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineBloodPrinces(EncounterBuilder& e)
{
    e.Node<IccBpcDodgeTrigger, IccBpcDodgeAction>(ACTION_EMERGENCY + 6, EncounterRow::Mover);
    e.Node<IccBpcNitroTrigger, IccBpcNitroAction>(ACTION_RAID + 16);
    e.Node<IccBpcRaidCoverTrigger, IccBpcCastRaidCoverAction>(ACTION_RAID + 15);
    e.Node<IccBpcLanceExternalTrigger, IccBpcLanceExternalAction>(ACTION_RAID + 14);
    e.Node<IccBpcFlameDefensiveTrigger, IccBpcCastFlameDefensiveAction>(ACTION_RAID + 13);
    e.Node<IccBpcPrisonDefensiveTrigger, IccBpcCastPrisonDefensiveAction>(ACTION_RAID + 12.5f);
    e.Node<IccBpcLanceDefensiveTrigger, IccBpcCastLanceDefensiveAction>(ACTION_RAID + 12);
    e.Node<IccBpcDispelTrigger, IccBpcDispelAction>(ACTION_RAID + 11);
    e.Node<IccBpcTankDefensiveTrigger, IccBpcCastTankDefensiveAction>(ACTION_RAID + 10);
    e.Node<IccBpcBallWaitTrigger, IccBpcBallWaitAction>(ACTION_RAID + 9.5f);
    e.Node<IccBpcBallTrigger, IccBpcBallAction>(ACTION_RAID + 9, EncounterRow::Mover);
    e.Node<IccBpcPrinceTauntTrigger, IccBpcPrinceTauntAction>(ACTION_RAID + 8);
    e.Node<IccBpcNucleusTrigger, IccBpcNucleusAction>(ACTION_RAID + 7, EncounterRow::Mover);
    e.Node<IccBpcSoakTrigger, IccBpcSoakAction>(ACTION_RAID + 6, EncounterRow::Mover);
    e.Node<IccBpcMisdirectTrigger, IccBpcMisdirectAction>(ACTION_RAID + 5.5f);
    e.Node<IccBpcTargetTrigger, IccBpcTargetAction>(ACTION_RAID + 5);
    e.BetweenPulls(&InBpcRoom,
                   [](EncounterBuilder& s)
                   {
                       s.Node<IccBpcFrostPresenceTrigger, IccBpcFrostPresenceAction>(ACTION_RAID + 4.5f);
                       s.Node<IccBpcStandTrigger, IccBpcStandAction>(ACTION_RAID + 4, EncounterRow::Mover);
                   });
    e.Node<IccBpcBrakeTrigger, IccBpcBrakeStopAction>(ACTION_RAID + 3);
    e.Node<IccBpcHandsOffTrigger, IccBpcHandsOffAction>(ACTION_RAID + 2);
    e.Node<IccBpcHolderBuffTrigger, IccBpcHolderBuffAction>(ACTION_RAID + 1.5f);
    e.Node<IccBpcKelesethHealTrigger, IccBpcKelesethHealAction>(ACTION_RAID + 1);

    e.LiveMultiplier<IccBpcSplashMultiplier>(Family::Spell);
    e.LiveMultiplier<IccBpcBrakeMultiplier>(Family::Spell | Family::Melee);
    e.LiveMultiplier<IccBpcDirectHitMultiplier>(Family::Spell);
    e.LiveMultiplier<IccBpcHandsOffMultiplier>(Family::Spell | Family::Attack | Family::Reach | Family::PetAttack);

    e.OwnTargeting("icc bpc targeting", Role::Any, &IccResolverPicks<&GetBpcTarget>,
                   Family::DpsAssist | Family::TankAssist | Family::DpsAoe);
    e.Block("icc bpc brake hold", Role::Any, &IsBpcBraked,
            Family::DpsAssist | Family::TankAssist | Family::DpsAoe | Family::AggressiveTarget |
                Family::AttackAnything | Family::AttackLeastHp | Family::AttackRti | Family::Follow |
                Family::MoveRandom);
    e.BetweenPulls(&InBpcRoom,
                   [](EncounterBuilder& s)
                   {
                       s.OwnMovement("icc bpc stand hold", Role::Any, &IsBpcHoldingStand, Family::Attack,
                                     {IccBpcStandAction::Name, IccBpcDodgeAction::Name, IccBpcBallAction::Name,
                                      IccBpcSoakAction::Name, "reach party member to resurrect"});
                   });
    e.OwnMovement("icc bpc tank hold", Role::Any, &IsBpcHoldingTankStand, Family::Attack,
                  {IccBpcStandAction::Name, IccBpcDodgeAction::Name, IccBpcBallAction::Name,
                   IccBpcNucleusAction::Name});
    e.OwnMovement("icc bpc soak hold", Role::Any, &IsBpcSoakHeld, Family::Attack,
                  {IccBpcSoakAction::Name, IccBpcDodgeAction::Name});
    e.OwnMovement("icc bpc ball victim hold", Role::Any, &IsBpcBallChased, Family::Attack,
                  {IccBpcBallAction::Name, IccBpcDodgeAction::Name});
    e.OwnMovement("icc bpc ball keep out", Role::Any, &IsBpcBallWaitHeld, Family::Attack, {IccBpcDodgeAction::Name});
    e.OwnMovement("icc bpc prison hold", Role::Any, &IsBpcPrisonHeld,
                  Family::Attack | Family::Reach | Family::ReachHeal,
                  {IccBpcStandAction::Name, IccBpcDodgeAction::Name, IccBpcBallAction::Name, IccBpcSoakAction::Name,
                   IccBpcNucleusAction::Name});
    e.OwnMovement("icc bpc prison rest", Role::Any, &IsBpcPrisonResting, Family::Attack,
                  {IccBpcDodgeAction::Name, IccBpcNucleusAction::Name});
    e.Block("icc bpc melee vortex hold", Role::NonTank, &IsBpcMeleeNearVortex,
            Family::Reach | Family::SetBehind | Family::RearFlank | Family::CombatFormationMove | Family::Charge);
    e.Block("icc bpc stand-in stay", Role::NonTank, &IsBpcStandInStaying, Family::Reach | Family::Charge);
    e.Block("icc bpc spell movers", Role::Any, &IsBpcMovementOwned, Family::Charge | Family::Blink | Family::Disengage);
    e.Block("icc bpc avoid aoe", Role::Any, &IsBpcLive, Family::AvoidAoe);
    e.Block("icc bpc taunts", Role::Tank, &IsBpcLive, Family::Taunt);
    e.Block("icc bpc pulls", Role::Any, &IsBpcLive, 0, {"death grip", "army of the dead"});
    e.Block("icc bpc starfall hold", Role::Any, &IsBpcLive, 0, {"starfall"});
    e.Block("icc bpc ground hold", Role::NonTank, &IsBpcLive, 0, {"death and decay"});
    e.Block("icc bpc second target hold", Role::NonTank, &IsBpcLive, Family::DebuffOnAttacker, {"blade flurry"});
    e.Block("icc bpc stand-in threat", Role::Any, &IsBpcStandIn, 0,
            {"soulshatter", "fade", "feign death", "invisibility", "misdirection on main tank"});
    e.Block("icc bpc ball redirects", Role::Any, &IsBpcLive, 0,
            {"misdirection on main tank", "tricks of the trade", "tricks of the trade on main tank"});
    e.Block("icc bpc opener misdirect", Role::NonTank, &IsBpcMisdirector, 0, {IccOpenerRedirectAction::Name});
    e.Block("icc bpc owner protection hold", Role::Any, &IsBpcProtectOnOwner, 0, {"hand of protection on party"});
    e.Block("icc bpc holder buffs", Role::Any, &IsBpcHolderBuffer, 0,
            {"beacon of light on tank", "beacon of light on main tank", "sacred shield on tank",
             "sacred shield on main tank"});
    e.Block("icc bpc drop guard", Role::Any, &IsBpcDirectHitPick, Family::DropTarget);
    e.Block("icc bpc tank defensive hold", Role::Tank, &IsBpcTankDefensiveHeld, 0, HeldTankDefensiveNames());
    e.Block("icc bpc tank form", Role::Tank, &IsBpcLive, 0, {"caster form"});
    e.Block("icc bpc raid cover hold", Role::Any, &IsBpcLive, 0, {"aura mastery", "divine sacrifice", "divine hymn"});
    e.BetweenPulls(&InBpcRoom,
                   [](EncounterBuilder& s)
                   {
                       s.Block("icc bpc presence hold", Role::NonTank, &IsBpcFrostHolder, 0,
                               {"blood presence", "unholy presence"});
                       s.OwnMovement("icc bpc opening still", Role::Any, &IsBpcOpeningStill, Family::Follow,
                                     {IccBpcStandAction::Name});
                       s.Tick(&TickBpcEncounter);
                   });
    e.OnFightEnd(&ResetBpcEncounter);
}
}

EncounterDefinition const& IccBloodPrincesDefinition()
{
    static EncounterDefinition const definition(ICC_BOSS_BLOOD_PRINCE_COUNCIL, BossStateGate,
                                                "blood-prince-council", &DefineBloodPrinces);
    return definition;
}
