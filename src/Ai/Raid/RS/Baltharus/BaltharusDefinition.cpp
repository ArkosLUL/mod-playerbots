/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSDefinitions.h"

#include "BaltharusActions.h"
#include "BaltharusMultipliers.h"
#include "BaltharusState.h"
#include "BaltharusTriggers.h"
#include "RSEncounterGate.h"
#include "Strategy.h"

using namespace RsBaltharus;

namespace Family = RaidEncounterRules::Family;

namespace
{
void DefineBaltharus(EncounterBuilder& e)
{
    e.Node<RsBaltharusBrandTrigger, RsBaltharusBrandAction>(ACTION_RAID + 7);
    e.Node<RsBaltharusTankPositionTrigger, RsBaltharusTankPositionAction>(ACTION_RAID + 6);
    e.Node<RsBaltharusAvoidFrontTrigger, RsBaltharusAvoidFrontAction>(ACTION_RAID + 5);
    e.Node<RsBaltharusHealerPositionTrigger, RsBaltharusHealerPositionAction>(ACTION_RAID + 4);

    e.Multiplier<RsBaltharusBrandSafeMultiplier>(Family::Spell | Family::AnyMovement);

    e.Tick(TickBaltharus);
    e.OnFightEnd(ResetBaltharus);
}
}

EncounterDefinition const& RsBaltharusDefinition()
{
    static EncounterDefinition const definition(RS_BOSS_BALTHARUS_THE_WARBORN, BossStateGate, "baltharus-the-warborn",
                                                &DefineBaltharus);
    return definition;
}
