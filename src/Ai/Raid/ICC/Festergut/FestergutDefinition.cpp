/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCDefinitions.h"

#include "FestergutActions.h"
#include "ICCEncounterGate.h"
#include "FestergutDefensives.h"
#include "FestergutStands.h"
#include "FestergutState.h"
#include "FestergutTanks.h"
#include "FestergutTargets.h"
#include "FestergutMultipliers.h"
#include "ICCSeams.h"
#include "FestergutTriggers.h"
#include "RaidDefensive.h"
#include "RaidPrePullSteps.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace IccFestergut;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineFestergut(EncounterBuilder& e)
{
    e.Node<IccFestergutGooTrigger, IccFestergutDodgeGooAction>(ACTION_EMERGENCY + 6, EncounterRow::Mover);
    e.Node<IccFestergutTankStanceTrigger, IccFestergutTankStanceAction>(ACTION_RAID + 13);
    e.Node<IccFestergutPetHoldTrigger, IccFestergutPetHoldAction>(ACTION_RAID + 12.5f);
    e.Node<IccFestergutTankExternalTrigger, IccFestergutTankExternalAction>(ACTION_RAID + 12);
    e.Node<IccFestergutBloatClearTrigger, IccFestergutBloatClearAction>(ACTION_RAID + 11);
    e.Node<IccFestergutPungentDefensiveTrigger, IccFestergutCastPungentDefensiveAction>(ACTION_RAID + 10);
    e.Node<IccFestergutPungentCoverTrigger, IccFestergutCastPungentCoverAction>(ACTION_RAID + 9);
    e.Node<IccFestergutSacrificeHealTrigger, IccFestergutSacrificeHealAction>(ACTION_RAID + 8.5f);
    e.Node<IccFestergutTankDefensiveTrigger, IccFestergutCastTankDefensiveAction>(ACTION_RAID + 8);
    e.Node<IccFestergutBloatSwapTrigger, IccFestergutBloatSwapAction>(ACTION_RAID + 7);
    e.Node<IccFestergutBrakeTrigger, IccFestergutBrakeStopAction>(ACTION_RAID + 6);
    e.Node<IccFestergutRedirectTrigger, IccFestergutRedirectAction>(ACTION_RAID + 3);
    e.Node<IccFestergutTargetTrigger, IccFestergutTargetAction>(ACTION_RAID + 2);
    e.BetweenPulls(&InFgRoom, [](EncounterBuilder& s)
                   { s.Node<IccFestergutStandTrigger, IccFestergutStandAction>(ACTION_RAID + 1, EncounterRow::Mover); });
    e.Node<IccFestergutHolderHealTrigger, IccFestergutHolderHealAction>(ACTION_RAID + 0.5f);

    e.LiveMultiplier<IccFestergutBrakeMultiplier>(Family::Spell | Family::Melee);

    e.OwnTargeting("icc festergut targeting", Role::Any, &IccResolverPicks<&GetFgTarget>,
                   Family::DpsAssist | Family::TankAssist | Family::DpsAoe);
    e.Block("icc festergut brake hold", Role::Any, &IsFgBraked,
            Family::DpsAssist | Family::TankAssist | Family::DpsAoe | Family::AggressiveTarget |
                Family::AttackAnything | Family::AttackLeastHp | Family::AttackRti | Family::Follow |
                Family::MoveRandom);
    e.BetweenPulls(&InFgRoom,
                   [](EncounterBuilder& s)
                   {
                       s.OwnMovement("icc festergut stand hold", Role::Any, &IsFgHoldingStand,
                                     Family::Attack | Family::ReachHeal,
                                     {IccFestergutStandAction::Name, IccFestergutDodgeGooAction::Name,
                                      "reach party member to resurrect"});
                       s.Block("icc festergut spell movers", Role::Any, &IsFgHoldingStand,
                               Family::Charge | Family::Blink | Family::Disengage);
                       s.Block("icc festergut stack spree", Role::Any, &IsFgInSporeStack, 0, {"killing spree"});
                       s.OwnMovement("icc festergut opening still", Role::Any, &IsFgOpeningStill, Family::Follow,
                                     {IccFestergutStandAction::Name, RaidPrePullRunAction::Name});
                       s.Block("icc festergut ritual hold", Role::Any, &IsFgOpeningReady, 0, {"ritual of souls"});
                   });
    e.Block("icc festergut sacrifice hold", Role::Any, &IsFgFight, 0, {"hand of sacrifice on party"});
    e.Block("icc festergut pet spell hold", Role::Any, &IsFgPetHeld, 0, {"pet acid spit"});
    e.Block("icc festergut taunts", Role::Tank, &IsFgFight, Family::Taunt);
    e.Block("icc festergut generic redirects", Role::Any, &IsFgRedirecter, 0,
            {"misdirection on main tank", "tricks of the trade", "tricks of the trade on main tank"});
    e.Block("icc festergut tank form", Role::Tank, &IsFgFight, 0, {"caster form"});
    e.Block("icc festergut tank defensive hold", Role::Tank, &IsFgTankDefensiveHeld, 0,
            HeldTankDefensiveNames());
    e.Block("icc festergut pungent cover hold", Role::Any, &IsFgFight, 0, RaidCoverClassNodes());
    e.Block("icc festergut pungent cover gcd", Role::Any, &IsFgPungentCoverPending, Family::Spell);

    e.BetweenPulls(&InFgRoom, [](EncounterBuilder& s) { s.Tick(&TickFgEncounter); });
    e.OnFightEnd(&ResetFgEncounter);
}
}

EncounterDefinition const& IccFestergutDefinition()
{
    static EncounterDefinition const definition(ICC_BOSS_FESTERGUT, FgGate, "festergut", &DefineFestergut);
    return definition;
}
