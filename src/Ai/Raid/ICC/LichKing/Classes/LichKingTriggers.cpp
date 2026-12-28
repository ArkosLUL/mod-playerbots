/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingTriggers.h"

#include "Creature.h"
#include "EncounterHelpers.h"
#include "LichKingCommon.h"
#include "LichKingControl.h"
#include "LichKingDispels.h"
#include "LichKingHealers.h"
#include "LichKingHots.h"
#include "LichKingInfest.h"
#include "LichKingLift.h"
#include "LichKingPets.h"
#include "LichKingPlague.h"
#include "LichKingPredict.h"
#include "LichKingRedirects.h"
#include "LichKingRound.h"
#include "LichKingSaves.h"
#include "LichKingTanks.h"
#include "LichKingWalks.h"
#include "Playerbots.h"
#include "Position.h"

using namespace IccLichKing;

bool IccLichKingQuakeTrigger::IsActive()
{
    Position spot;
    return GetLkQuakeWalk(botAI, spot) || IsLkSphereStopDue(botAI);
}

bool IccLichKingShadowTrapTrigger::IsActive()
{
    Position spot;
    return GetLkTrapWalk(botAI, spot);
}

bool IccLichKingTankDefensiveTrigger::IsActive() { return GetLkTankDefensive(botAI, "lk.defensive") != 0; }

bool IccLichKingTankStanceTrigger::IsActive() { return GetLkTankStance(botAI) != nullptr; }

bool IccLichKingTauntTrigger::IsActive()
{
    uint32 aoeSpell = 0;
    return GetLkTauntTarget(botAI, aoeSpell) != nullptr;
}

bool IccLichKingReaperTauntTrigger::IsActive() { return IsLkReaperTauntDue(botAI); }

bool IccLichKingVileTauntTrigger::IsActive() { return IsLkVileTauntDue(botAI); }

bool IccLichKingAsideTauntTrigger::IsActive()
{
    uint32 aoeSpell = 0;
    return IsLkQuakeAside(botAI) && GetLkTauntTarget(botAI, aoeSpell);
}

bool IccLichKingAsideDefensiveTrigger::IsActive()
{
    return IsLkQuakeAside(botAI) && GetLkTankDefensive(botAI, "lk.defensive");
}

bool IccLichKingMomentSaveTrigger::IsActive() { return IsLkMomentSaveDue(botAI); }

bool IccLichKingMomentExternalTrigger::IsActive() { return IsLkMomentExternalDue(botAI); }

bool IccLichKingGhoulPickupTrigger::IsActive()
{
    PickupDuty duty;
    Unit* target = nullptr;
    return GetLkPickup(botAI, duty, target);
}

bool IccLichKingSpiritThrowTrigger::IsActive()
{
    uint32 spellId = 0;
    return GetLkSpiritThrow(botAI, spellId) != nullptr;
}

bool IccLichKingPlagueCureTrigger::IsActive()
{
    uint32 spellId = 0;
    return GetLkCureTarget(botAI, spellId) != nullptr;
}

bool IccLichKingPlagueWalkTrigger::IsActive()
{
    Position spot;
    return GetLkPlagueWalk(botAI, spot);
}

bool IccLichKingReaperExternalTrigger::IsActive()
{
    uint32 spellId = 0;
    return GetLkReaperExternal(botAI, spellId) != nullptr;
}

bool IccLichKingInfestCoverTrigger::IsActive() { return GetLkInfestCover(botAI) != RaidCover::None; }

bool IccLichKingSpiritRedirectTrigger::IsActive() { return IsLkSpiritRedirectDue(botAI); }

bool IccLichKingInfestShieldTrigger::IsActive()
{
    uint32 spellId = 0;
    return GetLkInfestShieldTarget(botAI, spellId) != nullptr;
}

bool IccLichKingInfestLiftTrigger::IsActive()
{
    uint32 spellId = 0;
    return GetLkInfestLiftTarget(botAI, spellId) != nullptr;
}

bool IccLichKingInfestHotTrigger::IsActive()
{
    uint32 spellId = 0;
    return GetLkInfestHotTarget(botAI, spellId) != nullptr;
}

bool IccLichKingInfestWardTrigger::IsActive() { return GetLkInfestWard(botAI) != 0; }

bool IccLichKingTranquilizeTrigger::IsActive() { return GetLkTranquilizeTarget(botAI) != nullptr; }

bool IccLichKingStunTrigger::IsActive()
{
    uint32 spellId = 0;
    return GetLkStunTarget(botAI, spellId) != nullptr;
}

bool IccLichKingShockwaveTrigger::IsActive() { return IsLkShockwaveStunDue(botAI); }

bool IccLichKingSilenceDispelTrigger::IsActive()
{
    uint32 spellId = 0;
    return GetLkSilenceDispelTarget(botAI, spellId) != nullptr;
}

bool IccLichKingTotemTrigger::IsActive() { return GetLkTotemSwap(botAI) != nullptr; }

bool IccLichKingPetHoldTrigger::IsActive()
{
    return EncounterHelpers::HasControllableMinion(bot) &&
           (EncounterHelpers::IsMinionStanceWrongForHold(bot, IsLkPetHeld(botAI)) || IsLkPetAstray(botAI));
}

bool IccLichKingBrakeTrigger::IsActive()
{
    if (!IsLkBraked(botAI) && !IsLkAddBraked(botAI))
        return false;

    return IsLkBrakedOn(botAI, bot->GetVictim()) || IsLkBrakedOn(botAI, AI_VALUE(Unit*, "current target")) ||
           HasLkBrakedMinion(botAI);
}

bool IccLichKingSplashStopTrigger::IsActive() { return IsLkChannelSplashing(botAI); }

bool IccLichKingShamblingRedirectTrigger::IsActive() { return IsLkShamblingRedirectDue(botAI); }

bool IccLichKingStandTrigger::IsActive()
{
    Position spot;
    return GetLkStandWalk(botAI, spot);
}

bool IccLichKingSplitHealTrigger::IsActive() { return GetLkSplitHealTarget(botAI) != nullptr; }

bool IccLichKingSpikeHealTrigger::IsActive()
{
    PredictiveHealing::SpikeAnswer answer;
    return GetLkSpikeHeal(botAI, answer) != nullptr;
}

bool IccLichKingHealAheadTrigger::IsActive()
{
    PredictiveHealing::HealAhead plan;
    bool hold = false;
    return GetLkHealAhead(botAI, plan, hold) || (bot->isMoving() && IsLkStackHeldToHeal(botAI));
}

bool IccLichKingBeaconTrigger::IsActive() { return GetLkBeaconTarget(botAI) != nullptr; }

bool IccLichKingSoulstoneTrigger::IsActive() { return GetLkSoulstoneTarget(botAI) != nullptr; }
