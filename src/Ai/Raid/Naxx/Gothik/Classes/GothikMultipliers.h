/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_GOTHIKMULTIPLIERS_H
#define PLAYERBOTS_GOTHIKMULTIPLIERS_H

#include "GothikBossHelper.h"
#include "Multiplier.h"

class GothikGenericMultiplier : public Multiplier
{
public:
    GothikGenericMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "gothik generic"), helper(botAI) {}
    float GetValue(Action* action) override;

private:
    GothikBossHelper helper;
};

#endif
