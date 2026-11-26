/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FreyaTremor.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "Unit.h"

using namespace EncounterHelpers;

namespace UldFreya
{
bool IsFreyaGroundTremorCasting(Unit* boss)
{
    if (!boss || !boss->HasUnitState(UNIT_STATE_CASTING))
        return false;

    Spell* spell = boss->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (!spell)
        return false;

    return spell->m_spellInfo->Id == SPELL_FREYA_GROUND_TREMOR_10 ||
           spell->m_spellInfo->Id == SPELL_FREYA_GROUND_TREMOR_25;
}

bool IsFreyaGroundTremorHoldDue(PlayerbotAI* botAI, Player* bot)
{
    if (!IsFreyaGroundTremorCasting(GetFreyaBossByEntry(botAI)))
        return false;

    return bot->HasUnitState(UNIT_STATE_CASTING) && !IsFreyaArmyChanneling(bot);
}
}
