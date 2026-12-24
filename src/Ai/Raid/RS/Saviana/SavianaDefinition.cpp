/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSDefinitions.h"

#include "RSEncounterGate.h"
#include "SavianaActions.h"
#include "SavianaMultipliers.h"
#include "SavianaState.h"
#include "SavianaTriggers.h"
#include "Strategy.h"

using namespace RsSaviana;

namespace Family = RaidEncounterRules::Family;

namespace
{
void DefineSaviana(EncounterBuilder& e)
{
    e.Node<RsSavianaConflagrationTrigger, RsSavianaConflagrationAction>(ACTION_RAID + 7);
    e.Node<RsSavianaAvoidFrontTrigger, RsSavianaAvoidFrontAction>(ACTION_RAID + 6);
    e.Node<RsSavianaTankPositionTrigger, RsSavianaTankPositionAction>(ACTION_RAID + 7);
    e.Node<RsSavianaMeleeSpreadTrigger, RsSavianaMeleeSpreadAction>(ACTION_RAID + 7);

    e.Multiplier<RsSavianaBeaconMultiplier>(Family::AnyMovement);
    e.Multiplier<RsSavianaMeleeSpreadMultiplier>(Family::AnyMovement);

    e.Tick(TickSaviana);
    e.OnFightEnd(ResetSaviana);
}
}

EncounterDefinition const& RsSavianaDefinition()
{
    static EncounterDefinition const definition(RS_BOSS_SAVIANA_RAGEFIRE, BossStateGate, "saviana-ragefire",
                                                &DefineSaviana);
    return definition;
}
