/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSACTIONCONTEXT_H
#define PLAYERBOTS_RSACTIONCONTEXT_H

#include "NamedObjectContext.h"
#include "RSActions.h"
#include "RSDefinitions.h"

class RaidRsActionContext : public NamedObjectContext<Action>
{
public:
    RaidRsActionContext()
    {
        for (EncounterDefinition const* encounter : RsEncounterDefinitions())
            encounter->RegisterActions(creators);
    }
};

#endif
