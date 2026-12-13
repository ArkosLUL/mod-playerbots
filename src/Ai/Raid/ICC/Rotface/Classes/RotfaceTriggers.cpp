/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceTriggers.h"

#include "Playerbots.h"
#include "Position.h"
#include "RaidDirectTargeting.h"
#include "RotfaceCarriers.h"
#include "RotfaceCures.h"
#include "RotfaceDefensives.h"
#include "RotfaceHazards.h"
#include "RotfaceKite.h"
#include "RotfaceRaidCooldowns.h"
#include "RotfaceShields.h"
#include "RotfaceStands.h"
#include "RotfaceTargets.h"

using namespace IccRotface;

bool IccRotfaceDodgeTrigger::IsActive() { return GetRfHazardKind(botAI) != nullptr; }

bool IccRotfaceLustTrigger::IsActive() { return GetRfLust(botAI) != nullptr; }

bool IccRotfaceSacrificeTrigger::IsActive() { return IsRfSacrificeDue(botAI); }

bool IccRotfaceShieldTrigger::IsActive()
{
    uint32 spellId = 0;
    return GetRfShieldTarget(botAI, spellId) != nullptr;
}

bool IccRotfaceFreedomTrigger::IsActive()
{
    uint32 spellId = 0;
    return GetRfFreedom(botAI, spellId) != nullptr;
}

bool IccRotfaceTotemTrigger::IsActive() { return GetRfTotemSwap(botAI) != nullptr; }

bool IccRotfaceTankDefensiveTrigger::IsActive() { return GetRfTankDefensive(botAI, "rf.defensive") != 0; }

bool IccRotfaceInfectedDefensiveTrigger::IsActive() { return GetRfInfectedDefensive(botAI) != 0; }

bool IccRotfaceDispelTrigger::IsActive()
{
    char const* spell = nullptr;
    return GetRfDispelTarget(botAI, spell) != nullptr;
}

bool IccRotfaceOozeTauntTrigger::IsActive() { return GetRfOozeToTaunt(botAI) != nullptr; }

bool IccRotfaceKiteTrigger::IsActive()
{
    Position spot;
    int8 dir = 0;
    bool wade = false;
    return GetRfKiteWalk(botAI, spot, dir, wade);
}

bool IccRotfaceCarrierTrigger::IsActive()
{
    Position spot;
    return GetRfCarrierWalk(botAI, spot) || IsRfCarrierCureHeld(botAI);
}

bool IccRotfaceCureWalkTrigger::IsActive()
{
    Position spot;
    return GetRfCureWalk(botAI, spot);
}

bool IccRotfaceFreerWalkTrigger::IsActive()
{
    Position spot;
    return GetRfFreerWalk(botAI, spot);
}

bool IccRotfaceStandTrigger::IsActive()
{
    Position spot;
    return GetRfStandWalk(botAI, spot);
}

bool IccRotfaceTargetTrigger::IsActive()
{
    Unit* pick = GetRfTarget(botAI);
    return pick && (AI_VALUE(Unit*, "current target") != pick || RaidPetOffPick(botAI, GetRfPetTarget(botAI)));
}
