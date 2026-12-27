/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"

#include "MaexxnaCocoons.h"
#include "MaexxnaFight.h"
#include "MaexxnaPoison.h"
#include "MaexxnaSpray.h"
#include "MaexxnaStands.h"
#include "MaexxnaState.h"
#include "MaexxnaTargets.h"
#include "NaxxSupport.h"
#include "RaidRows.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace NaxxMaexxna;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineMaexxna(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("maexxna poisoned", When(&PoisonedPatient), "maexxna cure poison",
              Do([](Player* bot) { return CurePoison(bot, PoisonedPatient(bot)); }), ACTION_EMERGENCY + 7);
    rows.Node("maexxna tank cooldown", WhenReady(&TankButton), "maexxna tank cooldown",
              Press(&TankButton, "maexxna.defensive"), ACTION_EMERGENCY + 6);
    rows.Node("maexxna tank save due", When(&TankSaveDue), "maexxna tank save", Do(&SaveTank), ACTION_EMERGENCY + 5);
    rows.Node("maexxna abolish due", When(&AbolishPatient), "maexxna abolish poison",
              Cast(SPELL_ABOLISH_POISON, &AbolishPatient), ACTION_EMERGENCY + 4);

    rows.Node("maexxna spray coming", When(&TankHealDue), "maexxna heal tank", Do(&HealTank), ACTION_RAID + 8);
    rows.Node("maexxna cocoon out of reach", When(&CrewStand), "maexxna cocoon position", MoveTo(&CrewStand),
              ACTION_RAID + 7, EncounterRow::Mover);
    rows.Node("maexxna totem out of reach", When(&TotemStand), "maexxna totem position", MoveTo(&TotemStand),
              ACTION_RAID + 6, EncounterRow::Mover);
    rows.Node("maexxna cleansing totem due", When(&TotemDue), "maexxna cleansing totem", Do(&DropCleansingTotem),
              ACTION_RAID + 6);
    rows.Node("maexxna spiderlings near", When(&SpiderlingToNova), "maexxna frost nova",
              Cast("frost nova", &SpiderlingToNova), ACTION_RAID + 5);
    rows.Node("maexxna wave coming", When(&FrostTrapDue), "maexxna frost trap", Cast(SPELL_FROST_TRAP, &Self),
              ACTION_RAID + 5);
    rows.Node("maexxna off place", When(&Place), "maexxna position", MoveTo(&Place), ACTION_RAID + 2,
              EncounterRow::Mover);
    rows.Node("maexxna off target", WhenOffPick(&MaexxnaTarget), "maexxna choose target",
              AttackPick(&MaexxnaTarget), ACTION_RAID + 1);

    e.OwnTargeting("maexxna targeting", Role::Any, Rule<&PicksTarget>);
    e.LiveMultiplier<RaidVeto>(Family::Spell | Family::Melee | Family::DebuffOnAttacker, "maexxna threat hold",
                               &VetoThreat);
    e.Block("maexxna taunts", Role::Tank, Rule<&LeavesTaunts>, Family::Taunt);

    e.Block("maexxna poison owner", Role::Any, Rule<&Fighting>, 0, CLASS_POISON_CURES);
    e.Block("maexxna water totem keep", Role::Any, Rule<&IsTotemShaman>, 0, OTHER_WATER_TOTEMS);
    e.Block("maexxna tank defensive hold", Role::Tank, Rule<&SavesTankButtons>, 0, HeldTankDefensiveNames());

    e.Block("maexxna avoid aoe", Role::Any, Rule<&Fighting>, Family::AvoidAoe);
    e.Block("maexxna leap hold", Role::Any, Rule<&HoldsPlace>, Family::Charge | Family::Blink | Family::Disengage);
    e.OwnMovement("maexxna place movement", Role::Any, Rule<&HoldsPlace>, Family::Attack);

    e.Tick(TickMaexxna);
    e.OnFightEnd(ResetMaexxna);
}
}

EncounterDefinition const& NaxxMaexxnaDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_MAEXXNA, BossStateGate, "maexxna", &DefineMaexxna);
    return definition;
}
