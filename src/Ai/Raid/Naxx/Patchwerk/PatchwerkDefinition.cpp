/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"
#include "PatchwerkFight.h"
#include "PatchwerkHealing.h"
#include "PatchwerkSoakers.h"
#include "PatchwerkStands.h"
#include "PatchwerkState.h"
#include "PatchwerkThreat.h"
#include "RaidRows.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace NaxxPatchwerk;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefinePatchwerk(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("patchwerk soaker low", When(&HealthstoneDue), "patchwerk healthstone", Do(&UseHealthstone),
              ACTION_EMERGENCY + 5);
    rows.Node("patchwerk frenzy save due", When(&FrenzySave), "patchwerk frenzy save", Do(&CastFrenzySave),
              ACTION_EMERGENCY + 4);
    rows.Node("patchwerk soaker button due", WhenReady(&SoakerButton), "patchwerk tank cooldown",
              Press(&SoakerButton, "patchwerk.defensive"), ACTION_EMERGENCY + 3);

    rows.Node("patchwerk off place", When(&Place), "patchwerk position", MoveTo(&Place), ACTION_RAID + 8,
              EncounterRow::Mover);
    rows.Node("patchwerk spike heal", When(&SpikeHealDue), "patchwerk spike heal", Do(&CastSpikeHeal),
              ACTION_RAID + 7);
    rows.Node("patchwerk beacon due", When(&BeaconDue), "patchwerk beacon", Cast(SPELL_BEACON_OF_LIGHT, &BeaconDue),
              ACTION_RAID + 6);
    rows.Node("patchwerk shield due", When(&ShieldDue), "patchwerk shield", Cast("power word: shield", &ShieldDue),
              ACTION_RAID + 5);
    rows.Node("patchwerk heal ahead", When(&HealAheadDue), "patchwerk heal ahead", Do(&CastHealAhead),
              ACTION_RAID + 4);
    rows.Node("patchwerk tank hurt", When(&LowTankOnDuty), "patchwerk heal tank", Do(&HealTankOnDuty),
              ACTION_RAID + 3);
    rows.Node("patchwerk redirect threat", When(&RedirectDue), "patchwerk redirect threat",
              Redirect(&RedirectTank, &RedirectDump), ACTION_RAID + 2);
    rows.Node("patchwerk off target", WhenOffPick(&PatchwerkTarget), "patchwerk choose target",
              AttackPick(&PatchwerkTarget), ACTION_RAID + 1);

    e.OwnTargeting("patchwerk targeting", Role::Any, Rule<&PicksTarget>);
    e.LiveMultiplier<RaidVeto>(Family::Spell | Family::Melee | Family::DebuffOnAttacker, "patchwerk threat brake",
                               &VetoThreat);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "patchwerk burst hold", &VetoEarlyBurst);
    e.Block("patchwerk taunts", Role::Tank, Rule<&LeavesTaunts>, Family::Taunt);
    e.Block("patchwerk redirect owner", Role::Any, Rule<&Fighting>, 0,
            {"tricks of the trade on main tank", "misdirection on main tank"});
    e.Block("patchwerk tank defensive hold", Role::Any, Rule<&SavesButtons>, 0, HeldTankDefensiveNames());
    e.Block("patchwerk beacon owner", Role::Any, Rule<&KeepsBeacon>, 0,
            {"beacon of light on tank", "beacon of light on main tank"});

    e.OwnMovement("patchwerk place movement", Role::Any, Rule<&HoldsPlace>, Family::Attack);
    e.OwnMovement("patchwerk main tank movement", Role::Any, Rule<&HoldsHim>);
    e.Block("patchwerk leaps", Role::Any, Rule<&HoldsPlace>, Family::Charge | Family::Blink | Family::Disengage,
            {"killing spree"});

    e.Tick(TickPatchwerk);
    e.OnFightEnd(ResetPatchwerk);
}
}

EncounterDefinition const& NaxxPatchwerkDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_PATCHWERK, BossStateGate, "patchwerk", &DefinePatchwerk);
    return definition;
}
