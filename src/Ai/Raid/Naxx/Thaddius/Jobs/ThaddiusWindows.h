/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_THADDIUSWINDOWS_H
#define PLAYERBOTS_THADDIUSWINDOWS_H

#include <optional>

#include "ThaddiusBossHelper.h"

namespace NaxxThaddius
{
// One tank per pet, so the main tank is only the right threat sink for one of the two.
bool HoldsRedirect(PlayerbotAI* botAI);

class BurstWindow
{
public:
    explicit BurstWindow(PlayerbotAI* botAI) : helper(botAI) {}

    std::optional<float> Value();

private:
    ThaddiusBossHelper helper;
};
}  // namespace NaxxThaddius

#endif
