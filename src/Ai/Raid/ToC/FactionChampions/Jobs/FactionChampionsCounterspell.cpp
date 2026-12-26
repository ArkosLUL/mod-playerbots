/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsCounterspell.h"

#include <optional>

#include "FactionChampionsTargets.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr float COUNTERSPELL_RANGE = 30.0f;

std::optional<int32> StoppableHealMs(Unit* champion)
{
    for (CurrentSpellTypes type : {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL})
    {
        Spell* spell = champion->GetCurrentSpell(type);
        if (!spell)
            continue;

        SpellInfo const* info = spell->GetSpellInfo();
        bool const channelled = type == CURRENT_CHANNELED_SPELL;
        bool const casting = spell->getState() == SPELL_STATE_CASTING ||
                             (spell->getState() == SPELL_STATE_PREPARING && spell->GetCastTime() > 0);
        bool const interruptible = channelled ? (info->ChannelInterruptFlags & CHANNEL_INTERRUPT_FLAG_INTERRUPT)
                                              : (info->InterruptFlags & SPELL_INTERRUPT_FLAG_INTERRUPT);
        if (info->IsPositive() && casting && interruptible && info->PreventionType == SPELL_PREVENTION_TYPE_SILENCE)
            return channelled ? 0 : spell->GetCastTimeRemaining();
    }

    return std::nullopt;
}

bool CounterspellReady(Player* mage, Unit* target)
{
    return mage->HasSpell(SPELL_COUNTERSPELL) && !mage->GetSpellHistory()->HasCooldown(SPELL_COUNTERSPELL) &&
           !mage->IsNonMeleeSpellCast(false) && InControl(mage) &&
           mage->IsWithinDistInMap(target, COUNTERSPELL_RANGE) &&
           !target->IsImmunedToSpell(sSpellMgr->GetSpellInfo(SPELL_COUNTERSPELL));
}

ObjectGuid CounterspellMage(Player* bot, Unit* target)
{
    if (!bot->GetGroup())
        return CounterspellReady(bot, target) ? bot->GetGUID() : ObjectGuid::Empty;

    thread_local ToCGroupMemo<ObjectGuid> counterspellMage;
    return counterspellMage.Get(
        bot,
        [bot, target](ObjectGuid& chosen)
        {
            Player* mage = Lowest(
                LivingRaiders(bot),
                [target](Player* member)
                { return member->getClass() == CLASS_MAGE && AiOf(member) && CounterspellReady(member, target); },
                [](Player* member) { return member->GetGUID(); });
            if (mage)
                chosen = mage->GetGUID();
        },
        target->GetGUID());
}

Unit* HealToCounter(Player* bot, bool nearlyCast)
{
    Unit* killTarget = bot->getClass() == CLASS_MAGE ? KillTarget(bot) : nullptr;
    std::optional<int32> const leftMs = killTarget ? StoppableHealMs(killTarget) : std::nullopt;
    bool const mine = leftMs && (*leftMs <= LATE_INTERRUPT_MS) == nearlyCast &&
                      CounterspellMage(bot, killTarget) == bot->GetGUID();
    return mine ? killTarget : nullptr;
}
}

SpellAt<char const*> CounterspellOrder(Player* bot) { return {HealToCounter(bot, true), "counterspell"}; }

bool CounterspellHold(Player* bot) { return HealToCounter(bot, false); }
}
