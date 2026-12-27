/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadChains.h"
#include "KelthuzadFight.h"
#include "KelthuzadHazards.h"
#include "KelthuzadInterrupts.h"
#include "KelthuzadStands.h"
#include "KelthuzadState.h"
#include "KelthuzadSupport.h"
#include "KelthuzadTargets.h"
#include "NaxxDefinitions.h"
#include "NaxxInterrupts.h"
#include "RaidRows.h"
#include "Strategy.h"

using namespace NaxxKelthuzad;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineKelthuzad(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("kel'thuzad frostbolt", When(&InterruptDue), "kel'thuzad interrupt", Do(&Interrupt),
              ACTION_EMERGENCY + 9);
    rows.Node("kel'thuzad frozen in fissure", When(&FrozenShield), "kel'thuzad shield in fissure",
              Do(&RaiseFrozenShield), ACTION_EMERGENCY + 10);
    rows.Node("kel'thuzad shadow fissure", When(&FissureStep), "kel'thuzad flee shadow fissure",
              MoveTo(&FissureStep), ACTION_EMERGENCY + 8, EncounterRow::Mover);
    rows.Node("kel'thuzad chains", When(&ControlDue), "kel'thuzad control chained", Do(&ControlChained),
              ACTION_EMERGENCY + 7);
    rows.Node("kel'thuzad chained out of range", When(&ControlStand), "kel'thuzad reach chained",
              MoveTo(&ControlStand), ACTION_EMERGENCY + 6, EncounterRow::Mover);
    rows.Node("kel'thuzad frost blast", When(&FrozenPatient), "kel'thuzad heal frost blast", Do(&HealFrozen),
              ACTION_EMERGENCY + 5);
    rows.Node("kel'thuzad tank cooldown due", WhenReady(&TankButton), "kel'thuzad tank cooldown",
              Press(&TankButton, "kel.defensive"), ACTION_EMERGENCY + 4);
    rows.Node("kel'thuzad raid save due", When(&RaidSaveDue), "kel'thuzad raid save", Do(&CastRaidSave),
              ACTION_EMERGENCY + 4);

    rows.Node("kel'thuzad weaver near", When(&WeaverStep), "kel'thuzad step from weaver", MoveTo(&WeaverStep),
              ACTION_RAID + 4, EncounterRow::Mover);
    rows.Node("kel'thuzad pets astray", When(&PetsAstray), "kel'thuzad recall pets", Do(&RecallPets),
              ACTION_RAID + 3);
    rows.Node("kel'thuzad off place", When(&Place), "kel'thuzad position", MoveTo(&Place), ACTION_RAID + 2,
              EncounterRow::Mover);
    rows.Node("kel'thuzad off target", When(&TargetDue), "kel'thuzad choose target", Tank(&TakeTarget),
              ACTION_RAID + 1);

    e.OwnTargeting("kel'thuzad targeting", Role::Any, Rule<&PicksTarget>);
    e.Block("kel'thuzad dot hold", Role::Any, Rule<&HoldsDots>, Family::DebuffOnAttacker);
    e.Block("kel'thuzad guardian spare", Role::Any, Rule<&SparesGuardians>, 0, GUARDIAN_AREA_STOPS);
    e.Block("kel'thuzad pet leash", Role::Any, Rule<&InAddsPhase>, Family::PetAttack, ADDS_PHASE_STOPS);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "kel'thuzad burst hold", &VetoBurst);

    e.Block("kel'thuzad interrupt owner", Role::Any, Rule<&InFight>, 0, CLASS_INTERRUPTS);
    e.Block("kel'thuzad chained", Role::Any, Rule<&ServesHim>, Family::Spell | Family::Attack | Family::PetAttack);
    e.Block("kel'thuzad control first", Role::Any, Rule<&Controls>, Family::Spell);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "kel'thuzad friendly fire", &VetoFriendlyFire);
    e.Block("kel'thuzad raid save keep", Role::Any, Rule<&Fighting>, 0, RAID_SAVES);

    e.Block("kel'thuzad leap hold", Role::Any, Rule<&HoldsPlace>, Family::Charge | Family::Blink | Family::Disengage,
            {"killing spree", "intervene"});
    e.OwnMovement("kel'thuzad place movement", Role::Any, Rule<&HoldsPlace>, Family::Attack);
    e.OwnMovement("kel'thuzad melee movement", Role::Any, Rule<&GoesToTarget>);

    e.Tick(TickKelthuzad);
    e.OnFightEnd(ResetKelthuzad);
}
}

EncounterDefinition const& NaxxKelthuzadDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_KELTHUZAD, BossStateGate, "kel'thuzad", &DefineKelthuzad);
    return definition;
}
