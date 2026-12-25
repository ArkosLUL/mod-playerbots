/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperCommon.h"
#include "DeathwhisperState.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Unit.h"

using namespace IccDeathwhisper;

namespace
{
class IccDeathwhisperCastScript : public AllSpellScript
{
public:
    IccDeathwhisperCastScript() : AllSpellScript("IccDeathwhisperCastScript", {ALLSPELLHOOK_ON_PREPARE}) {}

    void OnSpellPrepare(Spell* spell, Unit* caster, SpellInfo const* spellInfo) override
    {
        if (!spell || !caster || !spellInfo || caster->GetMapId() != ICC_MAP_ID || !caster->GetInstanceId())
            return;

        if (Creature* add = caster->ToCreature())
        {
            uint32 const entry = add->GetEntry();
            if ((entry == NPC_LDW_CULT_FANATIC || entry == NPC_LDW_DEFORMED_FANATIC ||
                 entry == NPC_LDW_REANIMATED_FANATIC) &&
                spellInfo->Id == sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_SHADOW_CLEAVE, caster))
                LdwNoteShadowCleave(add);
            return;
        }

        Player* player = caster->ToPlayer();
        Unit* tank = player && (spellInfo->Id == SPELL_LDW_MISDIRECTION || spellInfo->Id == SPELL_LDW_TRICKS_OF_THE_TRADE)
                         ? spell->m_targets.GetUnitTarget()
                         : nullptr;
        if (tank)
            LdwNoteRedirect(player, tank);
    }
};
}

void AddSC_IccDeathwhisperBotScripts() { new IccDeathwhisperCastScript(); }
