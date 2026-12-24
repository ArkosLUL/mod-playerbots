/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSDefinitions.h"

#include "HalionActions.h"
#include "HalionState.h"
#include "HalionTargets.h"
#include "HalionTriggers.h"
#include "RSEncounterGate.h"
#include "Strategy.h"

using namespace RsHalion;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineHalion(EncounterBuilder& e)
{
    e.Node<RsHalionPortalTrigger, RsHalionPortalAction>(ACTION_EMERGENCY + 3, EncounterRow::Mover);
    e.Node<RsHalionTargetTrigger, RsHalionTargetAction>(ACTION_RAID + 3);
    e.Node<RsHalionRealmHealTrigger, RsHalionRealmHealAction>(ACTION_MEDIUM_HEAL + 7.5f);

    e.OwnTargeting("rs halion targeting", Role::Any, &IsHalionTargetOwned,
                   Family::DpsAssist | Family::TankAssist | Family::DpsAoe | Family::AggressiveTarget |
                       Family::AttackAnything | Family::AttackLeastHp | Family::AttackRti);

    e.Tick(&TickHalion);
    e.OnFightEnd(&ResetHalion);
}
}

EncounterDefinition const& RsHalionDefinition()
{
    static EncounterDefinition const definition(RS_BOSS_HALION, BossStateGate, "halion", &DefineHalion);
    return definition;
}
