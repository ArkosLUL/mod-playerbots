/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HeiganWindows.h"

namespace NaxxHeigan
{
// Heigan spends 45s of every cycle REACT_PASSIVE on his ledge, so a redirect fired there burns
// its charges on nothing. Hold it for the arena return, where the tank has to rebuild while the
// raid is already back on the boss.
bool RedirectWindow::HoldsRedirect() { return helper.UpdateBossAI() && helper.IsFastDance(); }
}  // namespace NaxxHeigan
