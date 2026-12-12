/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMULTIPLIERS_MARROWGAR_H
#define PLAYERBOTS_ICCMULTIPLIERS_MARROWGAR_H

#include "Multiplier.h"
#include "RaidSplash.h"

class IccLmBrakeMultiplier : public Multiplier
{
public:
    IccLmBrakeMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc lm brake") {}
    float GetValue(Action* action) override;

private:
    bool LeavesGroundArea(Action* action);

    RaidSplashCache _splash;
};

#endif
