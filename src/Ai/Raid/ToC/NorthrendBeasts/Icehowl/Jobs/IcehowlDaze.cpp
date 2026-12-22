/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IcehowlDaze.h"

#include <initializer_list>

#include "NorthrendBeastsState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "Unit.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr uint32 SPELL_LUST_EXHAUSTION = 57723;
constexpr uint32 SPELL_LUST_SATED = 57724;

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
            return {"blade flurry", "adrenaline rush", "killing spree"};
        case CLASS_PRIEST:
            return {"shadowfiend"};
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

char const* GetIcehowlDazeLust(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || bot->getClass() != CLASS_SHAMAN || !bot->IsAlive() || bot->HasAura(SPELL_LUST_SATED) ||
        bot->HasAura(SPELL_LUST_EXHAUSTION) || !IsIcehowlStaggered(GetEngagedBeast(botAI, NorthrendBeast::Icehowl)))
        return nullptr;

    for (char const* lust : {"heroism", "bloodlust"})
        if (botAI->CanCastSpell(lust, bot))
            return lust;

    return nullptr;
}

bool IcehowlDazeBurstOpen(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsAlive() || !IsRaidDpsBot(bot))
        return false;

    Unit* icehowl = GetEngagedBeast(botAI, NorthrendBeast::Icehowl);
    if (!IsIcehowlStaggered(icehowl) ||
        botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get() != icehowl)
        return false;

    return PlayerbotAI::IsRanged(bot) ? bot->IsWithinCombatRange(icehowl, botAI->GetRange("spell"))
                                      : bot->IsWithinMeleeRange(icehowl);
}

std::vector<char const*> const& IcehowlDazeCooldowns(Player* bot)
{
    static std::vector<std::vector<char const*>> const table = BuildCooldowns();
    return table[bot->getClass()];
}
}
