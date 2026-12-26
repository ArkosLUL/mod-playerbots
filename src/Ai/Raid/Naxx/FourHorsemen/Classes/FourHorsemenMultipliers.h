/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_FOURHORSEMENMULTIPLIERS_H
#define PLAYERBOTS_FOURHORSEMENMULTIPLIERS_H

#include "Multiplier.h"

class FourhorsemanGenericMultiplier : public Multiplier
{
public:
    FourhorsemanGenericMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "fourhorseman generic") {}

public:
    float GetValue(Action* action) override;
};

#endif
