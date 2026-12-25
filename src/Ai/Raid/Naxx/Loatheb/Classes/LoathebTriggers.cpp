/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LoathebTriggers.h"

#include "LoathebProbes.h"

bool LoathebTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
        return false;

    NaxxLoatheb::NoteBoss(helper.GetBoss());
    return true;
}
