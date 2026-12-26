/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxTanks.h"
#include "NaxxFight.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <algorithm>
#include <tuple>

namespace Naxxramas
{
namespace
{
constexpr uint32 SPELL_TAUNT = 355;
constexpr uint32 SPELL_HAND_OF_RECKONING = 62124;
constexpr uint32 SPELL_DARK_COMMAND = 56222;
constexpr uint32 SPELL_GROWL = 6795;

bool WearsPlate(Player* player)
{
    return player->getClass() == CLASS_WARRIOR || player->getClass() == CLASS_PALADIN ||
           player->getClass() == CLASS_DEATH_KNIGHT;
}
}

uint32 ReadyTaunt(Player* bot, Unit* target)
{
    for (uint32 const spellId : {SPELL_TAUNT, SPELL_HAND_OF_RECKONING, SPELL_DARK_COMMAND, SPELL_GROWL})
        if (bot->HasSpell(spellId) &&
            bot->IsWithinCombatRange(target, sSpellMgr->AssertSpellInfo(spellId)->GetMaxRange(false, bot)) &&
            AiOf(bot)->CanCastSpell(spellId, target))
            return spellId;

    return 0;
}

uint32 SpellCooldownMs(uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->AssertSpellInfo(spellId);
    return std::max(info->RecoveryTime, info->CategoryRecoveryTime);
}

Player* StandInTank(std::vector<Player*> const& group)
{
    return Lowest(group,
                  [](Player* member)
                  {
                      return IsDutyBot(member) && WearsPlate(member) && !PlayerbotAI::IsTank(member) &&
                             !PlayerbotAI::IsHeal(member);
                  },
                  [](Player* member)
                  { return std::make_tuple(member->getClass() == CLASS_WARRIOR, -int64(member->GetMaxHealth())); });
}
}
