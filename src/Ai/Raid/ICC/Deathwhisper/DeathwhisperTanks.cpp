/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperTanks.h"

#include "DeathwhisperCommon.h"
#include "DeathwhisperTargets.h"
#include "SpellAuras.h"

namespace IccDeathwhisper
{
namespace
{
uint8 TouchStacks(Unit* unit)
{
    Aura const* touch = unit->GetAura(SPELL_TOUCH_OF_INSIGNIFICANCE);
    return touch ? touch->GetStackAmount() : 0;
}
}

Unit* LdwLooseAddToTaunt(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsTankPlayer(bot))
        return nullptr;

    Unit* pick = LdwTarget(botAI);
    if (!pick || pick->GetEntry() == NPC_LADY_DEATHWHISPER || pick->GetVictim() == bot || HeldByTank(pick))
        return nullptr;

    return bot->GetExactDist2d(pick) <= LDW_TAUNT_RANGE && EncounterHelpers::ClassTauntReady(botAI) ? pick : nullptr;
}

bool LdwSwapTaunt(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    if (!boss || IsHeroic(bot) || boss->HasAura(SPELL_LDW_MANA_BARRIER) || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return false;

    Unit* victim = boss->GetVictim();
    if (!victim || victim == bot)
        return false;

    bool const victimIsTank = victim->IsPlayer() && IsTankPlayer(victim->ToPlayer());
    if (victimIsTank && TouchStacks(victim) < LDW_SWAP_STACKS)
        return false;

    auto canTake = [boss, victimIsTank](Player* tank)
    {
        PlayerbotAI* tankAI = GET_PLAYERBOT_AI(tank);
        return tankAI && (!victimIsTank || !TouchStacks(tank)) && tank->GetExactDist2d(boss) <= LDW_TAUNT_RANGE &&
               EncounterHelpers::ClassTauntReady(tankAI);
    };

    if (!canTake(bot))
        return false;

    for (Player* tank : BotTanks(bot))
        if (tank != bot && tank != victim && tank->GetGUID() < bot->GetGUID() && canTake(tank))
            return false;

    return true;
}

Player* LdwRedirectTank(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    if (!boss || boss->HasAura(SPELL_LDW_MANA_BARRIER))
        return nullptr;

    Unit* victim = boss->GetVictim();
    if (victim && victim != bot && victim->IsPlayer() && IsTankPlayer(victim->ToPlayer()))
        return victim->ToPlayer();

    Player* mainTank = EncounterHelpers::GetGroupMainTank(bot);
    return mainTank != bot ? mainTank : nullptr;
}
}
