/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadWindows.h"

namespace NaxxKelthuzad
{
std::optional<float> BurstWindow::Value()
{
    if (!helper.UpdateBossAI())
    {
        return std::nullopt;
    }
    if (helper.IsPhaseOne())
    {
        return 0.0f;
    }
    // Phase 2 below the Guardian threshold is the actual DPS race.
    Unit* boss = helper.GetBoss();
    return boss && boss->GetHealthPct() <= KELTHUZAD_GUARDIAN_PCT ? 1.0f : 0.0f;
}
}  // namespace NaxxKelthuzad
