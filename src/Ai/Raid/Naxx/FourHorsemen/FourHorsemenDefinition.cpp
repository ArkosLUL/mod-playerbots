/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"

#include "EncounterHelpers.h"
#include "FourHorsemenBaiters.h"
#include "FourHorsemenFight.h"
#include "FourHorsemenStands.h"
#include "FourHorsemenState.h"
#include "FourHorsemenTanks.h"
#include "FourHorsemenTargets.h"
#include "FourHorsemenZones.h"
#include "RaidRows.h"
#include "Strategy.h"

using namespace NaxxFourHorsemen;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
bool TauntBaron(Player* bot) { return EncounterHelpers::CastClassTaunt(AiOf(bot), BaronToTaunt(bot)); }

void DefineFourHorsemen(EncounterBuilder& e)
{
    e.BetweenPulls(Rule<&InRoom>,
                   [](EncounterBuilder& s)
                   {
                       RaidRowBuilder(s).Node("four horsemen prepull off place", When(&StagePlace),
                                              "four horsemen prepull position", MoveTo(&StagePlace), ACTION_RAID,
                                              EncounterRow::Mover);
                       s.Block("four horsemen prepull", Role::Any, Rule<&Staged>, Family::Follow);
                   });

    RaidRowBuilder rows(e);
    rows.Node("four horsemen void zone", When(&ZoneStep), "four horsemen leave void zone", MoveTo(&ZoneStep),
              ACTION_EMERGENCY + 6, EncounterRow::Mover);
    rows.Node("horseman attractors", When(&BaitStand), "horseman attract alternatively", MoveTo(&BaitStand),
              ACTION_EMERGENCY + 5, EncounterRow::Mover);
    rows.Node("four horsemen tank cooldown due", WhenReady(&TankButton), "four horsemen tank cooldown",
              Press(&TankButton, "horsemen.defensive"), ACTION_EMERGENCY + 4);

    rows.Node("four horsemen baron free", When(&BaronToTaunt), "four horsemen taunt baron", Do(&TauntBaron),
              ACTION_RAID + 6);
    rows.Node("four horsemen redirect threat", When(&RedirectDue), "four horsemen redirect threat",
              Redirect(&RedirectTank, &RedirectDump), ACTION_RAID + 4);
    rows.Node("four horsemen off place", When(&Place), "four horsemen position", MoveTo(&Place), ACTION_RAID + 2,
              EncounterRow::Mover);
    rows.Node("horseman except attractors", WhenOffPick(&HorsemenTarget), "horseman attack in order",
              AttackPick(&HorsemenTarget), ACTION_RAID + 1);

    e.OwnTargeting("four horsemen targeting", Role::Any, Rule<&PicksTarget>);
    e.Block("four horsemen taunts", Role::Tank, Rule<&LeavesTaunts>, Family::Taunt);
    e.Block("four horsemen redirect owner", Role::Any, Rule<&Fighting>, 0,
            {"tricks of the trade on main tank", "misdirection on main tank"});
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "four horsemen burst hold", &VetoEarlyBurst);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "four horsemen threat release", &ReleaseThreat);

    e.OwnMovement("four horsemen place movement", Role::Any, Rule<&HoldsPlace>, Family::Attack);
    e.Block("four horsemen leap hold", Role::Any, Rule<&HoldsPlace>,
            Family::Charge | Family::Blink | Family::Disengage, {"killing spree", "intervene"});
    e.Block("four horsemen stand still", Role::Any, Rule<&Fighting>,
            Family::Follow | Family::Flee | Family::RunAway | Family::MoveRandom | Family::MoveOutOfCollision |
                Family::MoveOutOfEnemyContact | Family::CombatFormationMove | Family::AvoidAoe);
    e.Block("four horsemen circling", Role::Any, Rule<&ZoneAtTarget>, Family::SetBehind | Family::RearFlank);

    e.Tick(TickHorsemen);
    e.OnFightEnd(ResetHorsemen);
}
}

EncounterDefinition const& NaxxFourHorsemenDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_HORSEMAN, BossStateGate, "four horsemen",
                                                &DefineFourHorsemen);
    return definition;
}
