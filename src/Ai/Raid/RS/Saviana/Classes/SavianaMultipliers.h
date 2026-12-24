/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANAMULTIPLIERS_H
#define PLAYERBOTS_RSSAVIANAMULTIPLIERS_H

#include "RSMinibossRows.h"
#include "SavianaTanks.h"

class RsSavianaYieldMultiplier : public RsYieldMultiplier
{
public:
    RsSavianaYieldMultiplier(PlayerbotAI* botAI)
        : RsYieldMultiplier(botAI, "rs saviana yield", &RsSaviana::GetSavianaYield) {}
};

#endif
