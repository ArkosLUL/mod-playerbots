/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCDefinitions.h"

#include "MarrowgarActions.h"
#include "ICCEncounterGate.h"
#include "MarrowgarCommon.h"
#include "MarrowgarDefensives.h"
#include "MarrowgarMultipliers.h"
#include "MarrowgarStands.h"
#include "MarrowgarState.h"
#include "MarrowgarTargets.h"
#include "ICCSeams.h"
#include "MarrowgarTriggers.h"
#include "RaidDefensive.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace IccMarrowgar;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineMarrowgar(EncounterBuilder& e)
{
    e.Node<IccLmColdflameTrigger, IccLmDodgeColdflameAction>(ACTION_EMERGENCY + 6, EncounterRow::Mover);
    e.Node<IccLmTankStanceTrigger, IccLmTankStanceAction>(ACTION_RAID + 8);
    e.Node<IccLmDeterrenceTrigger, IccLmDeterrenceAction>(ACTION_RAID + 7.75f);
    e.Node<IccLmStormDefensiveTrigger, IccLmCastStormDefensiveAction>(ACTION_RAID + 7.5f);
    e.Node<IccLmStormWrathTrigger, IccLmCastStormWrathAction>(ACTION_RAID + 7.25f);
    e.Node<IccLmStormCoverTrigger, IccLmCastStormCoverAction>(ACTION_RAID + 7);
    e.Node<IccLmTankDefensiveTrigger, IccLmCastTankDefensiveAction>(ACTION_RAID + 6);
    e.Node<IccLmBrakeTrigger, IccLmBrakeStopAction>(ACTION_RAID + 5.5f);
    e.Node<IccLmTargetTrigger, IccLmAttackTargetAction>(ACTION_RAID + 5);
    e.Node<IccLmStandTrigger, IccLmMoveToStandAction>(ACTION_RAID + 4, EncounterRow::Mover);

    e.LiveMultiplier<IccLmBrakeMultiplier>(Family::Spell | Family::Melee);

    e.OwnTargeting("icc lm targeting", Role::Any, &IccResolverPicks<&GetLmTarget>);
    e.Block("icc lm brake hold", Role::Any, &IsLmBraked,
            Family::DpsAssist | Family::TankAssist | Family::DpsAoe | Family::AggressiveTarget |
                Family::AttackAnything | Family::AttackLeastHp | Family::AttackRti | Family::Follow |
                Family::MoveRandom);
    e.OwnMovement("icc lm tank stand hold", Role::Any, &IccLmHoldsTankStand, Family::Attack);
    e.OwnMovement("icc lm stand hold", Role::Any, &IccLmHoldsRaidStand,
                  Family::Attack | Family::Reach | Family::ReachHeal);
    e.OwnMovement("icc lm storm hold", Role::Any, &IccLmHoldsStormStand, Family::Attack | Family::ReachHeal,
                  {IccLmMoveToStandAction::Name, IccLmDodgeColdflameAction::Name, "reach party member to resurrect"});
    e.Block("icc lm inside places", Role::Any, &IsLmInside, Family::SetBehind);
    e.Block("icc lm spell movers", Role::Any, &IccLmHoldsStand, Family::Charge | Family::Blink | Family::Disengage);
    e.Block("icc lm killing spree hold", Role::Any, &IsLmLive, 0, {"killing spree"});
    e.Block("icc lm tricks hold", Role::Any, &IsLmTricksOffTank, 0, {"tricks of the trade"});
    e.Block("icc lm off-tank taunts", Role::Tank, &IsLmOffTankTauntHeld, Family::Taunt);
    e.Block("icc lm avoid aoe", Role::Any, &IsLmLive, Family::AvoidAoe);

    e.Block("icc lm tank defensive hold", Role::Tank, &IsLmTankDefensiveHeld, 0, HeldTankDefensiveNames());
    e.Block("icc lm storm cover hold", Role::Any, &IsLmStormCoverHeld, 0, RaidCoverClassNodes());

    e.BetweenPulls(&IsLmRtiUnchecked, [](EncounterBuilder& s) { s.Tick(&TickLmEncounter); });
    e.OnFightEnd(&ResetLmEncounter);
}
}

EncounterDefinition const& IccMarrowgarDefinition()
{
    static EncounterDefinition const definition(ICC_BOSS_LORD_MARROWGAR, BossStateGate, "lord-marrowgar",
                                                &DefineMarrowgar);
    return definition;
}
