/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FlameLeviathanRam.h"

#include "FlameLeviathanHazards.h"
#include "FlameLeviathanState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Unit.h"

namespace UldFlameLeviathan
{
Unit* FlameLeviathanPursuedVehicle(PlayerbotAI* botAI, Player* bot)
{
    if (!botAI || !bot)
        return nullptr;

    ObjectGuid const guid = FlameLeviathanStateFor(bot).pursuedVehicle.Get();
    return guid ? botAI->GetUnit(guid) : nullptr;
}

Unit* FlameLeviathanRamCentre(PlayerbotAI* botAI, Player* bot)
{
    if (Unit* pursued = FlameLeviathanPursuedVehicle(botAI, bot))
        return pursued;

    ObjectGuid const guid = botAI && bot ? FlameLeviathanStateFor(bot).ramTarget.Get() : ObjectGuid::Empty;
    return guid ? botAI->GetUnit(guid) : nullptr;
}

bool FlameLeviathanIsRamTarget(Player* bot)
{
    Unit* hull = FlameLeviathanRiddenVehicle(bot);
    ObjectGuid const target = hull ? FlameLeviathanStateFor(bot).ramTarget.Get() : ObjectGuid::Empty;
    return target && hull->GetGUID() == target;
}

bool FlameLeviathanInBatteringRamBlast(Unit* vehicleBase, Unit* centre)
{
    if (!vehicleBase || !centre || vehicleBase == centre)
        return false;

    return vehicleBase->GetExactDist2d(centre) <= ULDUAR_FL_BATTERING_RAM_RADIUS + vehicleBase->GetObjectSize();
}

bool FlameLeviathanShouldClearBatteringRam(PlayerbotAI* botAI, Player* bot)
{
    if (!bot || FlameLeviathanIsPursued(bot) || FlameLeviathanIsRamTarget(bot))
        return false;

    Unit* vehicleBase = FlameLeviathanRiddenVehicle(bot);
    Unit* centre = FlameLeviathanRamCentre(botAI, bot);
    Unit* boss = FlameLeviathanBoss(botAI);
    if (!vehicleBase || !centre || !boss || FlameLeviathanShutdown(boss))
        return false;

    if (!boss->IsWithinCombatRange(centre, ULDUAR_FL_BATTERING_RAM_CAST_RANGE))
        return false;

    return FlameLeviathanInBatteringRamBlast(vehicleBase, centre);
}

bool FlameLeviathanDriveUrgent(PlayerbotAI* botAI, Player* bot)
{
    if (!FlameLeviathanIsDriver(bot) || !FlameLeviathanEngaged(botAI))
        return false;

    bool const stunned = FlameLeviathanShutdown(FlameLeviathanBoss(botAI));
    if (!stunned && (FlameLeviathanIsPursued(bot) || FlameLeviathanIsRamTarget(bot)))
        return true;

    if (FlameLeviathanShouldClearBatteringRam(botAI, bot))
        return true;

    Unit* vehicleBase = bot->GetVehicleBase();
    return GetFlameLeviathanNearestTowerHazard(botAI, vehicleBase, FL_TOWER_ALL) != nullptr;
}
}
