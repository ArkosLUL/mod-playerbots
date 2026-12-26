/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_THADDIUSMULTIPLIERS_H
#define PLAYERBOTS_THADDIUSMULTIPLIERS_H

#include "Multiplier.h"
#include "ThaddiusBossHelper.h"

class ThaddiusPrepullMultiplier : public Multiplier
{
public:
    ThaddiusPrepullMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "thaddius prepull"), helper(botAI) {}

public:
    float GetValue(Action* action) override;

private:
    ThaddiusBossHelper helper;
};

class ThaddiusGenericMultiplier : public Multiplier
{
public:
    ThaddiusGenericMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "thaddius generic"), helper(botAI) {}

public:
    float GetValue(Action* action) override;

private:
    ThaddiusBossHelper helper;
};

#endif
