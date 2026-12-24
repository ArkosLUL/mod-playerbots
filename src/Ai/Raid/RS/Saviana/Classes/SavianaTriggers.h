/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANATRIGGERS_H
#define PLAYERBOTS_RSSAVIANATRIGGERS_H

#include "Trigger.h"

class RsSavianaConflagrationTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs saviana conflagration";

    RsSavianaConflagrationTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsSavianaAvoidFrontTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs saviana avoid front";

    RsSavianaAvoidFrontTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsSavianaTankPositionTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs saviana tank position";

    RsSavianaTankPositionTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsSavianaMeleeSpreadTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs saviana melee spread";

    RsSavianaMeleeSpreadTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
