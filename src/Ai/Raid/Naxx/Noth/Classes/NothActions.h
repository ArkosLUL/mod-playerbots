/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_NOTHACTIONS_H
#define PLAYERBOTS_NOTHACTIONS_H

#include "AttackAction.h"
#include "MovementActions.h"
#include "NothBossHelper.h"

class NothChooseTargetAction : public AttackAction
{
public:
    static constexpr char const* Name = "noth choose target";

    NothChooseTargetAction(PlayerbotAI* botAI) : AttackAction(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

private:
    NothBossHelper helper;
};

class NothPositionAction : public MovementAction
{
public:
    static constexpr char const* Name = "noth position";

    NothPositionAction(PlayerbotAI* botAI) : MovementAction(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

private:
    // Plagued Warriors cleave, so the tank holding them steps off anyone who wanders into the swing.
    static constexpr float CleaveSpread = 5.0f;
    // Where a bot being chased by a Plagued Champion parks so the add tank can pick the add up.
    // Outside CleaveSpread, or the tank keeps stepping away from the bot that just brought it in.
    static constexpr float AddTankHandoffDistance = 10.0f;
    // Adds dragged further than this leave the healers behind.
    static constexpr float HealerLeashDistance = 25.0f;
    static constexpr float MeleeCloseDistance = 10.0f;

    bool PositionAssistTank(Unit* currentTarget);
    bool DragChampionToAddTank();
    bool MoveToClamped(float x, float y);

    NothBossHelper helper;
};

class NothDispelCurseAction : public Action
{
public:
    static constexpr char const* Name = "noth dispel curse";

    NothDispelCurseAction(PlayerbotAI* botAI) : Action(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;
    bool isUseful() override;

private:
    Unit* GetAssignedTarget();
    // Position of this bot among the group's living decursers, in group order, so N decursers start
    // on N different targets instead of all racing for the first one. -1 when the bot cannot decurse.
    int32 GetDecurserIndex() const;

    NothBossHelper helper;
};

#endif
