/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_FAERLINATRIGGERS_H
#define PLAYERBOTS_FAERLINATRIGGERS_H

#include "Trigger.h"

class FaerlinaTrigger : public Trigger
{
public:
    static constexpr char const* Name = "faerlina";

    FaerlinaTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class FaerlinaFrenzyTrigger : public Trigger
{
public:
    static constexpr char const* Name = "faerlina frenzy";

    FaerlinaFrenzyTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
