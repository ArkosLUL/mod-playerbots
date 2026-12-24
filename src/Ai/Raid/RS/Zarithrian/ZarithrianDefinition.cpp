/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSDefinitions.h"

#include "RSEncounterGate.h"
#include "RaidBurstWindow.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"
#include "ZarithrianActions.h"
#include "ZarithrianCommon.h"
#include "ZarithrianMultipliers.h"
#include "ZarithrianState.h"
#include "ZarithrianTriggers.h"

using namespace RsZarithrian;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineZarithrian(EncounterBuilder& e)
{
    e.LiveMultiplier<RaidTankHoldMultiplier>(Family::AnyAction);
    e.LiveMultiplier<RaidBurstWindowMultiplier>(Family::AnyAction, "rs zarithrian burst", &ZarithrianBurst);

    e.Node<RsZarithrianShieldTrigger, RsZarithrianShieldAction>(ACTION_RAID + 10);
    e.Node<RsZarithrianTauntTrigger, RsZarithrianTauntAction>(ACTION_RAID + 9);
    e.Node<RsZarithrianFearAnswerTrigger, RsZarithrianFearAnswerAction>(ACTION_RAID + 8.5f);
    e.Node<RsZarithrianDefensiveTrigger, RsZarithrianDefensiveAction>(ACTION_RAID + 8);
    e.Node<RsZarithrianRedirectTrigger, RsZarithrianRedirectAction>(ACTION_RAID + 7);
    e.Node<RsZarithrianStandTrigger, RsZarithrianStandAction>(ACTION_RAID + 6, EncounterRow::Mover);
    e.Node<RsZarithrianYieldTrigger, RsZarithrianYieldAction>(ACTION_RAID + 5);
    e.Node<RsZarithrianTargetTrigger, RsZarithrianTargetAction>(ACTION_RAID + 3);

    e.LiveMultiplier<RsZarithrianYieldMultiplier>(Family::Spell | Family::Melee);
    e.LiveMultiplier<RsZarithrianTotemGuardMultiplier>(Family::Spell);

    e.OwnMovement("rs zarithrian places", Role::Any, &HoldsZarithrianStand, Family::Attack);
    e.Block("rs zarithrian leaps", Role::Any, &HoldsZarithrianStand,
            Family::Charge | Family::Blink | Family::Disengage);
    e.OwnTargeting("rs zarithrian targeting", Role::Any, &RsResolverPicks<&GetZarithrianTarget>, RS_TARGET_PICKERS);
    e.Block("rs zarithrian taunts", Role::Tank, &IsZarithrianLive, Family::Taunt);
    e.Block("rs zarithrian tank defensive hold", Role::Tank, &IsZarithrianDefensiveHeld, 0, HeldTankDefensiveNames());
    e.Block("rs zarithrian shield hold", Role::Tank, &IsZarithrianLive, 0, {"divine shield"});
    e.Block("rs zarithrian fear ward hold", Role::Any, &IsZarithrianLive, 0, {"fear ward on main tank"});
    e.Block("rs zarithrian redirect hold", Role::Any, &IsZarithrianRedirecting, 0,
            {"misdirection on main tank", "tricks of the trade", "tricks of the trade on main tank"});

    e.BetweenPulls(&IsNearZarithrianRoom,
                   [](EncounterBuilder& s)
                   {
                       s.Node<RsZarithrianPullTrigger, RsZarithrianPullAction>(ACTION_RAID + 9);
                       s.Node<RsZarithrianApproachTrigger, RsZarithrianApproachAction>(ACTION_RAID + 6);
                       s.OwnMovement("rs zarithrian keeps off", Role::Any, &IsKeptOffZarithrian, 0,
                                     {RsZarithrianApproachAction::Name});
                       s.Block("rs zarithrian waits for the tank", Role::NonTank, &WaitsForZarithrianPull,
                               Family::Attack | Family::Melee | Family::Reach | Family::Charge | Family::Spell);
                       s.Tick(&TickZarithrian);
                   });
    e.OnFightEnd(&ResetZarithrian);
}
}

EncounterDefinition const& RsZarithrianDefinition()
{
    static EncounterDefinition const definition(RS_BOSS_GENERAL_ZARITHRIAN, BossStateGate, "general-zarithrian",
                                                &DefineZarithrian);
    return definition;
}
