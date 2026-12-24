/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSBALTHARUSTRIGGERS_H
#define PLAYERBOTS_RSBALTHARUSTRIGGERS_H

#include "Trigger.h"

class RsBaltharusBrandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs baltharus brand";

    RsBaltharusBrandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsBaltharusTankPositionTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs baltharus tank position";

    RsBaltharusTankPositionTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsBaltharusAvoidFrontTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs baltharus avoid front";

    RsBaltharusAvoidFrontTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsBaltharusHealerPositionTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs baltharus healer position";

    RsBaltharusHealerPositionTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
