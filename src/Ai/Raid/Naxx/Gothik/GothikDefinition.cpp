/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"
#include "EncounterHelpers.h"
#include "GothikFight.h"
#include "GothikStands.h"
#include "GothikState.h"
#include "GothikSupport.h"
#include "GothikTargets.h"
#include "NaxxInterrupts.h"
#include "NaxxSupport.h"
#include "RaidRows.h"
#include "Strategy.h"

using namespace NaxxGothik;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
bool CurePlague(Player* bot) { return CureDisease(bot, PlaguedPatient(bot)); }
bool TauntTarget(Player* bot) { return EncounterHelpers::CastClassTaunt(AiOf(bot), UnitToTaunt(bot)); }

void DefineGothik(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("gothik tank cooldown due", WhenReady(&TankButton), "gothik tank cooldown",
              Press(&TankButton, "gothik.defensive"), ACTION_EMERGENCY + 4);
    rows.Node("gothik shadow bolt", When(&KickDue), "gothik interrupt", Do(&Kick), ACTION_EMERGENCY + 3);

    rows.Node("gothik death plague", When(&PlaguedPatient), "gothik cure plague", Do(&CurePlague), ACTION_RAID + 7);
    rows.Node("gothik target on other", When(&UnitToTaunt), "gothik taunt", Do(&TauntTarget), ACTION_RAID + 6);
    rows.Node("gothik knight near", When(&KnightStep), "gothik leave knight", MoveTo(&KnightStep), ACTION_RAID + 5,
              EncounterRow::Mover);
    rows.Node("gothik wrong side", When(&WayBack), "gothik stay on living side", MoveTo(&WayBack), ACTION_RAID + 4,
              EncounterRow::Mover);
    rows.Node("gothik off place", When(&Place), "gothik position", MoveTo(&Place), ACTION_RAID + 2,
              EncounterRow::Mover);
    rows.Node("gothik", WhenOffPick(&GothikTarget), "gothik choose target", AttackPick(&GothikTarget), ACTION_RAID + 1);

    e.OwnTargeting("gothik targeting", Role::Any, Rule<&PicksTarget>);
    e.Block("gothik taunts", Role::Tank, Rule<&Fighting>, Family::Taunt);
    e.Block("gothik cures", Role::Any, Rule<&Fighting>, 0, CLASS_DISEASE_CURES);
    e.Block("gothik kicks", Role::Any, Rule<&IsDown>, 0, CLASS_INTERRUPTS);
    e.Block("gothik redirect", Role::Any, Rule<&Fighting>, 0,
            {"tricks of the trade on main tank", "misdirection on main tank"});
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "gothik burst hold", &VetoEarlyBurst);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "gothik threat release", &ReleaseThreat);

    e.OwnMovement("gothik place movement", Role::Any, Rule<&HoldsPlace>, Family::Attack);
    e.Block("gothik leap hold", Role::Any, Rule<&HoldsPlace>, Family::Charge | Family::Blink | Family::Disengage,
            {"killing spree", "intervene"});
    e.Block("gothik stand still", Role::Any, Rule<&Fighting>,
            Family::Follow | Family::Flee | Family::RunAway | Family::MoveRandom | Family::MoveOutOfCollision |
                Family::MoveOutOfEnemyContact | Family::CombatFormationMove | Family::AvoidAoe);

    e.Tick(TickGothik);
    e.OnFightEnd(ResetGothik);
}
}

EncounterDefinition const& NaxxGothikDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_GOTHIK, BossStateGate, "gothik the harvester",
                                                &DefineGothik);
    return definition;
}
