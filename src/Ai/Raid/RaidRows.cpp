/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RaidRows.h"

#include "GameObject.h"
#include "LastMovementValue.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "WorldPacket.h"
#include "WorldSession.h"

namespace RaidRows
{
bool ResolveStand(Player* bot, Stand const& stand, float& x, float& y, float& z)
{
    x = stand.at.x;
    y = stand.at.y;
    z = stand.z.value_or(bot->GetPositionZ());
    if (stand.z)
        return true;

    float const ground = bot->GetMapWaterOrGroundLevel(x, y, z);
    if (ground > INVALID_HEIGHT)
        z = ground;

    return bot->GetMap()->CheckCollisionAndGetValidCoords(bot, bot->GetPositionX(), bot->GetPositionY(),
                                                          bot->GetPositionZ(), x, y, z, stand.forced);
}

PlayerbotAI* AiOf(Player* bot) { return GET_PLAYERBOT_AI(bot); }

Unit* CurrentTargetOf(Player* bot)
{
    AiObjectContext* context = AiOf(bot)->GetAiObjectContext();
    return AI_VALUE(Unit*, "current target");
}

bool RaidPickTrigger::IsActive()
{
    Unit* pick = _pick(bot);
    return pick && (AI_VALUE(Unit*, "current target") != pick || RaidPetOffPick(botAI, pick));
}

bool RaidMoveAction::Execute(Event /*event*/)
{
    std::optional<Stand> const stand = _where(bot);
    return stand && Go(*stand);
}

bool RaidPortalAction::Execute(Event /*event*/)
{
    GameObject* portal = _portal(bot);
    if (!portal)
        return false;

    if (!portal->IsWithinDistInMap(bot, portal->GetInteractionDistance()))
        return MoveTo(portal, 0.0f, MovementPriority::MOVEMENT_COMBAT);

    WorldPacket data(CMSG_GAMEOBJ_USE);
    data << portal->GetGUID();
    bot->GetSession()->HandleGameObjectUseOpcode(data);
    return true;
}

void RaidTankAction::Face(Unit* target)
{
    if (bot->GetVictim() != target)
        Attack(target);
    else if (bot->GetTarget() != target->GetGUID())
        bot->SetSelection(target->GetGUID());
}

void RaidTankAction::Leave(Unit* target)
{
    if (!target || (bot->GetVictim() != target && AI_VALUE(Unit*, "current target") != target))
        return;

    bot->AttackStop();
    context->GetValue<Unit*>("current target")->Set(nullptr);
}

bool RaidTankAction::StandStill()
{
    if (bot->isMoving())
    {
        bot->StopMoving();
        AI_VALUE(LastMovement&, "last movement").clear();
    }
    return false;
}

bool RaidPickAction::Execute(Event /*event*/)
{
    Unit* target = _pick(bot);
    if (!target)
        return false;

    bool const attacked = AttackDirect(target);
    if (_after)
        _after(bot, target);

    return attacked;
}
}
