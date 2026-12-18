/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaTriggers.h"

#include "Creature.h"
#include "Playerbots.h"
#include "Position.h"
#include "ValithriaControl.h"
#include "ValithriaDream.h"
#include "ValithriaHazards.h"
#include "ValithriaHealers.h"
#include "ValithriaKite.h"
#include "ValithriaPush.h"
#include "ValithriaTanks.h"
#include "ValithriaTargets.h"

using namespace IccValithria;

bool IccValithriaDodgeTrigger::IsActive() { return IsVdInDanger(botAI); }

bool IccValithriaKiteTrigger::IsActive() { return IsVdKiting(botAI); }

bool IccValithriaDreamTrigger::IsActive()
{
    Position dest;
    VdFlight const flight = GetVdFlight(botAI, dest);
    return flight != VdFlight::None && flight != VdFlight::Hover;
}

bool IccValithriaDreamHealTrigger::IsActive()
{
    Player* target = nullptr;
    int32 castWithinMs = 0;
    return GetVdDreamHeal(botAI, target, castWithinMs) != VdDreamHeal::None;
}

bool IccValithriaPortalTrigger::IsActive()
{
    Position spot;
    Creature* portal = nullptr;
    return GetVdPortalWalk(botAI, spot, portal);
}

bool IccValithriaTauntTrigger::IsActive() { return GetVdTankTaunt(botAI) != nullptr; }

bool IccValithriaSnareTrigger::IsActive()
{
    char const* spell = nullptr;
    return GetVdSnareTarget(botAI, spell) != nullptr;
}

bool IccValithriaVoidTrigger::IsActive()
{
    Position spot;
    return GetVdVoidStep(botAI, spot);
}

bool IccValithriaHealTrigger::IsActive() { return GetVdHealTarget(botAI) != nullptr; }

bool IccValithriaInnervateTrigger::IsActive() { return GetVdInnervateTarget(botAI) != nullptr; }

bool IccValithriaInterruptTrigger::IsActive()
{
    char const* spell = nullptr;
    return GetVdInterrupt(botAI, spell) != nullptr;
}

bool IccValithriaBurstKickTrigger::IsActive()
{
    char const* spell = nullptr;
    return GetVdBurstKick(botAI, spell) != nullptr;
}

bool IccValithriaFreedomTrigger::IsActive()
{
    char const* spell = nullptr;
    return GetVdFreedom(botAI, spell) != nullptr;
}

bool IccValithriaTankDefensiveTrigger::IsActive() { return GetVdTankDefensive(botAI, "vd.defensive") != 0; }

bool IccValithriaLustTrigger::IsActive() { return GetVdLust(botAI) != nullptr; }

bool IccValithriaGuardianSpiritTrigger::IsActive() { return GetVdGuardianSpiritTarget(botAI) != nullptr; }

bool IccValithriaBeaconTrigger::IsActive() { return GetVdBeaconTarget(botAI) != nullptr; }

bool IccValithriaDistractTrigger::IsActive() { return GetVdDistract(botAI) != nullptr; }

bool IccValithriaAmplifyTrigger::IsActive() { return GetVdAmplifyTarget(botAI) != nullptr; }

bool IccValithriaDreamAuraTrigger::IsActive() { return WantsVdDreamAura(botAI); }

bool IccValithriaDreamMasteryTrigger::IsActive() { return WantsVdDreamMastery(botAI); }

bool IccValithriaNovaTrigger::IsActive()
{
    Position spot;
    VdNova const nova = GetVdNova(botAI, spot);
    return nova == VdNova::Cast || nova == VdNova::Walk;
}

bool IccValithriaTrapTrigger::IsActive() { return IsVdTrapHeld(botAI); }

bool IccValithriaKiteSlowTrigger::IsActive()
{
    Unit* zombie = nullptr;
    return GetVdKiteSlow(botAI, zombie) != nullptr;
}

bool IccValithriaPetTrigger::IsActive()
{
    Position spot;
    return GetVdPetToPark(botAI, spot) != nullptr;
}

bool IccValithriaTankStandTrigger::IsActive()
{
    Position spot;
    return GetVdTankStand(botAI, spot);
}

bool IccValithriaRaidStandTrigger::IsActive()
{
    Position spot;
    return GetVdRaidStand(botAI, spot);
}

bool IccValithriaRangedStandTrigger::IsActive()
{
    Position spot;
    return GetVdRangedStand(botAI, spot);
}
