/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCDefinitions.h"

#include "FrostGiantActions.h"
#include "FrostGiantPlague.h"
#include "FrostGiantState.h"
#include "FrostGiantTriggers.h"
#include "ICCData.h"
#include "ICCEncounterGate.h"
#include "Strategy.h"

using namespace IccFrostGiant;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineFrostGiant(EncounterBuilder& e)
{
    e.Node<IccRottingFrostGiantPlagueTrigger, IccRottingFrostGiantPlagueAction>(ACTION_RAID + 5, EncounterRow::Mover);

    e.Exclusive("rotting frost giant plague", Role::Any, &RfgPlagueDuty, 0, {IccRottingFrostGiantPlagueAction::Name});
    e.Block("rotting frost giant plague band", Role::Any, &RfgNearCarrier,
            Family::Reach | Family::ReachHeal | Family::Follow | Family::CombatFormationMove | Family::Charge);

    e.Tick(&RfgTick);
}
}

EncounterDefinition const& IccFrostGiantDefinition()
{
    static EncounterDefinition const definition(ICC_BOSS_NONE,
                                                UnitGate<NPC_ROTTING_FROST_GIANT_10, NPC_ROTTING_FROST_GIANT_25>,
                                                "rotting-frost-giant", &DefineFrostGiant);
    return definition;
}
