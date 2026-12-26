/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_NOTHWINDOWS_H
#define PLAYERBOTS_NOTHWINDOWS_H

#include <optional>

#include "NothBossHelper.h"

namespace NaxxNoth
{
class BurstWindow
{
public:
    explicit BurstWindow(PlayerbotAI* botAI) : helper(botAI) {}

    std::optional<float> Value();

private:
    NothBossHelper helper;
};
}  // namespace NaxxNoth

#endif
