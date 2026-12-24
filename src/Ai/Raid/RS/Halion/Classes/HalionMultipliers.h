/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONMULTIPLIERS_H
#define PLAYERBOTS_RSHALIONMULTIPLIERS_H

#include "Multiplier.h"
#include "RaidSplash.h"

class RsHalionHoldMultiplier : public Multiplier
{
public:
    RsHalionHoldMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "rs halion hold") {}
    float GetValue(Action* action) override;

private:
    RaidSplashCache _splash;
};

class RsHalionHelpMultiplier : public Multiplier
{
public:
    RsHalionHelpMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "rs halion help") {}
    float GetValue(Action* action) override;
};

#endif
