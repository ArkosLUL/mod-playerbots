/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRASHTRIGGERS_H
#define PLAYERBOTS_RSTRASHTRIGGERS_H

#include "Trigger.h"

class RsTrashMainTankTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs trash main tank";

    RsTrashMainTankTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsTrashAssistTankTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs trash assist tank";

    RsTrashAssistTankTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsTrashRangedTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs trash ranged";

    RsTrashRangedTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsTrashMeleeFlankTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs trash melee flank";

    RsTrashMeleeFlankTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsTrashAddsTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs trash adds";

    RsTrashAddsTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
