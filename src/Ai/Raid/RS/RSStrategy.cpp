/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSStrategy.h"

#include "EncounterHelpers.h"
#include "RSDefinitions.h"

void RaidRsStrategy::OnTick()
{
    EncounterHelpers::TrackTankHold(botAI);
    for (EncounterDefinition const* encounter : RsEncounterDefinitions())
        encounter->OnTick(botAI);
}

void RaidRsStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    for (EncounterDefinition const* encounter : RsEncounterDefinitions())
        encounter->AddTriggerNodes(triggers);
}

// don't reorder: the engine stops at the first multiplier that zeroes an action
void RaidRsStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    for (EncounterDefinition const* encounter : RsEncounterDefinitions())
        encounter->AddMultipliers(botAI, multipliers);
}
