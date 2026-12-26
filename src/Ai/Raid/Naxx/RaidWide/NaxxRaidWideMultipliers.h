/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_NAXXRAIDWIDEMULTIPLIERS_H
#define PLAYERBOTS_NAXXRAIDWIDEMULTIPLIERS_H

#include "HeiganWindows.h"
#include "Multiplier.h"

class NaxxThreatRedirectMultiplier : public Multiplier
{
public:
    NaxxThreatRedirectMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "naxx threat redirect"), heigan(botAI) {}
    float GetValue(Action* action) override;

private:
    NaxxHeigan::RedirectWindow heigan;
};

class NaxxBurstWindowMultiplier : public Multiplier
{
public:
    NaxxBurstWindowMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "naxx burst window") {}
    float GetValue(Action* action) override;

private:
    uint32 cachedAtMs = 0;
    float cachedValue = 1.0f;
};

#endif
