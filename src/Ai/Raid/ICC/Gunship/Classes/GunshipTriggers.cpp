/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipTriggers.h"

#include "GunshipCannons.h"
#include "GunshipDefensives.h"
#include "GunshipHazards.h"
#include "GunshipJumps.h"
#include "GunshipStands.h"
#include "Playerbots.h"
#include "Vehicle.h"

using namespace IccGunship;

bool IccGunshipDodgeTrigger::IsActive() { return GsbDodging(botAI); }

bool IccGunshipRocketJumpTrigger::IsActive()
{
    Position spot;
    GsbJump const plan = GsbJumpPlan(botAI, spot);
    return plan == GsbJump::Walk || plan == GsbJump::Fire || plan == GsbJump::Glide;
}

bool IccGunshipTauntTrigger::IsActive() { return GsbTauntTarget(botAI) != nullptr; }

bool IccGunshipTankDefensiveTrigger::IsActive() { return GsbTankDefensive(botAI) != 0; }

bool IccGunshipCannonNearTrigger::IsActive() { return GsbWantsCannon(botAI); }

bool IccInCannonTrigger::IsActive()
{
    Unit* vehicleBase = bot->GetVehicleBase();
    if (!vehicleBase || !bot->GetVehicle())
        return false;

    uint32 const entry = vehicleBase->GetEntry();
    return entry == NPC_CANNONA || entry == NPC_CANNONH;
}

bool IccGunshipStandTrigger::IsActive()
{
    Position spot;
    return GsbStandWalk(botAI, spot);
}

bool IccGunshipRocketPackSetupTrigger::IsActive() { return GsbNeedsRocketPack(bot); }
