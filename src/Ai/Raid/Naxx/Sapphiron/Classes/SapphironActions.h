/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SAPPHIRONACTIONS_H
#define PLAYERBOTS_SAPPHIRONACTIONS_H

#include "MovementActions.h"
#include "ObjectGuid.h"
#include "SapphironBossHelper.h"

class SapphironGroundPositionAction : public MovementAction
{
public:
    static constexpr char const* Name = "sapphiron ground position";

    SapphironGroundPositionAction(PlayerbotAI* botAI) : MovementAction(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

protected:
    SapphironBossHelper helper;
};

class SapphironFlightPositionAction : public MovementAction
{
public:
    static constexpr char const* Name = "sapphiron flight position";

    SapphironFlightPositionAction(PlayerbotAI* botAI) : MovementAction(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

protected:
    // Result of a shelter attempt. Moving => this action owns the tick (cast-time
    // heals can't fire while the bot moves anyway). Sheltered => bot is stopped
    // behind its block, so the tick can yield to heals. None => nothing to do.
    enum class ShelterResult { None, Moving, Sheltered };

    SapphironBossHelper helper;
    ShelterResult MoveToNearestIcebolt();
    void ResetShelterLatch();

    // Per-bot state, latched for the duration of one flight phase (see cache in
    // Engine::CreateActionNode — actions are created once per bot and reused).
    ObjectGuid assignedBlockGuid;
    bool sheltered = false;
};

#endif
