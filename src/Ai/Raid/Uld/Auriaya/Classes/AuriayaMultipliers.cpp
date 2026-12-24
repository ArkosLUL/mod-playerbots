/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AuriayaMultipliers.h"

#include "Action.h"
#include "AuriayaCommon.h"
#include "AuriayaPositions.h"

using namespace UldAuriaya;

bool AuriayaAntiFearTotemGuardMultiplier::FearWindowActive() { return AuriayaFearWindowActive(botAI); }

float AuriayaFloorReachHoldMultiplier::GetValue(Action* action)
{
    Unit* target = action->GetTarget();
    return target && AuriayaFloorMissedAt(bot, target) ? 0.0f : 1.0f;
}
