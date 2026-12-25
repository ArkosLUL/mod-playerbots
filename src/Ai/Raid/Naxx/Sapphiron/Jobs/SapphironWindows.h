/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SAPPHIRONWINDOWS_H
#define PLAYERBOTS_SAPPHIRONWINDOWS_H

#include <optional>

#include "SapphironBossHelper.h"

namespace NaxxSapphiron
{
class BurstWindow
{
public:
    explicit BurstWindow(PlayerbotAI* botAI) : helper(botAI) {}

    std::optional<float> Value();

private:
    SapphironBossHelper helper;
};
}  // namespace NaxxSapphiron

#endif
