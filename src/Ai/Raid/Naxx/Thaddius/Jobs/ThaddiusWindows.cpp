/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThaddiusWindows.h"

#include "NaxxFindTarget.h"

namespace NaxxThaddius
{
bool HoldsRedirect(PlayerbotAI* botAI)
{
    return NaxxFindTarget(botAI, "stalagg") || NaxxFindTarget(botAI, "feugen");
}

std::optional<float> BurstWindow::Value()
{
    if (!helper.UpdateBossAI())
    {
        return std::nullopt;
    }
    // Save everything for the boss himself - he has a 5 minute enrage.
    return helper.IsPhaseThaddius() ? 1.0f : 0.0f;
}
}  // namespace NaxxThaddius
