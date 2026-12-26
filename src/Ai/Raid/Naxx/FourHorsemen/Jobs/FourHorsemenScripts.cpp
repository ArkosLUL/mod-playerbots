/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenState.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Unit.h"

namespace
{
constexpr uint32 SPELL_HOLY_WRATH = 28883;

class NaxxFourHorsemenHolyWrathScript : public AllSpellScript
{
public:
    NaxxFourHorsemenHolyWrathScript() : AllSpellScript("NaxxFourHorsemenHolyWrathScript") {}

    void OnSpellCast(Spell* /*spell*/, Unit* caster, SpellInfo const* spellInfo, bool /*skipCheck*/) override
    {
        if (!caster || !caster->IsCreature() || !caster->GetInstanceId() || !spellInfo ||
            spellInfo->Id != sSpellMgr->GetSpellIdForDifficulty(SPELL_HOLY_WRATH, caster))
            return;

        NaxxFourHorsemen::NoteHolyWrath(caster->GetInstanceId());
    }
};
}

void AddSC_NaxxFourHorsemenBotScripts() { new NaxxFourHorsemenHolyWrathScript(); }
