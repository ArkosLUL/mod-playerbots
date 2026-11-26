/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANG_H
#define PLAYERBOTS_ICCSAURFANG_H

#include <vector>

#include "Define.h"
#include "RaidBurstWindow.h"

class PlayerbotAI;

namespace IccSaurfang
{
RaidBurstWindow IccSaurfangBurstWindow(PlayerbotAI* botAI);
std::vector<uint32> const& GetDbsOpenerBosses(PlayerbotAI* botAI);
}

using IccSaurfang::GetDbsOpenerBosses;
using IccSaurfang::IccSaurfangBurstWindow;

#endif
