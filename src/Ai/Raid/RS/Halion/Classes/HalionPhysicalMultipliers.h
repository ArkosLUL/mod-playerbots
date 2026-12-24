/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONPHYSICALMULTIPLIERS_H
#define PLAYERBOTS_RSHALIONPHYSICALMULTIPLIERS_H

#include "Multiplier.h"

class RsHalionCombustionMultiplier : public Multiplier
{
public:
    RsHalionCombustionMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "rs halion combustion safe") {}
    float GetValue(Action* action) override;
};

class RsHalionMeteorMultiplier : public Multiplier
{
public:
    RsHalionMeteorMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "rs halion meteor") {}
    float GetValue(Action* action) override;
};

class RsHalionMeleeFlankMultiplier : public Multiplier
{
public:
    RsHalionMeleeFlankMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "rs halion melee flank") {}
    float GetValue(Action* action) override;
};

#endif
