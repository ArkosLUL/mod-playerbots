/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenMana.h"

#include "BloodQueenState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace IccBloodQueen
{
namespace
{
constexpr uint32 SPELL_INNERVATE = 29166;
constexpr float INNERVATE_MANA_PCT = 60.0f;

bool TakesInnervate(Player* member)
{
    return member->IsAlive() && IcecrownHelpers::IsHealer(member) && member->GetMaxPower(POWER_MANA) && !IsMindControlled(member) &&
           !member->HasAura(SPELL_INNERVATE) && member->GetPowerPct(POWER_MANA) < INNERVATE_MANA_PCT;
}
}

Player* GetBqlInnervateTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_DRUID || !IsDutyBot(bot) || IsTankPlayer(bot) || OnSideDuty(bot) ||
        IsMindControlled(bot) || !bot->HasSpell(SPELL_INNERVATE) ||
        bot->GetSpellHistory()->HasCooldown(SPELL_INNERVATE) || !LiveState(botAI))
        return nullptr;

    SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_INNERVATE);
    if (!info)
        return nullptr;

    float const range = info->GetMaxRange(true, bot);
    Player* driest = nullptr;
    for (Player* member : MembersOnMap(bot))
    {
        if (!TakesInnervate(member) || !bot->IsWithinDistInMap(member, range) || !bot->IsWithinLOSInMap(member))
            continue;

        if (!driest || member->GetPowerPct(POWER_MANA) < driest->GetPowerPct(POWER_MANA))
            driest = member;
    }

    return driest && botAI->CanCastSpell(SPELL_INNERVATE, driest) ? driest : nullptr;
}
}
