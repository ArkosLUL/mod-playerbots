/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NothWindows.h"

namespace NaxxNoth
{
std::optional<float> BurstWindow::Value()
{
    if (!helper.UpdateBossAI())
    {
        return std::nullopt;
    }
    return helper.IsBalconyPhase() ? 0.0f : 1.0f;
}
}  // namespace NaxxNoth
