/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingCooldowns.h"

#include <algorithm>
#include <string_view>

#include "Creature.h"
#include "Item.h"
#include "ItemTemplate.h"
#include "LichKingClock.h"
#include "LichKingCommon.h"
#include "LichKingDefile.h"
#include "LichKingState.h"
#include "LichKingValkyrs.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccLichKing
{
namespace
{
constexpr std::string_view KILLING_SPREE = "killing spree";
constexpr int32 HELD_FROM_MS = 120000;
constexpr int32 HELD_TO_MS = 180000;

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
            return {"cold blood", "blade flurry", "adrenaline rush", KILLING_SPREE.data()};
        case CLASS_DEATH_KNIGHT:
            return {"summon gargoyle"};
        case CLASS_SHAMAN:
            return {"elemental mastery", "feral spirit"};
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

bool Misses(int32 baseMs, int32 cooldownMs, LkCooldownWait const& wait)
{
    if (baseMs < HELD_FROM_MS || cooldownMs > HELD_TO_MS || cooldownMs <= static_cast<int32>(wait.inMs))
        return false;

    uint32 const everyMs = static_cast<uint32>(cooldownMs);
    return !wait.berserkMs ||
           (wait.berserkMs > wait.inMs && wait.berserkMs / everyMs == (wait.berserkMs - wait.inMs) / everyMs);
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
    return cooldown == KILLING_SPREE && (IsLkTargetOffFloor(botAI) || IsLkFloorGone(botAI) || IsLkSpreeHeld(botAI));
}

LkCooldownWait LkCooldownsWait(PlayerbotAI* botAI)
{
    LkCooldownWait wait;
    Creature* boss = nullptr;
    LkState const* st = LiveStateOf(botAI, &boss);
    if (!st)
        return wait;

    uint32 const now = getMSTime();
    if (st->phase == IccLichKingPhaseId::Winter1)
        wait.inMs = boss->HealthAbovePct(PUSH_PCT) ? FirstCarryInMs(*st, now) : 0;
    else if (st->lustAtMs && static_cast<int32>(st->lustAtMs - now) > 0)
    {
        wait.inMs = st->lustAtMs - now;
        wait.berserkMs = st->pullMs + BERSERK_MS - now;
    }

    return wait;
}

bool MissesLkWait(Player* bot, uint32 spellId, LkCooldownWait const& wait)
{
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && !bot->GetSpellHistory()->HasCooldown(spellId) &&
           Misses(static_cast<int32>(std::max(info->RecoveryTime, info->CategoryRecoveryTime)),
                  EncounterHelpers::SpellCooldownMs(bot, spellId), wait);
}

bool TrinketMissesLkWait(Player* bot, LkCooldownWait const& wait)
{
    for (uint8 const slot : {EQUIPMENT_SLOT_TRINKET1, EQUIPMENT_SLOT_TRINKET2})
    {
        Item* trinket = bot->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
        if (!trinket)
            continue;

        for (_Spell const& use : trinket->GetTemplate()->Spells)
        {
            SpellInfo const* info = use.SpellId > 0 && use.SpellTrigger == ITEM_SPELLTRIGGER_ON_USE
                                        ? sSpellMgr->GetSpellInfo(use.SpellId)
                                        : nullptr;
            if (!info || bot->GetSpellHistory()->HasCooldown(info, trinket->GetEntry()))
                continue;

            int32 cooldownMs = 0;
            SpellHistory::GetCooldownDurations(info, trinket->GetEntry(), &cooldownMs, nullptr, nullptr);
            if (Misses(cooldownMs, cooldownMs, wait))
                return true;
        }
    }

    return false;
}
}
