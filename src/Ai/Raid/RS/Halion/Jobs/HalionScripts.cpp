/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Halion.h"

#include "Creature.h"
#include "HalionPhysical.h"
#include "HalionState.h"
#include "RSData.h"

namespace RsHalion
{
namespace
{
MeteorTarget MeteorTargetOf(Creature* mark)
{
    if (mark->GetExactDist2d(RS_HALION_TANK_POSITION.GetPositionX(), RS_HALION_TANK_POSITION.GetPositionY()) <= 10.0f)
        return MeteorTarget::TankHome;
    if (mark->GetExactDist2d(RS_HALION_TANK_METEOR_SPOT.GetPositionX(), RS_HALION_TANK_METEOR_SPOT.GetPositionY()) <=
        10.0f)
        return MeteorTarget::TankEscape;
    return MeteorTarget::Raid;
}
}

void OnHalionCreatureUpdate(Creature* creature)
{
    if (!creature->IsAlive())
        return;

    switch (creature->GetEntry())
    {
        case NPC_METEOR_STRIKE_MARK:
            OnMeteorMark(creature, MeteorTargetOf(creature));
            break;
        case NPC_LIVING_INFERNO:
        case NPC_LIVING_EMBER:
            OnAddAlive(creature);
            break;
        default:
            break;
    }
}
}
