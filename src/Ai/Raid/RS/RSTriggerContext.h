/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRIGGERCONTEXT_H
#define PLAYERBOTS_RSTRIGGERCONTEXT_H

#include "NamedObjectContext.h"
#include "RSTriggers.h"
#include "RSDefinitions.h"

class RaidRsTriggerContext : public NamedObjectContext<Trigger>
{
public:
    RaidRsTriggerContext()
    {
        for (EncounterDefinition const* encounter : RsEncounterDefinitions())
            encounter->RegisterTriggers(creators);
    }
};

#endif
