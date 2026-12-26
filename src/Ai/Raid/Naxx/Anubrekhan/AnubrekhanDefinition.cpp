/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"

#include "AnubrekhanFight.h"
#include "AnubrekhanStands.h"
#include "AnubrekhanState.h"
#include "AnubrekhanSwarm.h"
#include "AnubrekhanTargets.h"
#include "RaidRows.h"
#include "Strategy.h"

using namespace NaxxAnubrekhan;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
std::vector<std::string> const ASPECTS = {"aspect of the viper",  "aspect of the dragonhawk", "aspect of the hawk",
                                          "aspect of the monkey", "aspect of the cheetah",    "aspect of the pack"};

void DefineAnubrekhan(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("anub'rekhan pack due", When(&PackDue), "anub'rekhan aspect of the pack",
              Cast("aspect of the pack", &Self), ACTION_EMERGENCY + 7);
    rows.Node("anub'rekhan tank cooldown", WhenReady(&TankButton), "anub'rekhan tank cooldown",
              Press(&TankButton, "rekhan.defensive"), ACTION_EMERGENCY + 6);
    rows.Node("anub'rekhan locust swarm", When(&SwarmStand), "anub'rekhan swarm position", MoveTo(&SwarmStand),
              ACTION_EMERGENCY + 5, EncounterRow::Mover);

    rows.Node("anub'rekhan redirect due", When(&RedirectDue), "anub'rekhan redirect threat",
              Redirect(&RedirectTank, &RedirectDump), ACTION_RAID + 3);
    rows.Node("anub'rekhan scarabs near", When(&ScarabToNova), "anub'rekhan frost nova",
              Cast("frost nova", &ScarabToNova), ACTION_RAID + 2.5f);
    rows.Node("anub'rekhan guards held", When(&GuardStand), "anub'rekhan guard place", MoveTo(&GuardStand),
              ACTION_RAID + 2, EncounterRow::Mover);
    rows.Node("anub'rekhan off place", When(&Place), "anub'rekhan position", MoveTo(&Place), ACTION_RAID + 2,
              EncounterRow::Mover);
    rows.Node("anub'rekhan off target", WhenOffPick(&RekhanTarget), "anub'rekhan choose target",
              AttackPick(&RekhanTarget), ACTION_RAID + 1);

    e.OwnTargeting("anub'rekhan targeting", Role::Any, Rule<&PicksTarget>);
    e.Block("anub'rekhan redirect owner", Role::Any, Rule<&Fighting>, 0,
            {"tricks of the trade on main tank", "misdirection on main tank"});
    e.Block("anub'rekhan pack keep", Role::Any, Rule<&CarriesPack>, 0, ASPECTS);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "anub'rekhan burst hold", &VetoBurst);

    e.Exclusive("anub'rekhan kite first", Role::Tank, Rule<&Kites>, 0, {"anub'rekhan swarm position"});
    e.OwnMovement("anub'rekhan boss tank movement", Role::Tank, Rule<&IsBossTank>);
    e.OwnMovement("anub'rekhan guard tank movement", Role::Tank, Rule<&HoldsGuards>, Family::Attack);
    e.OwnMovement("anub'rekhan slot movement", Role::Any, Rule<&HoldsSlot>, Family::Attack);
    e.OwnMovement("anub'rekhan wall movement", Role::Melee, Rule<&WaitsAtWall>, Family::Attack);
    e.Block("anub'rekhan swarm leap hold", Role::Any, Rule<&PlacedInSwarm>,
            Family::Charge | Family::Blink | Family::Disengage, {"killing spree"});

    e.Tick(TickAnubrekhan);
    e.OnFightEnd(ResetAnubrekhan);
}
}

EncounterDefinition const& NaxxAnubrekhanDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_ANUB, BossStateGate, "anub'rekhan", &DefineAnubrekhan);
    return definition;
}
