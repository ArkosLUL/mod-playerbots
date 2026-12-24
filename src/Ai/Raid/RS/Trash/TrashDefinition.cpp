/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSDefinitions.h"

#include "RSEncounterGate.h"
#include "Strategy.h"
#include "TrashActions.h"
#include "TrashMultipliers.h"
#include "TrashTriggers.h"

namespace Family = RaidEncounterRules::Family;

namespace
{
void DefineTrash(EncounterBuilder& e)
{
    e.Node<RsTrashMainTankTrigger, RsTrashMainTankAction>(ACTION_RAID + 6);
    e.Node<RsTrashAssistTankTrigger, RsTrashAssistTankAction>(ACTION_RAID + 6);
    e.Node<RsTrashRangedTrigger, RsTrashRangedAction>(ACTION_RAID + 5);
    e.Node<RsTrashMeleeFlankTrigger>("rear flank", ACTION_RAID + 5);
    e.Node<RsTrashAddsTrigger, RsTrashAddsAction>(ACTION_RAID + 5);
    e.Node<RsTrashAddsTrigger>("attack rti target", ACTION_RAID + 4);

    e.Multiplier<RsTrashAddsMultiplier>(Family::AnyMovement);
}
}

EncounterDefinition const& RsTrashDefinition()
{
    static EncounterDefinition const definition(RS_BOSS_NONE, RsTrashGate, nullptr, &DefineTrash);
    return definition;
}
