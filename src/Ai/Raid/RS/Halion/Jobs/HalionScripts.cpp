/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Halion.h"

#include "Creature.h"
#include "HalionState.h"
#include "RSData.h"

namespace RsHalion
{
void OnHalionCreatureUpdate(Creature* creature)
{
    if (!creature->IsAlive())
        return;

    switch (creature->GetEntry())
    {
        case NPC_METEOR_STRIKE_MARK:
        case NPC_METEOR_STRIKE_FLAME:
        case NPC_COMBUSTION:
        case NPC_CONSUMPTION:
        case NPC_LIVING_INFERNO:
        case NPC_LIVING_EMBER:
            OnHalionSighting(creature);
            break;
        default:
            if (creature->GetEntry() >= NPC_METEOR_STRIKE_ARM_FIRST && creature->GetEntry() <= NPC_METEOR_STRIKE_ARM_LAST)
                OnHalionSighting(creature);
            break;
    }
}
}
