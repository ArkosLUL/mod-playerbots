/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONTWILIGHTMULTIPLIERS_H
#define PLAYERBOTS_RSHALIONTWILIGHTMULTIPLIERS_H

#include "Multiplier.h"

class RsHalionP2Multiplier : public Multiplier
{
public:
    RsHalionP2Multiplier(PlayerbotAI* botAI) : Multiplier(botAI, "rs halion p2") {}
    float GetValue(Action* action) override;
};

#endif
