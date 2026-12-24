/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionTriggers.h"

#include "HalionHeals.h"
#include "HalionPortals.h"
#include "HalionTargets.h"
#include "Playerbots.h"
#include "RaidDirectTargeting.h"

using namespace RsHalion;

bool RsHalionPortalTrigger::IsActive()
{
    Position spot;
    return GetHalionPortalWalk(botAI, spot);
}

bool RsHalionTargetTrigger::IsActive()
{
    Unit* target = GetHalionTarget(botAI);
    return target && (AI_VALUE(Unit*, "current target") != target || RaidPetOffPick(botAI, target));
}

bool RsHalionRealmHealTrigger::IsActive() { return GetHalionRealmHealTarget(botAI) != nullptr; }
