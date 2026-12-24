/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionActions.h"

#include <cmath>

#include "GameObject.h"
#include "HalionHeals.h"
#include "HalionPortals.h"
#include "HalionState.h"
#include "HalionTargets.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "Timer.h"
#include "WorldPacket.h"
#include "WorldSession.h"

using namespace RsHalion;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;

bool Near(Position const& a, float x, float y)
{
    return std::fabs(a.GetPositionX() - x) <= WALK_SPOT_TOLERANCE &&
           std::fabs(a.GetPositionY() - y) <= WALK_SPOT_TOLERANCE;
}
}

bool RsHalionWalkAction::WalkFor(bool (*getter)(PlayerbotAI*, Position&), MovementPriority priority, bool interrupt)
{
    Position spot;
    if (!getter(botAI, spot))
    {
        walking = false;
        return false;
    }

    if (walking && bot->isMoving() && Booked(walkSpot) && Near(walkSpot, spot.GetPositionX(), spot.GetPositionY()))
        return true;

    return WalkTo(spot, priority, interrupt);
}

bool RsHalionWalkAction::Booked(Position const& spot)
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return Near(spot, last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY());
}

bool RsHalionWalkAction::WalkTo(Position const& spot, MovementPriority priority, bool interrupt)
{
    if (bot->IsMovementPreventedByCasting())
    {
        if (!interrupt)
            return false;

        bot->InterruptNonMeleeSpells(true);
    }

    uint32 const now = getMSTime();
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    bool const ours = walking && Booked(walkSpot);
    bool const redirect = ours && !Near(walkSpot, spot.GetPositionX(), spot.GetPositionY());
    bool const stalled = ours && !bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS;
    HalionMine const* mine = MineOf(bot);
    bool const sibling = !ours && mine && mine->walkBooked &&
                         Booked(Position(mine->booked.x, mine->booked.y, spot.GetPositionZ()));
    if (redirect || stalled || sibling)
        last.clear();

    walkSpot = spot;
    walking = true;
    walkIssuedMs = now;
    if (!MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                false, priority))
        return false;

    SetWalkBooked(bot, {spot.GetPositionX(), spot.GetPositionY()});
    return true;
}

bool RsHalionPortalAction::Execute(Event /*event*/)
{
    GameObject* portal = GetHalionPortal(botAI);
    if (!portal)
        return WalkFor(&GetHalionPortalWalk, MovementPriority::MOVEMENT_FORCED, true);

    bot->RemoveAurasByType(SPELL_AURA_ALLOW_ONLY_ABILITY);
    WorldPacket data(CMSG_GAMEOBJ_USE);
    data << portal->GetGUID();
    bot->GetSession()->HandleGameObjectUseOpcode(data);
    SetPortalUsed(bot, getMSTime());
    return true;
}

bool RsHalionTargetAction::Execute(Event /*event*/)
{
    Unit* target = GetHalionTarget(botAI);
    return target && AttackDirect(target);
}

bool RsHalionRealmHealAction::Execute(Event /*event*/)
{
    Player* target = GetHalionRealmHealTarget(botAI);
    return target && CastRaidThroughputHeal(botAI, target);
}
