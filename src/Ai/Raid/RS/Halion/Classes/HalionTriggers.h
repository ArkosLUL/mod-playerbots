/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONTRIGGERS_H
#define PLAYERBOTS_RSHALIONTRIGGERS_H

#include "Trigger.h"

class RsHalionPortalTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion portal";

    RsHalionPortalTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionTargetTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion target";

    RsHalionTargetTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionRealmHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion realm heal";

    RsHalionRealmHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
