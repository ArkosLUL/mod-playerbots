/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KologarnTargets.h"

#include "SpellHistory.h"

namespace UldKologarn
{
Unit* DpsPick(Player* bot)
{
    KologarnView const& view = ViewOf(bot);
    if (!view.engaged || PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot))
        return nullptr;

    Unit* rubble = PlayerbotAI::IsRangedDps(bot) ? NearestRubble(bot) : nullptr;
    Unit* target = rubble ? rubble : view.rightArm ? view.rightArm : view.kologarn;
    return CurrentTargetOf(bot) != target ? target : nullptr;
}

Unit* NearestRubble(Player* bot)
{
    return NearestTo(bot, ViewOf(bot).rubble, [bot](Unit* rubble)
                     { return bot->GetExactDist2d(rubble) <= ULDUAR_KOLOGARN_ROOM_SEARCH_RADIUS; });
}

bool FrostTrapDue(Player* bot)
{
    return Engaged(bot) && bot->getClass() == CLASS_HUNTER && !bot->GetSpellHistory()->HasCooldown(SPELL_FROST_TRAP) &&
           NearestRubble(bot);
}
}
