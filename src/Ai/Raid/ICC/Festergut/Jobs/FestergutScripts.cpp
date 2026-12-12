/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutCommon.h"
#include "FestergutState.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Unit.h"

using namespace IccFestergut;

namespace
{
class IccFestergutVileGasScript : public AllSpellScript
{
public:
    IccFestergutVileGasScript() : AllSpellScript("IccFestergutVileGasScript") {}

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* spellInfo, bool /*skipCheck*/) override
    {
        if (!caster || caster->GetEntry() != NPC_FG_FESTERGUT || !caster->GetInstanceId() || !spellInfo ||
            spellInfo->Id != sSpellMgr->GetSpellIdForDifficulty(SPELL_FG_VILE_GAS, caster))
            return;

        Unit* target = spell->m_targets.GetUnitTarget();
        if (target && target->IsPlayer())
            NoteFgVileGasCast(caster->GetInstanceId(), target);
    }
};
}

void AddSC_IccFestergutBotScripts() { new IccFestergutVileGasScript(); }
