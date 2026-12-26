/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_LOATHEBTRIGGERS_H
#define PLAYERBOTS_LOATHEBTRIGGERS_H

#include "LoathebBossHelper.h"
#include "Trigger.h"

class LoathebTrigger : public Trigger
{
public:
    static constexpr char const* Name = "loatheb";

    LoathebTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    LoathebBossHelper helper;
};

#endif
