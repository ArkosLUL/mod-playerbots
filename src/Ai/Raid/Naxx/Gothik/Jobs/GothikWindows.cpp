/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GothikWindows.h"

#include "NaxxFindTarget.h"
#include "Unit.h"

namespace NaxxGothik
{
bool HoldsRedirect(PlayerbotAI* botAI) { return NaxxFindTarget(botAI, "gothik the harvester") != nullptr; }

std::optional<float> BurstWindow(PlayerbotAI* botAI)
{
    Unit* gothik = NaxxFindTarget(botAI, "gothik the harvester");
    if (!gothik)
    {
        return std::nullopt;
    }
    return gothik->HasUnitFlag(UNIT_FLAG_DISABLE_MOVE) ? 0.0f : 1.0f;
}
}  // namespace NaxxGothik
