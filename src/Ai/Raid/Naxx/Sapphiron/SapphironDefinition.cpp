/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"
#include "NaxxSupport.h"
#include "RaidRows.h"
#include "SapphironChill.h"
#include "SapphironFight.h"
#include "SapphironFlight.h"
#include "SapphironStands.h"
#include "SapphironState.h"
#include "SapphironSupport.h"
#include "Strategy.h"

using namespace NaxxSapphiron;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineSapphiron(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("sapphiron out of cover", When(&HideStand), "sapphiron hide position", MoveTo(&HideStand),
              ACTION_EMERGENCY + 9, EncounterRow::Mover);
    rows.Node("sapphiron life drain", When(&DrainedPatient), "sapphiron remove curse",
              Do([](Player* bot) { return CureCurse(bot, DrainedPatient(bot)); }), ACTION_EMERGENCY + 8);
    rows.Node("sapphiron raid save due", When(&RaidSaveDue), "sapphiron raid save", Do(&CastRaidSave),
              ACTION_EMERGENCY + 7);
    rows.Node("sapphiron chill", When(&ChillStep), "sapphiron avoid chill", MoveTo(&ChillStep), ACTION_EMERGENCY + 6,
              EncounterRow::Mover);

    rows.Node("sapphiron frost aura due", When(&FrostAuraDue), "sapphiron frost aura", Do(&RaiseFrostAura),
              ACTION_RAID + 4);
    rows.Node("sapphiron frost totem due", When(&FrostTotemDue), "sapphiron frost totem", Do(&DropFrostTotem),
              ACTION_RAID + 3);
    rows.Node("sapphiron off place", When(&Place), "sapphiron position", MoveTo(&Place), ACTION_RAID + 2,
              EncounterRow::Mover);
    rows.Node("sapphiron off target", WhenOffPick(&SapphironTarget), "sapphiron choose target",
              AttackPick(&SapphironTarget), ACTION_RAID + 1);

    e.OwnTargeting("sapphiron targeting", Role::Any, Rule<&PicksTarget>);
    e.Block("sapphiron breath stop", Role::Any, Rule<&AttackHeld>,
            Family::Attack | Family::PetAttack | Family::DropTarget | Family::Taunt | Family::DebuffOnAttacker);
    e.LiveMultiplier<RaidVeto>(Family::Spell, "sapphiron breath spell stop", &VetoAttack);
    e.LiveMultiplier<RaidVeto>(Family::Spell | Family::Melee | Family::DebuffOnAttacker, "sapphiron threat hold",
                               &VetoThreat);
    e.Block("sapphiron taunts", Role::Tank, Rule<&LeavesTaunts>, Family::Taunt);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "sapphiron burst hold", &VetoBurst);
    e.Block("sapphiron icebolt keep", Role::Any, Rule<&Fighting>, 0, BOLT_BREAKERS);

    e.Block("sapphiron curse owner", Role::Any, Rule<&Fighting>, 0, CLASS_CURSE_CURES);
    e.Block("sapphiron raid save keep", Role::Any, Rule<&Fighting>, 0, {"aura mastery", "divine sacrifice"});
    e.Block("sapphiron frost aura hold", Role::Any, Rule<&HoldsFrostAura>, 0, OTHER_PALADIN_AURAS);
    e.Block("sapphiron fire totem keep", Role::Any, Rule<&IsTotemShaman>, 0, OTHER_FIRE_TOTEMS);

    e.Block("sapphiron leap hold", Role::Any, Rule<&Fighting>, Family::Charge | Family::Blink | Family::Disengage,
            {"killing spree", "intervene"});
    e.OwnMovement("sapphiron place movement", Role::Any, Rule<&HoldsPlace>, Family::Attack);
    e.OwnMovement("sapphiron tank movement", Role::Tank, Rule<&TakesHim>);

    e.Tick(TickSapphiron);
    e.OnFightEnd(ResetSapphiron);
}
}

EncounterDefinition const& NaxxSapphironDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_SAPPHIRON, BossStateGate, "sapphiron", &DefineSapphiron);
    return definition;
}
