/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SapphironTriggers.h"

#include "SapphironProbes.h"

bool SapphironGroundTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
    {
        return false;
    }
    NaxxSapphiron::NoteBoss(helper);
    return helper.IsPhaseGround();
}

bool SapphironFlightTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
    {
        return false;
    }
    return helper.IsPhaseFlight();
}
