/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONTWILIGHTTRIGGERS_H
#define PLAYERBOTS_RSHALIONTWILIGHTTRIGGERS_H

#include "Trigger.h"

class RsHalionCutterTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion cutter";

    RsHalionCutterTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionConsumptionTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion consumption";

    RsHalionConsumptionTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionHealConsumptionTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion heal consumption";

    RsHalionHealConsumptionTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionP2TankPositionTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion p2 tank position";

    RsHalionP2TankPositionTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionP2AvoidConesTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion p2 avoid cones";

    RsHalionP2AvoidConesTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
