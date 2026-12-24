/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AuriayaCooldowns.h"

#include "AiObjectContext.h"
#include "AuriayaTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "SharedDefines.h"
#include "Trigger.h"
#include "Unit.h"

namespace UldAuriaya
{
namespace
{
char const* ClassCooldown(Player* bot)
{
    switch (bot->getClass())
    {
        case CLASS_WARRIOR:
            return "bladestorm";
        case CLASS_DRUID:
            return "starfall";
        case CLASS_ROGUE:
            return "cold blood";
        case CLASS_HUNTER:
            return "kill command";
        case CLASS_SHAMAN:
            return "feral spirit";
        case CLASS_DEATH_KNIGHT:
            return "empower rune weapon";
        default:
            return nullptr;
    }
}

bool TriggerActive(PlayerbotAI* botAI, char const* name)
{
    Trigger* trigger = botAI->GetAiObjectContext()->GetTrigger(name);
    return trigger && trigger->IsActive();
}

bool RotationWantsCooldown(PlayerbotAI* botAI, Player* bot)
{
    switch (bot->getClass())
    {
        case CLASS_DRUID:
            return bot->GetShapeshiftForm() == FORM_MOONKIN && botAI->HasStrategy("aoe", BOT_STATE_COMBAT);
        case CLASS_ROGUE:
            return TriggerActive(botAI, "envenom");
        case CLASS_DEATH_KNIGHT:
            return TriggerActive(botAI, "no rune");
        default:
            return true;
    }
}
}

char const* GetAuriayaSentryCooldown(PlayerbotAI* botAI, Player* bot)
{
    char const* name = ClassCooldown(bot);
    if (!name || !bot->IsAlive() || !IsRaidDpsBot(bot))
        return nullptr;

    AiObjectContext* context = botAI->GetAiObjectContext();
    Unit* sentry = AI_VALUE(Unit*, "current target");
    if (!sentry || sentry->GetEntry() != NPC_AURIAYA_SANCTUM_SENTRY || !sentry->IsAlive() || !sentry->IsInCombat())
        return nullptr;

    uint32 const spellId = AI_VALUE2(uint32, "spell id", name);
    if (!spellId || bot->GetSpellHistory()->HasCooldown(spellId))
        return nullptr;

    bool const inRange = PlayerbotAI::IsRanged(bot) ? bot->IsWithinCombatRange(sentry, botAI->GetRange("spell"))
                                                    : bot->IsWithinMeleeRange(sentry);
    if (!inRange || !IsAuriayaSetDpsPriorityDue(botAI, bot) || !RotationWantsCooldown(botAI, bot))
        return nullptr;

    return name;
}
}
