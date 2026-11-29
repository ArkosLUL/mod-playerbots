/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_OSACTIONCONTEXT_H
#define PLAYERBOTS_OSACTIONCONTEXT_H

#include "Action.h"
#include "NamedObjectContext.h"
#include "OSDefinitions.h"
#include "SartharionActions.h"

class RaidOsActionContext : public NamedObjectContext<Action>
{
public:
    RaidOsActionContext()
    {
        creators["sartharion attack priority"] = &RaidOsActionContext::attack_priority;
        creators["os exit twilight portal"] = &RaidOsActionContext::exit_twilight_portal;

        for (EncounterDefinition const* encounter : OsEncounterDefinitions())
            encounter->RegisterActions(creators);
    }

private:
    static Action* attack_priority(PlayerbotAI* botAI) { return new SartharionAttackPriorityAction(botAI); }
    static Action* exit_twilight_portal(PlayerbotAI* botAI) { return new OsExitTwilightPortalAction(botAI); }
};

#endif
