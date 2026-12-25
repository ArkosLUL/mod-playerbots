/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperThreatDrop.h"

#include "DeathwhisperBrake.h"
#include "DeathwhisperCommon.h"
#include "DeathwhisperState.h"
#include "DeathwhisperTanks.h"
#include "RaidCombatHelpers.h"

namespace IccDeathwhisper
{
namespace
{
char const* DropSpell(Player* member)
{
    switch (member->getClass())
    {
        case CLASS_WARLOCK:
            return "soulshatter";
        case CLASS_HUNTER:
            return "feign death";
        case CLASS_ROGUE:
            return "vanish";
        default:
            return nullptr;
    }
}
}

bool LdwDropReady(Player* member)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    char const* spell = memberAI ? DropSpell(member) : nullptr;
    return spell && memberAI->CanCastSpell(spell, member);
}

char const* LdwThreatDrop(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = DropSpell(bot) && IsDutyBot(bot) && IsRaidDpsBot(bot) && !IsDominated(bot)
                                ? LiveState(botAI)
                                : nullptr;
    Creature* boss = state && state->tankUp ? LdwBoss(botAI) : nullptr;
    Player* mdTank = nullptr;
    if (!boss || boss->HasAura(SPELL_LDW_MANA_BARRIER) || LdwMisdirectDuty(botAI, mdTank) ||
        LdwRedirectsOntoHerTank(bot, *state))
        return nullptr;

    bool const due = boss->GetVictim() == bot || LdwHerThreatShare(bot, boss) >= LDW_THREAT_CAP;
    return due && LdwDropReady(bot) ? DropSpell(bot) : nullptr;
}
}
