/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSBALTHARUSMULTIPLIERS_H
#define PLAYERBOTS_RSBALTHARUSMULTIPLIERS_H

#include "Multiplier.h"

class RsBaltharusBrandSafeMultiplier : public Multiplier
{
public:
    RsBaltharusBrandSafeMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "rs baltharus brand safe") {}
    float GetValue(Action* action) override;
};

#endif
