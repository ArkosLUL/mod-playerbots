/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONPHASETHREEMULTIPLIERS_H
#define PLAYERBOTS_RSHALIONPHASETHREEMULTIPLIERS_H

#include "Multiplier.h"

class RsHalionHpBalanceMultiplier : public Multiplier
{
public:
    RsHalionHpBalanceMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "rs halion hp balance") {}
    float GetValue(Action* action) override;
};

class RsHalionRealmIsolationMultiplier : public Multiplier
{
public:
    RsHalionRealmIsolationMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "rs halion realm isolation") {}
    float GetValue(Action* action) override;
};

#endif
