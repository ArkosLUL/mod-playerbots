/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_BURSTWINDOWSTRATEGY_H
#define PLAYERBOTS_BURSTWINDOWSTRATEGY_H

#include "Strategy.h"

class PlayerbotAI;

class HoldBurstUntilTankEngagedMultiplier : public Multiplier
{
public:
    HoldBurstUntilTankEngagedMultiplier(PlayerbotAI* botAI);

    float GetValue(Action* action) override;
};

class BurstWindowStrategy : public Strategy
{
public:
    BurstWindowStrategy(PlayerbotAI* botAI) : Strategy(botAI) {}

    void OnTick() override;
    void InitMultipliers(std::vector<Multiplier*>& multipliers) override;
    std::string const getName() override { return "burst"; }
};

#endif
