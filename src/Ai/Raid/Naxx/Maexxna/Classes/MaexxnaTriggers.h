/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_MAEXXNATRIGGERS_H
#define PLAYERBOTS_MAEXXNATRIGGERS_H

#include "Trigger.h"

class MaexxnaTrigger : public Trigger
{
public:
    static constexpr char const* Name = "maexxna";

    MaexxnaTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class MaexxnaWebWrapTrigger : public Trigger
{
public:
    static constexpr char const* Name = "maexxna web wrap";

    MaexxnaWebWrapTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class MaexxnaSpiderlingsTrigger : public Trigger
{
public:
    static constexpr char const* Name = "maexxna spiderlings";

    MaexxnaSpiderlingsTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
