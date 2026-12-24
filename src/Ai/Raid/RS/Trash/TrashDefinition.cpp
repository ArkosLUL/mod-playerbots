/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSDefinitions.h"

#include "RSEncounterGate.h"
#include "RaidBurstWindow.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"
#include "TrashActions.h"
#include "TrashCommon.h"
#include "TrashMultipliers.h"
#include "TrashState.h"
#include "TrashTriggers.h"

using namespace RsTrash;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineTrash(EncounterBuilder& e)
{
    e.LiveMultiplier<RaidBurstWindowMultiplier>(Family::AnyAction, "rs trash burst", &TrashBurst);

    e.Node<RsTrashStepTrigger, RsTrashStepAction>(ACTION_EMERGENCY + 5, EncounterRow::Mover);
    e.Node<RsTrashInterruptTrigger, RsTrashInterruptAction>(ACTION_RAID + 10);
    e.Node<RsTrashTauntTrigger, RsTrashTauntAction>(ACTION_RAID + 9);
    e.Node<RsTrashDefensiveTrigger, RsTrashDefensiveAction>(ACTION_RAID + 8);
    e.Node<RsTrashRedirectTrigger, RsTrashRedirectAction>(ACTION_RAID + 7);
    e.Node<RsTrashStandTrigger, RsTrashStandAction>(ACTION_RAID + 6, EncounterRow::Mover);
    e.Node<RsTrashDisarmTrigger, RsTrashDisarmAction>(ACTION_RAID + 5);
    e.Node<RsTrashTargetTrigger, RsTrashTargetAction>(ACTION_RAID + 3);
    e.Node<RsTrashMeleeFlankTrigger>("rear flank", ACTION_RAID + 2);

    e.LiveMultiplier<RsTrashAreaHoldMultiplier>(Family::Spell);

    e.OwnMovement("rs trash places", Role::Any, &HoldsTrashStand, Family::Attack);
    e.Block("rs trash leaps", Role::Any, &HoldsTrashStand, Family::Charge | Family::Blink | Family::Disengage);
    e.OwnTargeting("rs trash targeting", Role::Any, &OwnsTrashTargeting, RS_TARGET_PICKERS);
    e.Block("rs trash taunts", Role::Tank, &IsTrashLive, Family::Taunt);
    e.Block("rs trash tank defensive hold", Role::Tank, &IsTrashDefensiveHeld, 0, HeldTankDefensiveNames());
    e.Block("rs trash interrupt hold", Role::Any, &HoldsTrashInterrupts, 0, TrashInterruptNodes());

    e.Tick(&TickTrash);
    e.OnFightEnd(&ResetTrash);
}
}

EncounterDefinition const& RsTrashDefinition()
{
    static EncounterDefinition const definition(RS_BOSS_NONE, RsTrashGate, "rs-trash", &DefineTrash);
    return definition;
}
