/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideTriggers.h"

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Playerbots.h"
#include "Position.h"
#include "PutricideAbomination.h"
#include "PutricideCommon.h"
#include "PutricideCovers.h"
#include "PutricideDodge.h"
#include "PutricideHeals.h"
#include "PutricideKite.h"
#include "PutricidePlague.h"
#include "PutricidePredict.h"
#include "PutricideStack.h"
#include "PutricideStands.h"
#include "PutricideTanks.h"
#include "PutricideTargets.h"
#include "TemporarySummon.h"

using namespace IccPutricide;

bool IccPutricideDodgeTrigger::IsActive() { return GetPpHazardKind(botAI) != nullptr; }

bool IccPutricideSwapTrigger::IsActive()
{
    uint32 defensive = 0;
    bool taunt = false;
    return IsPpSwapTaunter(botAI, defensive, taunt) && (taunt || defensive);
}

bool IccPutricideFeignTrigger::IsActive() { return GetPpFeignSpell(botAI) != 0; }

bool IccPutricideVictimBlinkTrigger::IsActive()
{
    Position toward;
    return GetPpVictimBlink(botAI, toward) != 0;
}

bool IccPutricideHandTrigger::IsActive() { return GetPpHandTarget(botAI) != nullptr; }

bool IccPutricidePainSuppressionTrigger::IsActive() { return GetPpPainTarget(botAI) != nullptr; }

bool IccPutricideTankDefensiveTrigger::IsActive() { return GetPpTankDefensive(botAI, "pp.defensive") != 0; }

bool IccPutricideKiteTrigger::IsActive() { return IsPpKiter(botAI); }

bool IccPutricidePlagueTrigger::IsActive()
{
    Position spot;
    char const* branch = nullptr;
    return GetPpPlagueWalk(botAI, spot, branch);
}

bool IccPutricideStackTrigger::IsActive()
{
    Position spot;
    return GetPpStackWalk(botAI, spot);
}

bool IccPutricideAbominationTrigger::IsActive()
{
    PpAbomPlan plan;
    return GetPpAbomPlan(botAI, plan);
}

bool IccPutricideBrakeTrigger::IsActive()
{
    Creature* boss = IsPpBraked(botAI) ? GetPpBoss(botAI) : nullptr;
    return boss && (bot->GetVictim() == boss || AI_VALUE(Unit*, "current target") == boss ||
                    IsPpMinionOnHeldBoss(botAI));
}

bool IccPutricideStandTrigger::IsActive()
{
    Position spot;
    return GetPpStandWalk(botAI, spot);
}

bool IccPutricideTargetTrigger::IsActive()
{
    Creature* ooze = GetPpPetShare(botAI);
    if (!ooze)
        return IccDirectTargetTrigger::IsActive();

    Guardian* pet = bot->GetGuardianPet();
    Unit* pick = GetPpTarget(botAI);
    return (pet && pet->GetVictim() != ooze) || (pick && AI_VALUE(Unit*, "current target") != pick);
}

bool IccPutricideCoverTrigger::IsActive() { return GetPpCover(botAI) != RaidCover::None; }

bool IccPutricideHolderHealTrigger::IsActive() { return GetPpHealFirst(botAI) != nullptr; }

bool IccPutricideSpikeHealTrigger::IsActive()
{
    PredictiveHealing::SpikeAnswer answer;
    return GetPpSpikeHeal(botAI, answer) != nullptr;
}

bool IccPutricideHealAheadTrigger::IsActive()
{
    PredictiveHealing::HealAhead plan;
    bool hold = false;
    return GetPpHealAhead(botAI, plan, hold) != nullptr;
}

bool IccPutricideSoulstoneTrigger::IsActive() { return GetPpSoulstoneTarget(botAI) != nullptr; }

bool IccPutricideKiteBoostTrigger::IsActive() { return GetPpKiteBoost(botAI) != nullptr; }

bool IccPutricideRejuvTrigger::IsActive() { return GetPpRejuvTarget(botAI) != nullptr; }

bool IccPutricideCircleTrigger::IsActive() { return IsPpCircleDue(botAI); }

bool IccPutricideCirclePrepullTrigger::IsActive()
{
    Position spot;
    return GetPpCirclePrepull(botAI, spot);
}

bool IccPutricideOpeningTrigger::IsActive()
{
    Position spot;
    return GetPpOpeningWalk(botAI, spot);
}

bool IccPutricidePetHoldTrigger::IsActive()
{
    bool const held = IsPpPetHeld(botAI);
    return EncounterHelpers::HasControllableMinion(bot) &&
           (EncounterHelpers::IsMinionStanceWrongForHold(bot, held) || (held && IsPpPetBuffing(bot)));
}
