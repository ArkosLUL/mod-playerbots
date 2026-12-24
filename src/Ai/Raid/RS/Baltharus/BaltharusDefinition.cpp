/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSDefinitions.h"

#include "BaltharusActions.h"
#include "BaltharusCommon.h"
#include "BaltharusMultipliers.h"
#include "BaltharusState.h"
#include "BaltharusTriggers.h"
#include "RSEncounterGate.h"
#include "RaidBurstWindow.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace RsBaltharus;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineBaltharus(EncounterBuilder& e)
{
    e.LiveMultiplier<RaidTankHoldMultiplier>(Family::AnyAction);

    e.Node<RsBaltharusTauntTrigger, RsBaltharusTauntAction>(ACTION_RAID + 9);
    e.Node<RsBaltharusDefensiveTrigger, RsBaltharusDefensiveAction>(ACTION_RAID + 8);
    e.Node<RsBaltharusRunTrigger, RsBaltharusRunAction>(ACTION_RAID + 7, EncounterRow::Mover);
    e.Node<RsBaltharusStandTrigger, RsBaltharusStandAction>(ACTION_RAID + 6, EncounterRow::Mover);
    e.Node<RsBaltharusYieldTrigger, RsBaltharusYieldAction>(ACTION_RAID + 5);
    e.Node<RsBaltharusTankHotTrigger, RsBaltharusTankHotAction>(ACTION_RAID + 4);
    e.Node<RsBaltharusTargetTrigger, RsBaltharusTargetAction>(ACTION_RAID + 3);
    e.Node<RsBaltharusMeleeFlankTrigger>("rear flank", ACTION_RAID + 2);

    e.LiveMultiplier<RsBaltharusYieldMultiplier>(Family::Spell | Family::Melee);

    e.OwnMovement("rs baltharus places", Role::Any, &HoldsBaltharusStand, Family::Attack);
    e.Block("rs baltharus leaps", Role::Any, &HoldsBaltharusStand, Family::Charge | Family::Blink | Family::Disengage);
    e.OwnTargeting("rs baltharus targeting", Role::Any, &RsResolverPicks<&GetBaltharusTarget>, RS_TARGET_PICKERS);
    e.Block("rs baltharus taunts", Role::Tank, &IsBaltharusLive, Family::Taunt);
    e.Block("rs baltharus tank defensive hold", Role::Tank, &IsBaltharusDefensiveHeld, 0, HeldTankDefensiveNames());

    e.Tick(&TickBaltharus);
    e.OnFightEnd(&ResetBaltharus);
}
}

EncounterDefinition const& RsBaltharusDefinition()
{
    static EncounterDefinition const definition(RS_BOSS_BALTHARUS_THE_WARBORN, BossStateGate, "baltharus-the-warborn",
                                                &DefineBaltharus);
    return definition;
}
