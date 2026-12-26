/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SAPPHIRONTRIGGERS_H
#define PLAYERBOTS_SAPPHIRONTRIGGERS_H

#include "SapphironBossHelper.h"
#include "Trigger.h"

class SapphironGroundTrigger : public Trigger
{
public:
    static constexpr char const* Name = "sapphiron ground";

    SapphironGroundTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    SapphironBossHelper helper;
};

class SapphironFlightTrigger : public Trigger
{
public:
    static constexpr char const* Name = "sapphiron flight";

    SapphironFlightTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    SapphironBossHelper helper;
};

#endif
