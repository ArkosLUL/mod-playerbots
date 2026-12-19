/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCGUNSHIP_H
#define PLAYERBOTS_ICCGUNSHIP_H

#include "RaidBurstWindow.h"

class PlayerbotAI;

namespace IccGunship
{
RaidBurstWindow IccGunshipBurstWindow(PlayerbotAI* botAI);
}

using IccGunship::IccGunshipBurstWindow;

#endif
