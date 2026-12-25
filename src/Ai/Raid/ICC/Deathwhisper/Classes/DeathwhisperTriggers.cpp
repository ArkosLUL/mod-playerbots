/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperTriggers.h"

#include "DeathwhisperBrake.h"
#include "DeathwhisperCleave.h"
#include "DeathwhisperDefensives.h"
#include "DeathwhisperDominateMind.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperHealers.h"
#include "DeathwhisperInterrupts.h"
#include "DeathwhisperKite.h"
#include "DeathwhisperPlatform.h"
#include "DeathwhisperPurge.h"
#include "DeathwhisperSalvation.h"
#include "DeathwhisperShadeEscape.h"
#include "DeathwhisperStuns.h"
#include "DeathwhisperTanks.h"
#include "DeathwhisperThreatDrop.h"
#include "DeathwhisperWaves.h"
#include "Playerbots.h"
#include "RaidDirectTargeting.h"

using namespace IccDeathwhisper;

bool IccDarkReckoningTrigger::IsActive() { return LdwDarkReckoningDodging(botAI); }

bool IccLadyDeathwhisperDodgeTrigger::IsActive() { return LdwDodgeKind(botAI) != LdwHazardKind::None; }

bool IccLadyDeathwhisperCleaveTrigger::IsActive()
{
    Position spot;
    return LdwCleaveWalk(botAI, spot);
}

bool IccLadyDeathwhisperHealerTrigger::IsActive()
{
    Position spot;
    return LdwHealerWalk(botAI, spot);
}

bool IccLadyDeathwhisperDoorTrigger::IsActive()
{
    Position spot;
    return LdwDoorWalk(botAI, spot) || LdwDoorWalkStale(botAI);
}

bool IccLadyDeathwhisperCenterTrigger::IsActive()
{
    Position spot;
    return LdwCenterWalk(botAI, spot);
}

bool IccLadyDeathwhisperPurgeTrigger::IsActive()
{
    char const* spell = nullptr;
    return LdwPurgeDuty(botAI, spell) != nullptr;
}

bool IccLadyDeathwhisperVolleyCoverTrigger::IsActive() { return GetLdwVolleyCover(botAI) != RaidCover::None; }

bool IccLadyDeathwhisperDefensiveTrigger::IsActive() { return LdwTankDefensive(botAI) != 0; }

bool IccLadyDeathwhisperFrostboltTrigger::IsActive() { return LdwIsFrostboltInterrupter(botAI); }

bool IccLadyDeathwhisperBoltKickTrigger::IsActive() { return LdwBoltKickDuty(botAI) != nullptr; }

bool IccLadyDeathwhisperDominateMindTrigger::IsActive()
{
    char const* spell = nullptr;
    bool waiting = false;
    return LdwCcDuty(botAI, spell, waiting) != nullptr;
}

bool IccLadyDeathwhisperTauntTrigger::IsActive()
{
    return LdwLooseAddToTaunt(botAI) || LdwSwapTaunt(botAI);
}

bool IccLadyDeathwhisperKiteTrigger::IsActive() { return LdwKiteDue(botAI); }

bool IccLadyDeathwhisperPlatformTrigger::IsActive()
{
    Position spot;
    return LdwPlatformWalk(botAI, spot);
}

bool IccLadyDeathwhisperFrostTrapTrigger::IsActive() { return LdwFrostTrapDue(botAI); }

bool IccLadyDeathwhisperBlastCoverTrigger::IsActive() { return LdwBlastCoverDue(botAI); }

bool IccLadyDeathwhisperTakeoverTrigger::IsActive() { return LdwTakeoverCooldown(botAI) != nullptr; }

bool IccLadyDeathwhisperPickupNitroTrigger::IsActive() { return LdwPickupNitroDue(botAI); }

bool IccLadyDeathwhisperCapSwapTrigger::IsActive() { return LdwSwingCapped(botAI); }

bool IccLadyDeathwhisperThreatDropTrigger::IsActive() { return LdwThreatDrop(botAI) != nullptr; }

bool IccLadyDeathwhisperSecondTauntTrigger::IsActive()
{
    char const* spell = nullptr;
    return LdwSecondTaunt(botAI, spell) != nullptr;
}

bool IccLadyDeathwhisperStunTrigger::IsActive()
{
    char const* spell = nullptr;
    return LdwStunDuty(botAI, spell) != nullptr;
}

bool IccLadyDeathwhisperSalvationTrigger::IsActive() { return LdwSalvationDuty(botAI) != nullptr; }

bool IccLadyDeathwhisperHealFirstTrigger::IsActive() { return LdwHealFirst(botAI) != nullptr; }

bool IccLadyDeathwhisperSnareTrigger::IsActive()
{
    char const* spell = nullptr;
    return LdwSnareDuty(botAI, spell) != nullptr;
}

bool IccLadyDeathwhisperShadeFreeTrigger::IsActive()
{
    char const* spell = nullptr;
    return LdwShadeFreeDuty(botAI, spell) != nullptr;
}

bool IccLadyDeathwhisperShadeEscapeTrigger::IsActive() { return LdwShadeEscapeSpell(botAI) != nullptr; }

bool IccLadyDeathwhisperTargetTrigger::IsActive()
{
    Unit* pick = LdwTarget(botAI);
    return pick && (AI_VALUE(Unit*, "current target") != pick ||
                    (RaidPetOffPick(botAI, pick) && !LdwPetIntimidating(bot) && !LdwPetHeld(botAI, pick)));
}

bool IccLadyDeathwhisperPushStopTrigger::IsActive() { return LdwPushStopDue(botAI); }

bool IccLadyDeathwhisperSplashStopTrigger::IsActive() { return LdwSplashStopDue(botAI) != nullptr; }

bool IccLadyDeathwhisperRedirectTrigger::IsActive()
{
    uint8 const cls = bot->getClass();
    return (cls == CLASS_HUNTER || cls == CLASS_ROGUE) && LdwRedirectTank(botAI);
}
