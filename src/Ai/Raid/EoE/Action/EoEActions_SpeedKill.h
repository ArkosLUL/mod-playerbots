/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_EOEACTIONS_SPEEDKILL_H
#define PLAYERBOTS_EOEACTIONS_SPEEDKILL_H

#include "Action.h"
#include "PlayerbotAI.h"

#include <string>
#include <unordered_map>

class MalygosSpeedKillBurstAction : public Action
{
public:
    static constexpr char const* Name = "malygos speed kill burst";

    MalygosSpeedKillBurstAction(PlayerbotAI* botAI) : Action(botAI, Name) {}

    bool Execute(Event event) override;

private:
    std::unordered_map<std::string, uint32> _triedMs;
};

#endif
