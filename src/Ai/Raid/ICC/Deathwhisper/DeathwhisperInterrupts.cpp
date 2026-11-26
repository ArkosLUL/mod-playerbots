/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperInterrupts.h"

#include "DeathwhisperCommon.h"
#include "RaidObs.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace IccDeathwhisper
{
namespace
{
constexpr float LDW_MELEE_INTERRUPT_RANGE = 5.0f;

bool CastingFrostbolt(Unit* boss)
{
    return boss->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_FROSTBOLT, boss)) != nullptr;
}
}

char const* LdwReadyInterrupt(Player* bot, Unit* boss)
{
    PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
    if (!botAI || bot->HasUnitState(UNIT_STATE_CASTING))
        return nullptr;

    static char const* const interrupts[] = {"kick",        "pummel",       "shield bash",
                                             "mind freeze", "counterspell", "wind shear"};

    for (char const* interrupt : interrupts)
    {
        uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", interrupt)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || !CanPayFor(bot, info) || info->CheckShapeshift(bot->GetShapeshiftForm()) != SPELL_CAST_OK)
            continue;

        float const range = bot->GetSpellMaxRangeForTarget(boss, info);
        bool const inReach =
            range <= LDW_MELEE_INTERRUPT_RANGE ? bot->IsWithinMeleeRange(boss) : bot->IsWithinCombatRange(boss, range);
        if (inReach && botAI->CanCastSpell(spellId, boss))
            return interrupt;
    }

    return nullptr;
}

bool LdwIsFrostboltInterrupter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    if (!boss)
        return false;

    bool interrupter = IsDutyBot(bot) && CastingFrostbolt(boss) && LdwReadyInterrupt(bot, boss);
    if (interrupter)
    {
        for (Player* member : MembersOnMap(bot))
        {
            if (member->GetGUID() < bot->GetGUID() && IsDutyBot(member) && LdwReadyInterrupt(member, boss))
            {
                interrupter = false;
                break;
            }
        }
    }

    RaidObs::NoteDerived(bot, "ldw.interrupter", interrupter ? "1" : "0");
    return interrupter;
}
}
