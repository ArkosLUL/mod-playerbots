/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_NAXXRAIDWIDEMULTIPLIERS_H
#define PLAYERBOTS_NAXXRAIDWIDEMULTIPLIERS_H

#include "HeiganWindows.h"
#include "KelthuzadWindows.h"
#include "LoathebWindows.h"
#include "Multiplier.h"
#include "NothWindows.h"
#include "SapphironWindows.h"
#include "ThaddiusWindows.h"

class NaxxThreatRedirectMultiplier : public Multiplier
{
public:
    NaxxThreatRedirectMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "naxx threat redirect"), heigan(botAI) {}
    float GetValue(Action* action) override;

private:
    NaxxHeigan::RedirectWindow heigan;
};

// Holds the offensive burst cooldowns until the boss's actual DPS check. One multiplier for all six
// bosses so the IsDpsCooldownAction early-out runs once per action instead of six times.
class NaxxBurstWindowMultiplier : public Multiplier
{
public:
    NaxxBurstWindowMultiplier(PlayerbotAI* botAI)
        : Multiplier(botAI, "naxx burst window"), kelthuzad(botAI), sapphiron(botAI), thaddius(botAI), loatheb(botAI), noth(botAI)
    {
    }
    float GetValue(Action* action) override;

private:
    // Sweeps every boss helper, so it is cached for the rest of the tick rather than re-run per
    // action. Each helper resolves through "find target", which utf8-lowercases the whole threat
    // list on a 1 ms cache.
    float EvaluateWindow();

    NaxxKelthuzad::BurstWindow kelthuzad;
    NaxxSapphiron::BurstWindow sapphiron;
    NaxxThaddius::BurstWindow thaddius;
    NaxxLoatheb::BurstWindow loatheb;
    NaxxNoth::BurstWindow noth;

    uint32 cachedAtMs = 0;
    float cachedValue = 1.0f;
};

#endif
