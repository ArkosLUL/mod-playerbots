/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_LOATHEBWINDOWS_H
#define PLAYERBOTS_LOATHEBWINDOWS_H

#include <optional>

#include "LoathebBossHelper.h"

namespace NaxxLoatheb
{
class BurstWindow
{
public:
    explicit BurstWindow(PlayerbotAI* botAI) : botAI(botAI), helper(botAI) {}

    // Has to run on every sweep, before any boss's Value: it clears the fight timer.
    void Refresh();
    std::optional<float> Value();

private:
    // Fungal Creep is not scripted in this core's boss_loatheb.cpp, so without a timed fallback the
    // cooldowns would be held for the whole fight.
    static constexpr uint32 LOATHEB_FALLBACK_MS = 45000;

    PlayerbotAI* botAI;
    LoathebBossHelper helper;
    bool up = false;
    uint32 fightStartMs = 0;
};
}  // namespace NaxxLoatheb

#endif
