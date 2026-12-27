/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"
#include "EncounterHelpers.h"
#include "RaidRows.h"
#include "RazuviousControl.h"
#include "RazuviousFight.h"
#include "RazuviousStands.h"
#include "RazuviousState.h"
#include "RazuviousSupport.h"
#include "RazuviousTargets.h"
#include "RazuviousTurns.h"
#include "Strategy.h"

using namespace NaxxRazuvious;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
bool TauntStudy(Player* bot) { return EncounterHelpers::CastClassTaunt(AiOf(bot), StudyToTaunt(bot)); }

void DefineRazuvious(EncounterBuilder& e)
{
    e.BetweenPulls(Rule<&IsAtEntrance>,
                   [](EncounterBuilder& s)
                   {
                       RaidRowBuilder(s).Node("razuvious prepull off place", When(&StagePlace),
                                              "razuvious prepull position", MoveTo(&StagePlace), ACTION_RAID,
                                              EncounterRow::Mover);
                       s.Block("razuvious prepull", Role::Any, Rule<&Staged>, Family::Follow);
                   });

    RaidRowBuilder rows(e);
    rows.Node("razuvious controls", When(&Commands), "razuvious command understudy", Do(&CommandStudy),
              ACTION_EMERGENCY + 7);
    rows.Node("razuvious tank cooldown due", WhenReady(&DefensiveButton), "razuvious tank cooldown",
              Press(&DefensiveButton, "razuvious.defensive"), ACTION_EMERGENCY + 6);
    rows.Node("razuvious control off place", When(&ControlStand), "razuvious control position", MoveTo(&ControlStand),
              ACTION_EMERGENCY + 5, EncounterRow::Mover);
    rows.Node("razuvious mind control due", When(&StudyToControl), "razuvious mind control",
              Do(&CastControl), ACTION_EMERGENCY + 4);
    rows.Node("razuvious tank", When(&CrystalToUse), "razuvious use obedience crystal", Do(&UseCrystal),
              ACTION_EMERGENCY + 4);

    rows.Node("razuvious understudy loose", When(&StudyToTaunt), "razuvious taunt understudy", Do(&TauntStudy),
              ACTION_RAID + 6);
    rows.Node("razuvious patient low", When(&DutyPatient), "razuvious heal patient", Do(&HealPatient),
              ACTION_RAID + 5);
    rows.Node("razuvious off place", When(&Place), "razuvious position", MoveTo(&Place), ACTION_RAID + 2,
              EncounterRow::Mover);
    rows.Node("razuvious nontank", WhenOffPick(&RazuviousTarget), "razuvious target", AttackPick(&RazuviousTarget),
              ACTION_RAID + 1);

    e.OwnTargeting("razuvious targeting", Role::Any, Rule<&PicksTarget>);
    e.Block("razuvious control keep", Role::Any, Rule<&Commands>, Family::Spell | Family::Attack | Family::Melee);
    e.Block("razuvious taunts", Role::Tank, Rule<&Fighting>, Family::Taunt);
    e.Block("razuvious damage hold", Role::NonTank, Rule<&HoldsDamage>,
            Family::Attack | Family::Melee | Family::PetAttack | Family::DebuffOnAttacker | Family::DpsAoe |
                Family::Charge);
    e.Block("razuvious polymorph", Role::Any, Rule<&Fighting>, 0, {"polymorph"});
    e.Block("razuvious redirect", Role::Any, Rule<&Fighting>, 0,
            {"tricks of the trade on main tank", "misdirection on main tank"});
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "razuvious early threat", &VetoEarlyThreat);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "razuvious burst hold", &VetoEarlyBurst);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "razuvious splash hold", &VetoSplash);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "razuvious threat release", &ReleaseThreat);

    e.OwnMovement("razuvious place movement", Role::Any, Rule<&HoldsPlace>, Family::Attack);
    e.Block("razuvious leap hold", Role::Any, Rule<&HoldsPlace>, Family::Charge | Family::Blink | Family::Disengage,
            {"killing spree", "intervene"});
    e.Block("razuvious stand still", Role::Any, Rule<&Fighting>,
            Family::Follow | Family::Flee | Family::RunAway | Family::MoveRandom | Family::MoveOutOfCollision |
                Family::MoveOutOfEnemyContact | Family::CombatFormationMove | Family::AvoidAoe);

    e.Tick(TickRazuvious);
    e.OnFightEnd(ResetRazuvious);
}
}

EncounterDefinition const& NaxxRazuviousDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_RAZUVIOUS, BossStateGate, "instructor razuvious",
                                                &DefineRazuvious);
    return definition;
}
