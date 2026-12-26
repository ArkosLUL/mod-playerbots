/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"
#include "GrobbulusFight.h"
#include "GrobbulusInjections.h"
#include "GrobbulusSlimes.h"
#include "GrobbulusStands.h"
#include "GrobbulusState.h"
#include "NaxxSupport.h"
#include "RaidRows.h"
#include "Strategy.h"

using namespace NaxxGrobbulus;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineGrobbulus(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("grobbulus spray due", WhenReady(&SprayButton), "grobbulus tank cooldown",
              Press(&SprayButton, "grobbulus.defensive"), ACTION_EMERGENCY + 3);
    rows.Node("mutating injection", When(&SpotOf), "grobbulus move away", MoveTo(&SpotOf), ACTION_EMERGENCY + 2,
              EncounterRow::Mover);
    rows.Node("grobbulus raid low", When(&RaidLowAfterBlast), "grobbulus raid cooldown", Do(&CastLowRaidCover),
              ACTION_EMERGENCY + 1);

    rows.Node("mutating injection clear", When(&InjectionToCure), "grobbulus cure injection", Do(&CureInjection),
              ACTION_RAID + 5);
    rows.Node("grobbulus cloud", When(&TankPlace), "rotate grobbulus", MoveTo(&TankPlace), ACTION_RAID + 4,
              EncounterRow::Mover);
    rows.Node("grobbulus off camp", When(&CampPlace), "grobbulus move center", MoveTo(&CampPlace), ACTION_RAID + 3,
              EncounterRow::Mover);
    rows.Node("grobbulus off place", When(&FightPlace), "grobbulus position", MoveTo(&FightPlace), ACTION_RAID + 2,
              EncounterRow::Mover);
    rows.Node("grobbulus off target", WhenOffPick(&GrobbulusTarget), "grobbulus choose target",
              AttackPick(&GrobbulusTarget), ACTION_RAID + 1);

    e.OwnTargeting("grobbulus targeting", Role::Any, Rule<&PicksTarget>);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "grobbulus burst hold", &VetoEarlyBurst);
    e.LiveMultiplier<RaidVeto>(Family::Spell | Family::Melee | Family::DebuffOnAttacker, "grobbulus threat brake",
                               &VetoThreat);
    e.Block("grobbulus taunts", Role::Tank, Rule<&LeavesTaunts>, Family::Taunt);

    e.OwnMovement("grobbulus place movement", Role::Any, Rule<&HoldsPlace>, Family::Attack);
    e.Block("grobbulus leaps", Role::Any, Rule<&HoldsPlace>, Family::Charge | Family::Blink | Family::Disengage,
            {"killing spree"});
    e.Block("grobbulus", Role::Any, Rule<&Fighting>,
            Family::CombatFormationMove | Family::TankFace | Family::SetBehind);

    e.Tick(TickGrobbulus);
    e.OnFightEnd(ResetGrobbulus);
}
}

EncounterDefinition const& NaxxGrobbulusDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_GROBBULUS, BossStateGate, "grobbulus", &DefineGrobbulus);
    return definition;
}
