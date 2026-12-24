/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANAMULTIPLIERS_H
#define PLAYERBOTS_RSSAVIANAMULTIPLIERS_H

#include "Multiplier.h"

class RsSavianaBeaconMultiplier : public Multiplier
{
public:
    RsSavianaBeaconMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "rs saviana beacon") {}
    float GetValue(Action* action) override;
};

class RsSavianaMeleeSpreadMultiplier : public Multiplier
{
public:
    RsSavianaMeleeSpreadMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "rs saviana melee spread") {}
    float GetValue(Action* action) override;
};

#endif
