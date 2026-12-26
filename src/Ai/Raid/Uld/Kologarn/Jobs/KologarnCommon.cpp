/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KologarnCommon.h"

#include "Playerbots.h"
#include "UldScripts.h"

namespace UldKologarn
{
namespace
{
RaidTickViews<KologarnView> tickViews;

KologarnView Look(Player* bot)
{
    KologarnView view;
    PlayerbotAI* botAI = AiOf(bot);
    AiObjectContext* context = botAI->GetAiObjectContext();
    for (ObjectGuid const& guid : AI_VALUE(GuidVector, "possible targets no los"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        if (unit->GetEntry() == NPC_RUBBLE)
            view.rubble.push_back(unit);
        else if (unit->GetEntry() == NPC_KOLOGARN && !view.kologarn)
            view.kologarn = unit;
        else if (unit->GetEntry() == NPC_RIGHT_ARM && !view.rightArm)
            view.rightArm = unit;
    }

    view.engaged = view.kologarn && view.kologarn->IsInCombat();
    return view;
}
}

KologarnView const& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

bool Engaged(Player* bot) { return ViewOf(bot).engaged; }

bool RidesStoneGrip(Player* bot)
{
    return (bot->HasAura(SPELL_STONE_GRIP_RIDE_10) || bot->HasAura(SPELL_STONE_GRIP_RIDE_25)) && ViewOf(bot).kologarn;
}
}
