/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingLateTriggers.h"

#include "LichKingCooldowns.h"
#include "LichKingFrostmourne.h"
#include "LichKingLust.h"
#include "LichKingState.h"
#include "LichKingValkyrs.h"
#include "LichKingVile.h"
#include "LichKingWalks.h"
#include "Playerbots.h"
#include "Position.h"

using namespace IccLichKing;

bool IccLichKingDefileTrigger::IsActive()
{
    Position spot;
    return GetLkDefileWalk(botAI, spot);
}

bool IccLichKingVileSpiritsTrigger::IsActive()
{
    Position spot;
    return GetLkSoakGuard(botAI) != 0 || IsLkTrapDue(botAI) || GetLkVileWalk(botAI, spot);
}

bool IccLichKingFrostmourneTrigger::IsActive()
{
    Position spot;
    return GetLkFrostmourneWalk(botAI, spot);
}

bool IccLichKingSiphonTauntTrigger::IsActive() { return GetLkSiphonTauntTarget(botAI) != nullptr; }

bool IccLichKingValkyrControlTrigger::IsActive()
{
    uint32 spellId = 0;
    bool stun = false;
    return GetLkValkyrControl(botAI, spellId, stun) != nullptr;
}

bool IccLichKingHarvestSoulTrigger::IsActive()
{
    Unit* target = nullptr;
    LateBot const* bs = GetLkHarvestDuty(botAI, target);
    return bs && target && bs->harvest != LkHarvestDuty::Warden;
}

bool IccLichKingStackTrigger::IsActive()
{
    Position spot;
    return GetLkStackWalk(botAI, spot);
}

bool IccLichKingEdgeCastTrigger::IsActive()
{
    Position home;
    return GetLkEdgeCast(botAI, home) != 0;
}

bool IccLichKingWaveLustTrigger::IsActive() { return GetLkWaveLust(botAI) != nullptr; }

bool IccLichKingValkyrBurstTrigger::IsActive() { return IsLkValkyrBurstOpen(botAI); }

bool IccLichKingVileSacrificeTrigger::IsActive() { return GetLkVileSacrifice(botAI) != 0; }
