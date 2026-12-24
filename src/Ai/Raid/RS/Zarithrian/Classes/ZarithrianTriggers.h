/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSZARITHRIANTRIGGERS_H
#define PLAYERBOTS_RSZARITHRIANTRIGGERS_H

#include "Trigger.h"

class RsZarithrianAddsTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs zarithrian adds";

    RsZarithrianAddsTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsZarithrianTankTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs zarithrian tank";

    RsZarithrianTankTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
