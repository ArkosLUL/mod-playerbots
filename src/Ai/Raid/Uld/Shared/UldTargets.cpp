/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "UldTargets.h"

#include "AiObjectContext.h"
#include "PlayerbotAI.h"
#include "RaidEncounter.h"
#include "Unit.h"

namespace
{
struct PassTargets
{
    PlayerbotAI* botAI = nullptr;
    uint32 passId = 0;
    GuidVector units;
};

thread_local PassTargets passTargets;

GuidVector ReadUldTargets(PlayerbotAI* botAI)
{
    return botAI->GetAiObjectContext()->GetValue<GuidVector>("possible targets no los")->Get();
}

Unit* FindAliveByEntry(PlayerbotAI* botAI, GuidVector const& units, uint32 entry)
{
    for (ObjectGuid const& guid : units)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (unit && unit->IsAlive() && unit->GetEntry() == entry)
            return unit;
    }

    return nullptr;
}
}

Unit* GetUldUnitByEntry(PlayerbotAI* botAI, uint32 entry)
{
    if (uint32 const passId = EncounterTriggerPassId(botAI))
    {
        if (passTargets.botAI != botAI || passTargets.passId != passId)
        {
            passTargets.units = ReadUldTargets(botAI);
            passTargets.botAI = botAI;
            passTargets.passId = passId;
        }

        return FindAliveByEntry(botAI, passTargets.units, entry);
    }

    return FindAliveByEntry(botAI, ReadUldTargets(botAI), entry);
}
