/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrLust.h"

#include <algorithm>

#include "SpellAuras.h"
#include "TwinValkyrCommon.h"

namespace ToCTwinValkyr
{
namespace
{
constexpr uint32 LUST_GRACE_MS = 10000;
constexpr int32 LUST_UP_LEFT_MS = 10000;
constexpr uint32 SPELL_BLOODLUST = 2825;
constexpr uint32 SPELL_HEROISM = 32182;
constexpr uint32 SPELL_SATED = 57724;
constexpr uint32 SPELL_EXHAUSTION = 57723;
constexpr std::array<uint32, 2> LUSTS = {SPELL_BLOODLUST, SPELL_HEROISM};

Aura const* SatedAura(Player* member)
{
    Aura const* sated = member->GetAura(SPELL_SATED);
    return sated ? sated : member->GetAura(SPELL_EXHAUSTION);
}

bool LustLasts(Player* member)
{
    return std::ranges::any_of(LUSTS,
                               [member](uint32 spellId)
                               {
                                   Aura const* lust = member->GetAura(spellId);
                                   return lust && lust->GetDuration() >= LUST_UP_LEFT_MS;
                               });
}

bool LustOffCooldown(Player* member)
{
    return member->getClass() == CLASS_SHAMAN &&
           std::ranges::any_of(LUSTS, [member](uint32 spell)
                               { return member->HasSpell(spell) && !member->GetSpellHistory()->HasCooldown(spell); });
}

bool BurstHeld(Player* bot)
{
    TwinPull const& pull = FightOf(bot).pull;
    if (!pull.engaged || bot->HasAura(SPELL_BLOODLUST) || bot->HasAura(SPELL_HEROISM))
        return false;

    uint32 const now = getMSTime();
    Aura const* sated = SatedAura(bot);
    if (sated && static_cast<uint32>(std::max(sated->GetMaxDuration() - sated->GetDuration(), 0)) <=
                     getMSTimeDiff(pull.startMs, now))
        return false;

    if (!pull.lustOpen)
        return true;

    return !sated && getMSTimeDiff(pull.lustOpenMs, now) < LUST_GRACE_MS &&
           std::ranges::any_of(LivingRaiders(bot), &LustOffCooldown);
}
}

bool HoldsBurst(Player* bot)
{
    return Once(ViewOf(bot).burstHeld, [bot] { return BurstHeld(bot); });
}

bool LustAtHand(Player* bot)
{
    std::vector<Player*> const raiders = LivingRaiders(bot);
    auto const lasting = std::ranges::count_if(raiders, &LustLasts);
    auto const unsated = std::ranges::count_if(raiders, [](Player* member) { return !SatedAura(member); });
    bool const castable =
        std::ranges::any_of(raiders, [](Player* member) { return !SatedAura(member) && LustOffCooldown(member); });
    return 2 * lasting > std::ssize(raiders) || (castable && 2 * unsated > std::ssize(raiders));
}
}

RaidBurstWindow ToCTwinValkyrBurstWindow(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    RaidBurstWindow window;
    window.allowLust = ToCTwinValkyr::FightOf(bot).pull.lustOpen;
    window.allowAll = !IsRaidDpsBot(bot) || !ToCTwinValkyr::HoldsBurst(bot);
    return window;
}
