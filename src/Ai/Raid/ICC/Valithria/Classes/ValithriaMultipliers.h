/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMULTIPLIERS_VALITHRIA_H
#define PLAYERBOTS_ICCMULTIPLIERS_VALITHRIA_H

#include <unordered_map>

#include "Multiplier.h"
#include "RaidSplash.h"

class IccValithriaSplashMultiplier : public Multiplier
{
public:
    IccValithriaSplashMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc valithria splash") {}
    float GetValue(Action* action) override;

private:
    RaidSplashCache _splash;
};

class IccValithriaDreamTotemMultiplier : public Multiplier
{
public:
    IccValithriaDreamTotemMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc valithria dream totems") {}
    float GetValue(Action* action) override;
};

class IccValithriaWormDotMultiplier : public Multiplier
{
public:
    IccValithriaWormDotMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc valithria worm dots") {}
    float GetValue(Action* action) override;

private:
    bool IsDot(Action* action);

    std::unordered_map<Action*, bool> _dots;
};

#endif
