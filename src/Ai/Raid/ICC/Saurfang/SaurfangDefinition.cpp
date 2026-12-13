/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCDefinitions.h"

#include "SaurfangActions.h"
#include "ICCEncounterGate.h"
#include "SaurfangCommon.h"
#include "SaurfangControl.h"
#include "SaurfangDefensives.h"
#include "SaurfangMultipliers.h"
#include "SaurfangStands.h"
#include "SaurfangState.h"
#include "SaurfangTanks.h"
#include "SaurfangTargets.h"
#include "ICCSeams.h"
#include "SaurfangTriggers.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace IccSaurfang;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineSaurfang(EncounterBuilder& e)
{
    e.Node<IccDbsMarkDefensiveTrigger, IccDbsCastMarkDefensiveAction>(ACTION_RAID + 13);
    e.Node<IccDbsTankDefensiveTrigger, IccDbsCastTankDefensiveAction>(ACTION_RAID + 12);
    e.Node<IccDbsProtectTrigger, IccDbsProtectAction>(ACTION_RAID + 11);
    e.Node<IccDbsRaidCoverTrigger, IccDbsRaidCoverAction>(ACTION_RAID + 10);
    e.Node<IccDbsRuneSwapTrigger, IccDbsRuneSwapAction>(ACTION_RAID + 9);
    e.Node<IccDbsRuneYieldTrigger, IccDbsRuneYieldAction>(ACTION_RAID + 8);
    e.Node<IccDbsKiteEscapeTrigger, IccDbsKiteEscapeAction>(ACTION_RAID + 7.5f);
    e.Node<IccDbsBeastTauntTrigger, IccDbsBeastTauntAction>(ACTION_RAID + 7);
    e.Node<IccDbsShadowfuryTrigger, IccDbsShadowfuryAction>(ACTION_RAID + 6);
    e.Node<IccDbsTyphoonTrigger, IccDbsTyphoonAction>(ACTION_RAID + 5.5f);
    e.Node<IccDbsTricksTrigger, IccDbsTricksAction>(ACTION_RAID + 5.25f);
    e.Node<IccDbsBeastControlTrigger, IccDbsBeastControlAction>(ACTION_RAID + 5);
    e.Node<IccDbsMarkHealTrigger, IccDbsMarkHealAction>(ACTION_RAID + 4);
    e.Node<IccDbsFrostTrapTrigger, IccDbsFrostTrapAction>(ACTION_RAID + 3.5f);
    e.Node<IccDbsRighteousFuryTrigger, IccDbsRighteousFuryAction>(ACTION_RAID + 3);
    e.Node<IccDbsTargetTrigger, IccDbsTargetAction>(ACTION_RAID + 2);
    e.BetweenPulls(&InDbsRoom,
                   [](EncounterBuilder& s)
                   {
                       s.Node<IccDbsDemonicCircleTrigger, IccDbsDemonicCircleAction>(ACTION_RAID + 1.5f);
                       s.Node<IccDbsOpeningArmyTrigger, IccDbsOpeningArmyAction>(ACTION_RAID + 1.4f);
                       s.Node<IccDbsStandTrigger, IccDbsStandAction>(ACTION_RAID + 1, EncounterRow::Mover);
                   });

    e.LiveMultiplier<IccDbsAreaDamageMultiplier>(Family::Spell);
    e.LiveMultiplier<IccDbsBeaconDutyMultiplier>(Family::Spell);

    e.OwnTargeting("icc dbs targeting", Role::Any, &IccResolverPicks<&GetDbsTarget>,
                   Family::DpsAssist | Family::TankAssist | Family::DpsAoe);
    e.Block("icc dbs rune yield", Role::Tank, &IsDbsRuneYielding,
            Family::DpsAssist | Family::TankAssist | Family::DpsAoe | Family::AggressiveTarget |
                Family::AttackAnything | Family::AttackLeastHp | Family::AttackRti);
    e.BetweenPulls(&InDbsRoom,
                   [](EncounterBuilder& s)
                   {
                       s.OwnMovement("icc dbs slot hold", Role::Any, &IsDbsHoldingSpreadStand, Family::Attack,
                                     {IccDbsStandAction::Name, "reach party member to resurrect"});
                       s.OwnMovement("icc dbs tank hold", Role::Tank, &IsDbsHoldingTankStand,
                                     Family::Attack | Family::Reach, {IccDbsStandAction::Name});
                       s.Block("icc dbs spell movers", Role::Any, &IsDbsHoldingStand,
                               Family::Charge | Family::Blink | Family::Disengage);
                       s.Block("icc dbs army", Role::Any, &IsDbsArmyHeld, 0, {"army of the dead"});
                   });
    e.Block("icc dbs taunts", Role::Tank, &IsDbsLive, Family::Taunt);
    e.Block("icc dbs trap hold", Role::Any, &IsDbsLive, 0, {"freezing trap"});
    e.Block("icc dbs starfall hold", Role::Any, &IsDbsLive, 0, {"starfall"});
    e.Block("icc dbs tricks hold", Role::Any, &IsDbsStunRogue, 0,
            {"tricks of the trade", "tricks of the trade on main tank"});
    e.Block("icc dbs tank form", Role::Tank, &IsDbsLive, 0, {"caster form"});
    e.Block("icc dbs hand of protection reserve", Role::Any, &IsDbsLive, 0, {"hand of protection on party"});
    e.Block("icc dbs cover hold", Role::Any, &IsDbsLive, 0, {"divine sacrifice", "aura mastery", "divine hymn"});
    e.Block("icc dbs tank defensive hold", Role::Tank, &IsDbsTankDefensiveHeld, 0, HeldTankDefensiveNames());

    e.BetweenPulls(&InDbsRoom, [](EncounterBuilder& s) { s.Tick(&TickDbsEncounter); });
    e.OnFightEnd(&ResetDbsEncounter);
}
}

EncounterDefinition const& IccSaurfangDefinition()
{
    static EncounterDefinition const definition(ICC_BOSS_DEATHBRINGER_SAURFANG, BossStateGate,
                                                "deathbringer-saurfang", &DefineSaurfang);
    return definition;
}
