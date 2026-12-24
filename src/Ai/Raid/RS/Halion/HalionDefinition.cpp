/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSDefinitions.h"

#include "HalionAddsActions.h"
#include "HalionAddsTriggers.h"
#include "HalionPhaseThreeActions.h"
#include "HalionPhaseThreeMultipliers.h"
#include "HalionPhaseThreeTriggers.h"
#include "HalionPhysicalActions.h"
#include "HalionPhysicalMultipliers.h"
#include "HalionPhysicalTriggers.h"
#include "HalionState.h"
#include "HalionTwilightActions.h"
#include "HalionTwilightMultipliers.h"
#include "HalionTwilightTriggers.h"
#include "RSEncounterGate.h"
#include "Strategy.h"

using namespace RsHalion;

namespace Family = RaidEncounterRules::Family;

namespace
{
void DefineHalion(EncounterBuilder& e)
{
    e.Node<RsHalionStartPositionTrigger, RsHalionStartPositionAction>(ACTION_RAID + 6);
    e.Node<RsHalionCombustionTrigger, RsHalionCombustionAction>(ACTION_RAID + 7);
    e.Node<RsHalionMeteorTrigger, RsHalionMeteorAction>(ACTION_RAID + 7);
    e.Node<RsHalionTankPositionTrigger, RsHalionTankPositionAction>(ACTION_RAID + 6);
    e.Node<RsHalionTankPositionTrigger>("attack rti target", ACTION_RAID + 5);
    e.Node<RsHalionAvoidConesTrigger, RsHalionAvoidConesAction>(ACTION_RAID + 5);

    e.Node<RsHalionAddsTrigger, RsHalionAddsAction>(ACTION_RAID + 6);
    e.Node<RsHalionAddsTrigger>("attack rti target", ACTION_RAID + 5);
    e.Node<RsHalionAddTankTrigger, RsHalionAddTankAction>(ACTION_RAID + 6);

    e.Node<RsHalionEnterPortalTrigger, RsHalionEnterPortalAction>(ACTION_RAID + 8);
    e.Node<RsHalionCutterTrigger, RsHalionCutterAction>(ACTION_RAID + 8);
    e.Node<RsHalionConsumptionTrigger, RsHalionConsumptionAction>(ACTION_RAID + 7);
    e.Node<RsHalionHealConsumptionTrigger, RsHalionHealConsumptionAction>(ACTION_RAID + 7);
    e.Node<RsHalionP2TankPositionTrigger, RsHalionP2TankPositionAction>(ACTION_RAID + 6);
    e.Node<RsHalionP2TankPositionTrigger>("attack rti target", ACTION_RAID + 5);
    e.Node<RsHalionP2AvoidConesTrigger, RsHalionP2AvoidConesAction>(ACTION_RAID + 5);
    e.Node<RsHalionP2AvoidConesTrigger>("attack rti target", ACTION_RAID + 4);

    e.Multiplier<RsHalionCombustionMultiplier>(Family::Spell | Family::AnyMovement);
    e.Multiplier<RsHalionMeteorMultiplier>(Family::AnyMovement);
    e.Multiplier<RsHalionMeleeFlankMultiplier>(Family::Spell | Family::AnyMovement);
    e.Multiplier<RsHalionP2Multiplier>(Family::AnyAction);
    e.Multiplier<RsHalionHpBalanceMultiplier>(Family::AnyMovement | Family::PetAttack | Family::Spell);
    e.Multiplier<RsHalionRealmIsolationMultiplier>(Family::AnyAction);

    e.Tick(TickHalion);
    e.OnFightEnd(ResetHalion);
}
}

EncounterDefinition const& RsHalionDefinition()
{
    static EncounterDefinition const definition(RS_BOSS_HALION, BossStateGate, "halion", &DefineHalion);
    return definition;
}
