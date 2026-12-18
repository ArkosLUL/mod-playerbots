/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCVALITHRIADREAM_H
#define PLAYERBOTS_ICCVALITHRIADREAM_H

#include <vector>

#include "ValithriaState.h"

namespace IccValithria
{
enum class VdFlight : uint8
{
    None,
    Refresh,
    Cloud,
    Human,
    Hover,
    Descend,
    Land,
    Clear,
    Approach,
    Carry,
    Join,
    Wait
};

void UpdateDream(VdState& st, Player* bot, std::vector<Player*> const& members, uint32 now);
VdFlight GetVdFlight(PlayerbotAI* botAI, Position& dest);
int32 VdDreamStillMs(Player* bot, Aura const* dream);
bool IsVdDreamAuraHeld(PlayerbotAI* botAI);
bool WantsVdDreamAura(PlayerbotAI* botAI);
bool IsVdDreamMasteryHeld(PlayerbotAI* botAI);
bool WantsVdDreamMastery(PlayerbotAI* botAI);
}

#endif
