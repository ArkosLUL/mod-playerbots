/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_KELTHUZADMULTIPLIERS_H
#define PLAYERBOTS_KELTHUZADMULTIPLIERS_H

#include "KelthuzadBossHelper.h"
#include "Multiplier.h"

class KelthuzadGenericMultiplier : public Multiplier
{
public:
    KelthuzadGenericMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "kelthuzad generic"), helper(botAI) {}
    float GetValue(Action* action) override;

private:
    KelthuzadBossHelper helper;
};

#endif
