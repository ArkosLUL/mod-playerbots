/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SAPPHIRONMULTIPLIERS_H
#define PLAYERBOTS_SAPPHIRONMULTIPLIERS_H

#include "Multiplier.h"
#include "SapphironBossHelper.h"

class SapphironGenericMultiplier : public Multiplier
{
public:
    SapphironGenericMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "sapphiron generic"), helper(botAI) {}

    float GetValue(Action* action) override;

private:
    SapphironBossHelper helper;
};

#endif
