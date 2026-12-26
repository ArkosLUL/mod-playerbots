/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenState.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace
{
constexpr uint32 SPELL_HOLY_WRATH = 28883;

class NaxxFourHorsemenHolyWrathScript : public AllSpellScript
{
public:
    NaxxFourHorsemenHolyWrathScript()
        : AllSpellScript("NaxxFourHorsemenHolyWrathScript", {ALLSPELLHOOK_ON_SPELL_CHECK_CAST})
    {
    }

    void OnSpellCheckCast(Spell* spell, bool /*strict*/, SpellCastResult& /*res*/) override
    {
        WorldObject* caster = spell->GetCaster();
        if (!caster->IsCreature() || !caster->GetInstanceId() ||
            spell->GetSpellInfo()->Id != sSpellMgr->GetSpellIdForDifficulty(SPELL_HOLY_WRATH, caster))
            return;

        NaxxFourHorsemen::NoteHolyWrath(caster->GetInstanceId());
    }
};
}

void AddSC_NaxxFourHorsemenBotScripts() { new NaxxFourHorsemenHolyWrathScript(); }
