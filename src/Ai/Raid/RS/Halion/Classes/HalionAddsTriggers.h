/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONADDSTRIGGERS_H
#define PLAYERBOTS_RSHALIONADDSTRIGGERS_H

#include "Trigger.h"

class RsHalionAddsTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion adds";

    RsHalionAddsTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionAddTankTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion add tank";

    RsHalionAddTankTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
