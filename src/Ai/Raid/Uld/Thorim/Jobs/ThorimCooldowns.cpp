/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThorimCooldowns.h"

#include "AiObjectContext.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "SharedDefines.h"
#include "ThorimBalcony.h"
#include "ThorimColossus.h"
#include "ThorimCommon.h"
#include "ThorimSquads.h"
#include "Trigger.h"
#include "Unit.h"

namespace UldThorim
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

bool HeldByThorimRules(PlayerbotAI* botAI, Player* bot, Unit* giant)
{
    return ThorimBalconyHeld(botAI, bot) ||
           (giant == GetThorimRunicColossus(botAI) && ThorimBarrierBailLatched(botAI, bot)) ||
           (ThorimRunicSmashArmed(botAI, bot) && IsThorimRunicSmashDodgeDue(botAI, bot));
}
}

char const* GetThorimGiantCooldown(PlayerbotAI* botAI, Player* bot)
{
    char const* name = ClassCooldown(bot);
    if (!name || !bot->IsAlive() || !IsRaidDpsBot(bot))
        return nullptr;

    AiObjectContext* context = botAI->GetAiObjectContext();
    Unit* giant = AI_VALUE(Unit*, "current target");
    if (!giant || !giant->IsAlive() || !giant->IsInCombat() ||
        (giant != GetThorimRunicColossus(botAI) && giant != GetThorimAncientRuneGiant(botAI)))
        return nullptr;

    uint32 const spellId = AI_VALUE2(uint32, "spell id", name);
    if (!spellId || bot->GetSpellHistory()->HasCooldown(spellId))
        return nullptr;

    bool const inRange = PlayerbotAI::IsRanged(bot) ? bot->IsWithinCombatRange(giant, botAI->GetRange("spell"))
                                                    : bot->IsWithinMeleeRange(giant);
    if (!inRange || !ThorimGauntletSquadOnClock(botAI, bot) || !PastThorimPortcullis(bot) ||
        HeldByThorimRules(botAI, bot, giant) || !RotationWantsCooldown(botAI, bot))
        return nullptr;

    return name;
}
}
