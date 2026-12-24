/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDMULTIPLIERS_AURIAYA_H
#define PLAYERBOTS_ULDMULTIPLIERS_AURIAYA_H

#include "Multiplier.h"
#include "RaidAntiFear.h"

class AuriayaAntiFearTotemGuardMultiplier : public RaidAntiFearTotemGuardMultiplier
{
public:
    AuriayaAntiFearTotemGuardMultiplier(PlayerbotAI* botAI)
        : RaidAntiFearTotemGuardMultiplier(botAI, "auriaya anti fear totem guard multiplier")
    {
    }

protected:
    bool FearWindowActive() override;
};

class AuriayaFloorReachHoldMultiplier : public Multiplier
{
public:
    AuriayaFloorReachHoldMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "auriaya floor reach hold") {}
    float GetValue(Action* action) override;
};

#endif
