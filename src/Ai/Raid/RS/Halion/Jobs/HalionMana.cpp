/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionMana.h"
#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace RsHalion
{
namespace
{
constexpr uint32 SPELL_INNERVATE = 29166;
constexpr float INNERVATE_MANA_PCT = 50.0f;

bool TakesInnervate(Player* member)
{
    return IsHealer(member) && member->GetMaxPower(POWER_MANA) && !member->HasAura(SPELL_INNERVATE) &&
           member->GetPowerPct(POWER_MANA) < INNERVATE_MANA_PCT;
}
}

bool IsHalionInnervateOwned(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return state && state->stage == HalionStage::Both && bot->getClass() == CLASS_DRUID && IsDutyBot(bot) &&
           IsHealer(bot) && IsBigHeroic(bot);
}

Player* GetHalionInnervateTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsHalionInnervateOwned(botAI) || !bot->HasSpell(SPELL_INNERVATE) ||
        bot->GetSpellHistory()->HasCooldown(SPELL_INNERVATE))
        return nullptr;

    SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_INNERVATE);
    if (!info)
        return nullptr;

    float const range = info->GetMaxRange(true, bot);
    Player* driest = nullptr;
    for (Player* member : LivingIn(MembersOf(bot), RealmOf(bot)))
        if (TakesInnervate(member) && bot->IsWithinDistInMap(member, range) && bot->IsWithinLOSInMap(member) &&
            (!driest || member->GetPowerPct(POWER_MANA) < driest->GetPowerPct(POWER_MANA)))
            driest = member;

    return driest && botAI->CanCastSpell(SPELL_INNERVATE, driest) ? driest : nullptr;
}
}
