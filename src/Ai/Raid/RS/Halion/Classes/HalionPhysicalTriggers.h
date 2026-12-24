/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONPHYSICALTRIGGERS_H
#define PLAYERBOTS_RSHALIONPHYSICALTRIGGERS_H

#include "Trigger.h"

class RsHalionStartPositionTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion start position";

    RsHalionStartPositionTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionCombustionTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion combustion";

    RsHalionCombustionTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionMeteorTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion meteor";

    RsHalionMeteorTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionTankPositionTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion tank position";

    RsHalionTankPositionTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionAvoidConesTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion avoid cones";

    RsHalionAvoidConesTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
