/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ANUBREKHANMULTIPLIERS_H
#define PLAYERBOTS_ANUBREKHANMULTIPLIERS_H

#include "AnubrekhanBossHelper.h"
#include "Multiplier.h"

class AnubrekhanGenericMultiplier : public Multiplier
{
public:
    AnubrekhanGenericMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "anubrekhan generic"), helper(botAI) {}

public:
    float GetValue(Action* action) override;

private:
    AnubrekhanBossHelper helper;
};

#endif
