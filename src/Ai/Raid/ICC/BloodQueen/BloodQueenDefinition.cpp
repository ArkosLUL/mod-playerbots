/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCDefinitions.h"

#include "BloodQueenActions.h"
#include "BloodQueenBites.h"
#include "BloodQueenCommon.h"
#include "BloodQueenDefensives.h"
#include "BloodQueenHeals.h"
#include "BloodQueenMultipliers.h"
#include "BloodQueenPact.h"
#include "BloodQueenShadows.h"
#include "BloodQueenStands.h"
#include "BloodQueenState.h"
#include "BloodQueenTanks.h"
#include "BloodQueenTargets.h"
#include "BloodQueenTriggers.h"
#include "ICCEncounterGate.h"
#include "ICCSeams.h"
#include "RaidDefensive.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace IccBloodQueen;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineBloodQueen(EncounterBuilder& e)
{
    e.Node<IccBqlDodgeTrigger, IccBqlDodgeAction>(ACTION_EMERGENCY + 6, EncounterRow::Mover);
    e.Node<IccBqlBiteTrigger, IccBqlBiteAction>(ACTION_EMERGENCY + 5, EncounterRow::Mover);
    e.Node<IccBqlCarrierFearGuardTrigger, IccBqlCarrierFearGuardAction>(ACTION_EMERGENCY + 4.5f);
    e.Node<IccBqlShadowsTrigger, IccBqlShadowsAction>(ACTION_EMERGENCY + 4, EncounterRow::Mover);
    e.Node<IccBqlKeeperWardTrigger, IccBqlKeeperWardAction>(ACTION_EMERGENCY + 3.5f, EncounterRow::Mover);
    e.Node<IccBqlPactTrigger, IccBqlPactAction>(ACTION_EMERGENCY + 3, EncounterRow::Mover);
    e.Node<IccBqlTremorTrigger, IccBqlTremorAction>(ACTION_EMERGENCY + 2);
    e.Node<IccBqlBiteMeetTrigger, IccBqlBiteMeetAction>(ACTION_EMERGENCY + 1, EncounterRow::Mover);
    e.Node<IccBqlTankStanceTrigger, IccBqlTankStanceAction>(ACTION_RAID + 13);
    e.Node<IccBqlMassDispelTrigger, IccBqlMassDispelAction>(ACTION_RAID + 12);
    e.Node<IccBqlWhirlDefensiveTrigger, IccBqlCastWhirlDefensiveAction>(ACTION_RAID + 11);
    e.Node<IccBqlPactCoverTrigger, IccBqlCastPactCoverAction>(ACTION_RAID + 10.5f);
    e.Node<IccBqlWhirlCoverTrigger, IccBqlCastWhirlCoverAction>(ACTION_RAID + 10);
    e.Node<IccBqlTankDefensiveTrigger, IccBqlCastTankDefensiveAction>(ACTION_RAID + 9);
    e.Node<IccBqlAntiFearTrigger, IccBqlAntiFearAction>(ACTION_RAID + 8);
    e.Node<IccBqlFrenzyCcTrigger, IccBqlFrenzyCcAction>(ACTION_RAID + 7);
    e.Node<IccBqlTauntTrigger, IccBqlTauntAction>(ACTION_RAID + 6);
    e.Node<IccBqlBrakeTrigger, IccBqlBrakeStopAction>(ACTION_RAID + 5);
    e.Node<IccBqlTargetTrigger, IccBqlTargetAction>(ACTION_RAID + 4);
    e.Node<IccBqlInnervateTrigger, IccBqlInnervateAction>(ACTION_RAID + 3.5f);
    e.Node<IccBqlMirrorHealUrgentTrigger, IccBqlMirrorHealUrgentAction>(ACTION_RAID + 3.2f);
    e.Node<IccBqlStandTrigger, IccBqlStandAction>(ACTION_RAID + 3, EncounterRow::Mover);
    e.Node<IccBqlMirrorHealTrigger, IccBqlMirrorHealAction>(ACTION_RAID + 2.5f);
    e.Node<IccBqlRedirectTrigger, IccBqlRedirectAction>(ACTION_RAID + 2);
    // keep over the class single-target heals (disc penance on party is +7.4) and under group heals (+8)
    e.Node<IccBqlHealSpreadTrigger, IccBqlHealSpreadAction>(ACTION_MEDIUM_HEAL + 7.45f);

    e.LiveMultiplier<IccBqlBrakeMultiplier>(Family::Spell | Family::Melee);
    e.LiveMultiplier<IccBqlSplashMultiplier>(Family::Spell);
    e.LiveMultiplier<IccBqlAntiFearTotemGuardMultiplier>(Family::Spell);

    e.OwnTargeting("icc bql targeting", Role::Any, &IccResolverPicks<&GetBqlTarget>,
                   Family::DpsAssist | Family::TankAssist | Family::DpsAoe);
    e.Block("icc bql brake hold", Role::Any, &IsBqlBraked,
            Family::DpsAssist | Family::TankAssist | Family::DpsAoe | Family::AggressiveTarget |
                Family::AttackAnything | Family::AttackLeastHp | Family::AttackRti | Family::Follow |
                Family::MoveRandom);
    e.Exclusive("icc bql bite hold", Role::Any, &IsBqlBiting, 0, {IccBqlBiteAction::Name});
    e.Exclusive("icc bql shadows hold", Role::Any, &IsBqlShadowCarrier, 0, {IccBqlShadowsAction::Name});
    e.OwnMovement("icc bql pact hold", Role::Any, &IsBqlPactMember, Family::Attack, {IccBqlPactAction::Name});
    e.OwnMovement("icc bql bite meet hold", Role::Any, &IsBqlBiteCalled, Family::Attack,
                  {IccBqlBiteMeetAction::Name, IccBqlDodgeAction::Name, IccBqlShadowsAction::Name,
                   IccBqlPactAction::Name, IccBqlKeeperWardAction::Name});
    e.OwnMovement("icc bql stand hold", Role::Any, &IsBqlHoldingStand, Family::Attack,
                  {IccBqlStandAction::Name, IccBqlDodgeAction::Name, IccBqlKeeperWardAction::Name,
                   IccBqlBiteMeetAction::Name, "reach party member to resurrect"});
    e.OwnMovement("icc bql tank hold", Role::Any, &IsBqlHoldingTankStand, Family::Attack,
                  {IccBqlStandAction::Name, IccBqlDodgeAction::Name});
    e.OwnMovement("icc bql opening hold", Role::Any, &IsBqlOpeningHold, Family::Attack, {IccBqlDodgeAction::Name});
    e.Block("icc bql spell movers", Role::Any, &IsBqlMovementOwned, Family::Charge | Family::Blink | Family::Disengage);
    e.Block("icc bql opening movers", Role::Any, &IsBqlOpeningHold, Family::Charge | Family::Blink);
    e.Block("icc bql avoid aoe", Role::Any, &IsBqlLive, Family::AvoidAoe);
    e.Block("icc bql taunts", Role::Tank, &IsBqlLive, Family::Taunt);
    e.Block("icc bql generic redirects", Role::Any, &IsBqlRedirecter, 0,
            {"misdirection on main tank", "tricks of the trade", "tricks of the trade on main tank"});
    e.Block("icc bql first vampire redirect hold", Role::Any, &IsBqlFirstVampireHunter, 0, {"icc opener redirect"});
    e.Block("icc bql first vampire threat hold", Role::Any, &IsBqlPlannedFirstVampire, 0,
            {"mirror image", "army of the dead", "feign death", "fade", "invisibility", "vanish", "feint",
             "soulshatter", "cower"});
    e.Block("icc bql opening burst hold", Role::Any, &IsBqlFirstBiteAhead, 0, {"bladestorm", "killing spree"});
    e.Block("icc bql pulls", Role::Any, &IsBqlLive, 0, {"death grip"});
    e.Block("icc bql off ground leaps", Role::Any, &IsBqlQueenOffGround, Family::Charge);
    e.Block("icc bql treant hold", Role::Any, &IsBqlTreantHeld, 0, {"force of nature"});
    e.Block("icc bql wrath hold", Role::Any, &IsBqlWrathHeld, 0, {"avenging wrath"});
    e.Block("icc bql lust hold", Role::Any, &IsBqlLustHeld, 0, {"heroism", "bloodlust"});
    e.Block("icc bql tank form", Role::Tank, &IsBqlLive, 0, {"caster form"});
    e.Block("icc bql innervate hold", Role::Any, &IsBqlLive, 0, {"innervate", "innervate on healer"});
    e.Block("icc bql mirror beacon hold", Role::Any, &IsBqlMirrorHealer, 0,
            {"beacon of light on tank", "beacon of light on main tank"});
    e.Block("icc bql tank ward hold", Role::Any, &IsBqlLive, 0, {"fear ward on main tank"});
    e.Block("icc bql tank defensive hold", Role::Tank, &IsBqlTankDefensiveHeld, 0, HeldTankDefensiveNames());
    e.Block("icc bql main tank bubble hold", Role::Any, &IsBqlMainTankBubbleHeld, 0, {"divine shield"});
    e.Block("icc bql whirl cover hold", Role::Any, &IsBqlClassCoverHeld, 0, RaidCoverClassNodes());
    e.Block("icc bql pact cover hold", Role::Any, &IsBqlLive, 0, {"aura mastery", "divine sacrifice"});
    e.Block("icc bql barkskin save", Role::Any, &IsBqlPersonalHeld<SPELL_BQL_SAVE_BARKSKIN>, 0, {"barkskin"});
    e.Block("icc bql anti magic shell save", Role::Any, &IsBqlPersonalHeld<SPELL_BQL_SAVE_ANTI_MAGIC_SHELL>, 0,
            {"anti magic shell"});
    e.Block("icc bql icebound fortitude save", Role::Any, &IsBqlPersonalHeld<SPELL_BQL_SAVE_ICEBOUND_FORTITUDE>, 0,
            {"icebound fortitude"});
    e.Block("icc bql cloak save", Role::Any, &IsBqlPersonalHeld<SPELL_BQL_SAVE_CLOAK_OF_SHADOWS>, 0,
            {"cloak of shadows"});
    e.Block("icc bql divine protection save", Role::Any, &IsBqlPersonalHeld<SPELL_BQL_SAVE_DIVINE_PROTECTION>, 0,
            {"divine protection"});

    e.Tick(&TickBqlEncounter);
    e.OnFightEnd(&ResetBqlEncounter);
}
}

EncounterDefinition const& IccBloodQueenDefinition()
{
    static EncounterDefinition const definition(ICC_BOSS_BLOOD_QUEEN_LANA_THEL, BossStateGate,
                                                "blood-queen-lana-thel", &DefineBloodQueen);
    return definition;
}
