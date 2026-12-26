/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ANUBREKHANACTIONS_H
#define PLAYERBOTS_ANUBREKHANACTIONS_H

#include "AnubrekhanBossHelper.h"
#include "AttackAction.h"
#include "MovementActions.h"
#include "Player.h"
#include "RaidRedirectThreat.h"

class AnubrekhanChooseTargetAction : public AttackAction
{
public:
    static constexpr char const* Name = "anub'rekhan choose target";

    AnubrekhanChooseTargetAction(PlayerbotAI* botAI) : AttackAction(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

private:
    AnubrekhanBossHelper helper;
};

// 32 waypoints put 6.9 yd between them, so the main tank's kite tracks the circle instead of
// jumping across it.
class AnubrekhanPositionAction : public RotateAroundTheCenterPointAction
{
public:
    static constexpr char const* Name = "anub'rekhan position";

    AnubrekhanPositionAction(PlayerbotAI* botAI)
        : RotateAroundTheCenterPointAction(botAI, Name, AnubrekhanBossHelper::RoomCenterX,
                                           AnubrekhanBossHelper::RoomCenterY, AnubrekhanBossHelper::KiteRadius, 32),
          helper(botAI)
    {
    }
    bool Execute(Event event) override;

private:
    bool KiteBoss();
    bool HoldAdds(Unit* boss);
    bool TakeRangedSlot(Unit* boss);
    bool TakeSwarmStack();
    // Rate-limited move to a slot the caller worked out; false when the bot is already parked there.
    bool MoveToSlot(float x, float y);

    AnubrekhanBossHelper helper;
};

class AnubrekhanRedirectThreatAction : public RaidRedirectThreatAction
{
public:
    static constexpr char const* Name = "anub'rekhan redirect threat";

    AnubrekhanRedirectThreatAction(PlayerbotAI* botAI) : RaidRedirectThreatAction(botAI, Name), helper(botAI) {}

protected:
    Player* GetRedirectTank() override;
    Unit* GetThreatDumpTarget() override;

private:
    AnubrekhanBossHelper helper;
};

#endif
