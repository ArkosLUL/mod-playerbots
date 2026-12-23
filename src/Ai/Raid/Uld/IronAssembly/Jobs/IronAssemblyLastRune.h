/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDIRONASSEMBLYLASTRUNE_H
#define PLAYERBOTS_ULDIRONASSEMBLYLASTRUNE_H

#include "IronAssemblyState.h"

namespace UldIronAssembly
{
void UpdateIronAssemblyLastRune(IronAssemblyEncounterState& state, PlayerbotAI* botAI, Player* bot,
                                IronAssemblyTargets const& targets);

IronAssemblyLastRune const* IronAssemblyHeldPlace(Player const* bot);
float IronAssemblyLastRuneLeftS(IronAssemblyLastRune const& place);
bool IronAssemblyHealerWaits(Player* bot);

struct IronAssemblyLastRuneTankSpot
{
    Position spot;
    float tolerance = ULDUAR_IRON_ASSEMBLY_LAST_RUNE_TANK_TOLERANCE;
    bool backpedal = false;
};

bool TryGetIronAssemblyLastRuneTankSpot(Player const* bot, Unit* boss, IronAssemblyLastRuneTankSpot& tank);
}

#endif
