/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_GOTHIKWINDOWS_H
#define PLAYERBOTS_GOTHIKWINDOWS_H

#include <optional>

class PlayerbotAI;

namespace NaxxGothik
{
bool HoldsRedirect(PlayerbotAI* botAI);

// His balcony phase is readable straight off the unit flag the core script sets
// (boss_gothik.cpp:232), which is all this needs.
std::optional<float> BurstWindow(PlayerbotAI* botAI);
}  // namespace NaxxGothik

#endif
