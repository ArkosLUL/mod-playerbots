/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JaraxxusCasts.h"

#include <algorithm>

#include "AiObjectContext.h"
#include "ObjectAccessor.h"
#include "PlayerbotAIConfig.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace ToCJaraxxus
{
namespace
{
constexpr float MELEE_INTERRUPT_RANGE = 5.0f;

bool InRangeFor(Player* bot, Unit* boss, SpellInfo const* info)
{
    float const range = bot->GetSpellMaxRangeForTarget(boss, info);
    return range <= MELEE_INTERRUPT_RANGE ? bot->IsWithinMeleeRange(boss) : bot->IsWithinCombatRange(boss, range);
}

char const* ReadyInterrupt(Player* bot, Unit* boss)
{
    PlayerbotAI* botAI = AiOf(bot);
    if (!botAI || bot->HasUnitState(UNIT_STATE_CASTING))
        return nullptr;

    for (char const* interrupt : {"kick", "pummel", "shield bash", "mind freeze", "counterspell", "wind shear"})
    {
        uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", interrupt)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (info && ToCCanPayFor(bot, info) && InRangeFor(bot, boss, info) && botAI->CanCastSpell(spellId, boss))
            return interrupt;
    }

    return nullptr;
}

bool IsCastingFelFireball(Unit* boss)
{
    Spell* spell = boss->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    return spell && spell->GetSpellInfo()->Id == sSpellMgr->GetSpellIdForDifficulty(SPELL_FEL_FIREBALL, boss);
}

bool RemovesWithoutHealing(Player* player)
{
    uint8 const playerClass = player->getClass();
    return playerClass == CLASS_MAGE ||
           ((playerClass == CLASS_PRIEST || playerClass == CLASS_SHAMAN) && !PlayerbotAI::IsHeal(player));
}
}

bool InterruptsFelFireball(Player* bot)
{
    Unit* boss = JaraxxusOf(bot);
    if (!boss)
        return false;

    auto const readyBefore = [&](Player* member)
    { return member->GetGUID() < bot->GetGUID() && ReadyInterrupt(member, boss); };
    bool const mine = IsCastingFelFireball(boss) && ReadyInterrupt(bot, boss) &&
                      std::ranges::none_of(ToCFighters(bot), readyBefore);
    NoteDerived(bot, "jaraxxus.interrupter", mine ? "1" : "0");
    return mine;
}

bool InterruptFelFireball(Player* bot)
{
    Unit* boss = JaraxxusOf(bot);
    char const* interrupt = boss ? ReadyInterrupt(bot, boss) : nullptr;
    return interrupt && AiOf(bot)->CastSpell(interrupt, boss);
}

uint32 NetherPowerStacks(Player* bot)
{
    Unit* boss = JaraxxusOf(bot);
    for (uint32 spellId : {SPELL_NETHER_POWER_10N, SPELL_NETHER_POWER_25N, SPELL_NETHER_POWER_10H, SPELL_NETHER_POWER_25H})
        if (Aura* power = boss ? boss->GetAura(spellId) : nullptr)
            return power->GetStackAmount();

    return 0;
}

bool RemovesNetherPower(Player* bot)
{
    if (!NetherPowerStacks(bot))
        return false;

    if (bot->getClass() != CLASS_PRIEST && bot->getClass() != CLASS_SHAMAN)
        return RemovesWithoutHealing(bot);

    return RemovesWithoutHealing(bot) ||
           (std::ranges::none_of(ToCFighters(bot), &RemovesWithoutHealing) && !IncinerateTarget(bot));
}

bool RemoveNetherPower(Player* bot)
{
    if (!NetherPowerStacks(bot))
        return false;

    for (char const* dispel : {"spellsteal", "purge", "dispel magic"})
        if (AiOf(bot)->CanCastSpell(dispel, JaraxxusOf(bot)))
            return AiOf(bot)->CastSpell(dispel, JaraxxusOf(bot));

    return false;
}

uint32 AbsorbLeft(Unit* target)
{
    Aura* incinerate = ToCAura(target, SPELL_INCINERATE_FLESH);
    AuraEffect* absorb = incinerate ? incinerate->GetEffect(EFFECT_0) : nullptr;
    return absorb && absorb->GetAuraType() == SPELL_AURA_SCHOOL_HEAL_ABSORB
               ? static_cast<uint32>(std::max(absorb->GetAmount(), 0))
               : 0;
}

Player* IncinerateTarget(Player* bot)
{
    thread_local ToCGroupMemo<ObjectGuid> memo;
    ObjectGuid const guid = memo.Get(
        bot,
        [bot](ObjectGuid& lowest)
        {
            if (Player* target = Lowest(
                    ToCFighters(bot), [](Player* member) { return ToCAura(member, SPELL_INCINERATE_FLESH) != nullptr; },
                    [](Player* member) { return member->GetGUID(); }))
                lowest = target->GetGUID();
        });

    return guid ? ObjectAccessor::GetPlayer(*bot, guid) : nullptr;
}

bool CanHealIncinerate(Player* bot)
{
    Player* target = PlayerbotAI::IsHeal(bot) ? IncinerateTarget(bot) : nullptr;
    return target && bot->GetDistance(target) <= sPlayerbotAIConfig.HealDistance && bot->IsWithinLOSInMap(target);
}

bool HealIncinerate(Player* bot)
{
    Player* target = IncinerateTarget(bot);
    bool const kissed = IsKissed(bot);
    return target && CastRaidThroughputHeal(AiOf(bot), target, [&](std::string const& heal)
                                            { return kissed && HasCastTime(bot, heal); });
}
}
