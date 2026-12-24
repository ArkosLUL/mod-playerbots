/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSDefinitions.h"

#include "RSEncounterGate.h"
#include "Strategy.h"
#include "ZarithrianActions.h"
#include "ZarithrianMultipliers.h"
#include "ZarithrianState.h"
#include "ZarithrianTriggers.h"

using namespace RsZarithrian;

namespace Family = RaidEncounterRules::Family;

namespace
{
void DefineZarithrian(EncounterBuilder& e)
{
    e.Node<RsZarithrianAddsTrigger, RsZarithrianAddsAction>(ACTION_RAID + 5);
    e.Node<RsZarithrianAddsTrigger>("attack rti target", ACTION_RAID + 4);
    e.Node<RsZarithrianTankTrigger, RsZarithrianTankAction>(ACTION_RAID + 6);

    e.Multiplier<RsZarithrianAddsMultiplier>(Family::AnyMovement);
    e.Multiplier<RsZarithrianTankSwapMultiplier>(Family::AnyAction);

    e.Tick(TickZarithrian);
    e.OnFightEnd(ResetZarithrian);
}
}

EncounterDefinition const& RsZarithrianDefinition()
{
    static EncounterDefinition const definition(RS_BOSS_GENERAL_ZARITHRIAN, BossStateGate, "general-zarithrian",
                                                &DefineZarithrian);
    return definition;
}
