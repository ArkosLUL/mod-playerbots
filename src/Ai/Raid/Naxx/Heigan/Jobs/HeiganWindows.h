/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_HEIGANWINDOWS_H
#define PLAYERBOTS_HEIGANWINDOWS_H

#include "HeiganBossHelper.h"

namespace NaxxHeigan
{
class RedirectWindow
{
public:
    explicit RedirectWindow(PlayerbotAI* botAI) : helper(botAI) {}

    bool HoldsRedirect();

private:
    HeiganBossHelper helper;
};
}  // namespace NaxxHeigan

#endif
