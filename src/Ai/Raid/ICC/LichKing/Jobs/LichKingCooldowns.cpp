/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingCooldowns.h"

#include <string_view>

#include "Creature.h"
#include "LichKingCommon.h"
#include "LichKingState.h"
#include "LichKingValkyrs.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"

namespace IccLichKing
{
namespace
{
constexpr std::string_view KILLING_SPREE = "killing spree";

std::vector<char const*> ClassCooldowns(uint8 cls)
{
    switch (cls)
    {
        case CLASS_WARRIOR:
            return {"death wish", "recklessness"};
        case CLASS_PALADIN:
            return {"avenging wrath"};
        case CLASS_HUNTER:
            return {"rapid fire", "bestial wrath"};
        case CLASS_ROGUE:
            return {"blade flurry", "adrenaline rush", KILLING_SPREE.data()};
        case CLASS_DEATH_KNIGHT:
            return {"summon gargoyle"};
        case CLASS_SHAMAN:
            return {"elemental mastery"};
        case CLASS_MAGE:
            // Presence of Mind first, it can't be cast while Arcane Power is up
            return {"presence of mind", "arcane power", "icy veins", "combustion", "mirror image"};
        case CLASS_WARLOCK:
            return {"metamorphosis"};
        case CLASS_DRUID:
            return {"force of nature", "berserk"};
        default:
            return {};
    }
}

std::vector<std::vector<char const*>> BuildCooldowns()
{
    std::vector<std::vector<char const*>> table;
    for (uint8 cls = CLASS_NONE; cls < MAX_CLASSES; ++cls)
    {
        std::vector<char const*> names = ClassCooldowns(cls);
        names.insert(names.end(), {"berserking", "blood fury", "use trinket", "use tinker"});
        table.push_back(names);
    }

    return table;
}
}

bool IsLkValkyrBurstOpen(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LateState const* st = bot->IsAlive() ? LiveLateStateOf(botAI) : nullptr;
    Creature* valkyr = st ? FocusFor(*st, bot) : nullptr;
    if (!valkyr || botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get() != valkyr)
        return false;

    return PlayerbotAI::IsRanged(bot) ? bot->IsWithinCombatRange(valkyr, botAI->GetRange("spell"))
                                      : bot->IsWithinMeleeRange(valkyr);
}

std::vector<char const*> const& LkValkyrCooldowns(Player* bot)
{
    static std::vector<std::vector<char const*>> const table = BuildCooldowns();
    return table[bot->getClass()];
}

bool IsLkValkyrCooldownHeld(PlayerbotAI* botAI, char const* cooldown)
{
    return cooldown == KILLING_SPREE && (IsLkTargetOffFloor(botAI) || IsLkFloorGone(botAI));
}
}
