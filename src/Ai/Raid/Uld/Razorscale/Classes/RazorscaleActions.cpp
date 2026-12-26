/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazorscaleActions.h"

#include "EncounterHelpers.h"
#include "Playerbots.h"

namespace UldRazorscale
{
void SetMoon(Player* bot, Unit* target) { EncounterHelpers::MarkTargetWithMoon(bot, target); }

void SetSkull(Player* bot, Unit* target)
{
    EncounterHelpers::MarkTargetWithSkull(bot, target);
    EncounterHelpers::SetRtiTarget(RaidRows::AiOf(bot), "skull", target);
}
}
