/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSDEFINITIONS_H
#define PLAYERBOTS_RSDEFINITIONS_H

#include <vector>

#include "RaidEncounter.h"

EncounterDefinition const& RsBaltharusDefinition();
EncounterDefinition const& RsSavianaDefinition();
EncounterDefinition const& RsZarithrianDefinition();
EncounterDefinition const& RsHalionDefinition();
EncounterDefinition const& RsTrashDefinition();

// don't reorder: equal relevances pop in insertion order, and the contexts and the strategy tick walk it too
inline std::vector<EncounterDefinition const*> const& RsEncounterDefinitions()
{
    static std::vector<EncounterDefinition const*> const definitions = {
        &RsBaltharusDefinition(), &RsSavianaDefinition(), &RsZarithrianDefinition(),
        &RsHalionDefinition(),    &RsTrashDefinition(),
    };
    return definitions;
}

#endif
