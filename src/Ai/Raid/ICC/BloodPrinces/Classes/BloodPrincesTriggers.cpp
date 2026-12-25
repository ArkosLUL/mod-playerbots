/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesTriggers.h"

#include "BloodPrincesBombs.h"
#include "BloodPrincesDefensives.h"
#include "BloodPrincesDispels.h"
#include "BloodPrincesFlames.h"
#include "BloodPrincesNuclei.h"
#include "BloodPrincesPlaces.h"
#include "BloodPrincesStands.h"
#include "BloodPrincesTanks.h"
#include "BloodPrincesTargets.h"
#include "BloodPrincesVortex.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSeams.h"
#include "Playerbots.h"
#include "Position.h"
#include "RaidDefensive.h"
#include "RaidDirectTargeting.h"
#include "Spell.h"

using namespace IccBloodPrinces;

bool IccBpcDodgeTrigger::IsActive() { return GetBpcDodge(botAI) != BpcDodge::None; }

bool IccBpcTankDefensiveTrigger::IsActive() { return GetBpcTankDefensive(botAI, "bpc.defensive") != 0; }

bool IccBpcLanceDefensiveTrigger::IsActive()
{
    RaidPredictedHit hit;
    return GetBpcLanceHit(botAI, hit) && static_cast<bool>(GetRaidPersonalDefensive(botAI, ICC_DEFENSIVE_SCOPE, &hit));
}

bool IccBpcLanceExternalTrigger::IsActive()
{
    char const* spell = nullptr;
    return GetBpcLanceExternal(botAI, spell) != nullptr;
}

bool IccBpcRaidCoverTrigger::IsActive() { return GetBpcRaidCover(botAI) != RaidCover::None; }

bool IccBpcPrisonDefensiveTrigger::IsActive() { return static_cast<bool>(GetBpcPrisonDefensive(botAI)); }

bool IccBpcFlameDefensiveTrigger::IsActive() { return static_cast<bool>(GetBpcFlameDefensive(botAI)); }

bool IccBpcDispelTrigger::IsActive()
{
    char const* spell = nullptr;
    return GetBpcDispelTarget(botAI, spell) != nullptr;
}

bool IccBpcBrakeTrigger::IsActive()
{
    Creature* prince = GetBpcBrakeTarget(botAI);
    if (!prince)
        return false;

    Spell* autoRepeat = bot->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL);
    return bot->GetVictim() == prince || AI_VALUE(Unit*, "current target") == prince ||
           (autoRepeat && autoRepeat->m_targets.GetUnitTarget() == prince);
}

bool IccBpcHandsOffTrigger::IsActive() { return IsBpcOnHandsOff(botAI); }

bool IccBpcBallTrigger::IsActive()
{
    Position spot;
    return GetBpcBallWalk(botAI, spot);
}

bool IccBpcBallWaitTrigger::IsActive() { return GetBpcBallWaitStop(botAI) != nullptr; }

bool IccBpcPrinceTauntTrigger::IsActive() { return GetBpcPrinceToTaunt(botAI) || GetBpcDefenseTarget(botAI); }

bool IccBpcNucleusTrigger::IsActive()
{
    Position spot;
    char const* spell = nullptr;
    return GetBpcNucleusToHit(botAI, spell) || GetBpcNucleusWalk(botAI, spot);
}

bool IccBpcSoakTrigger::IsActive()
{
    Position spot;
    return GetBpcSoakWalk(botAI, spot);
}

bool IccBpcTargetTrigger::IsActive()
{
    Unit* pick = GetBpcTarget(botAI);
    if (pick && AI_VALUE(Unit*, "current target") != pick)
        return true;

    Unit* petPick = GetBpcPetTarget(botAI);
    return petPick && RaidPetOffPick(botAI, petPick);
}

bool IccBpcStandTrigger::IsActive()
{
    Position spot;
    return GetBpcStandWalk(botAI, spot) || IsBpcPlaceWalkOver(botAI);
}

bool IccBpcNitroTrigger::IsActive() { return GetBpcNitroWalk(botAI) && EncounterHelpers::NitroBoostsReady(bot); }

bool IccBpcKelesethHealTrigger::IsActive() { return GetBpcKelesethHeal(botAI) != nullptr; }

bool IccBpcFrostPresenceTrigger::IsActive() { return IsBpcFrostPresenceDue(botAI); }

bool IccBpcMisdirectTrigger::IsActive() { return GetBpcMisdirectTarget(botAI) != nullptr; }

bool IccBpcHolderBuffTrigger::IsActive()
{
    char const* spell = nullptr;
    return GetBpcHolderBuff(botAI, spell) != nullptr;
}
