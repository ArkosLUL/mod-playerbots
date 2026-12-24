/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSZARITHRIANMULTIPLIERS_H
#define PLAYERBOTS_RSZARITHRIANMULTIPLIERS_H

#include "RSMinibossRows.h"
#include "RaidAntiFear.h"
#include "ZarithrianDefensives.h"
#include "ZarithrianTanks.h"

class RsZarithrianYieldMultiplier : public RsYieldMultiplier
{
public:
    RsZarithrianYieldMultiplier(PlayerbotAI* botAI)
        : RsYieldMultiplier(botAI, "rs zarithrian yield", &RsZarithrian::GetZarithrianYield) {}
};

class RsZarithrianTotemGuardMultiplier : public RaidAntiFearTotemGuardMultiplier
{
public:
    RsZarithrianTotemGuardMultiplier(PlayerbotAI* botAI)
        : RaidAntiFearTotemGuardMultiplier(botAI, "rs zarithrian totem guard") {}

protected:
    bool FearWindowActive() override { return RsZarithrian::KeepsZarithrianTotem(botAI); }
};

#endif
