/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxRaidWideMultipliers.h"

#include "EncounterHelpers.h"
#include "FourHorsemenWindows.h"
#include "GluthWindows.h"
#include "GothikWindows.h"
#include "HunterActions.h"
#include "Playerbots.h"
#include "RazuviousWindows.h"
#include "RogueActions.h"
#include "Timer.h"

float NaxxThreatRedirectMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<CastMisdirectionOnMainTankAction*>(action) &&
        !dynamic_cast<CastTricksOfTheTradeOnMainTankAction*>(action))
    {
        return 1.0f;
    }

    // Encounters where the main tank is not the right threat sink: tank swaps on a debuff stack,
    // mind-controlled tanks, or one tank per boss.
    if (NaxxGluth::HoldsRedirect(botAI) || NaxxRazuvious::HoldsRedirect(botAI) || NaxxGothik::HoldsRedirect(botAI) ||
        NaxxFourHorsemen::HoldsRedirect(botAI) || NaxxThaddius::HoldsRedirect(botAI) || heigan.HoldsRedirect())
    {
        return 0.0f;
    }
    return 1.0f;
}

float NaxxBurstWindowMultiplier::GetValue(Action* action)
{
    if (!action)
    {
        return 1.0f;
    }

    if (!EncounterHelpers::IsDpsCooldownAction(bot, action))
    {
        return 1.0f;
    }

    uint32 now = getMSTime();
    if (now != cachedAtMs || !cachedAtMs)
    {
        cachedAtMs = now;
        cachedValue = EvaluateWindow();
    }
    return cachedValue;
}

float NaxxBurstWindowMultiplier::EvaluateWindow()
{
    // Resolved up front rather than in encounter order, so the fight timer is cleared even when an
    // earlier boss's branch takes the return.
    loatheb.Refresh();

    if (std::optional<float> const window = kelthuzad.Value())
    {
        return *window;
    }
    if (std::optional<float> const window = sapphiron.Value())
    {
        return *window;
    }
    if (std::optional<float> const window = thaddius.Value())
    {
        return *window;
    }
    if (std::optional<float> const window = loatheb.Value())
    {
        return *window;
    }
    if (std::optional<float> const window = noth.Value())
    {
        return *window;
    }
    return NaxxGothik::BurstWindow(botAI).value_or(1.0f);
}
