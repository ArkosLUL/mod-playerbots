/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BurstCooldowns.h"
#include "PutricideCommon.h"
#include "PutricideState.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Unit.h"

using namespace IccPutricide;

namespace
{
class IccPutricideSpitScript : public AllSpellScript
{
public:
    IccPutricideSpitScript() : AllSpellScript("IccPutricideSpitScript") {}

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* spellInfo, bool /*skipCheck*/) override
    {
        if (!caster || (caster->GetEntry() != NPC_PP_ABOMINATION_10 && caster->GetEntry() != NPC_PP_ABOMINATION_25) ||
            !caster->GetInstanceId() || !spellInfo ||
            spellInfo->Id != sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_REGURGITATED_OOZE, caster))
            return;

        Unit* target = spell->m_targets.GetUnitTarget();
        if (target && target->GetEntry() == NPC_PP_GAS_CLOUD)
            NotePpSpit(caster, target, spellInfo);
    }
};
}

void AddSC_IccPutricideBotScripts()
{
    new IccPutricideSpitScript();
    AllowBurstOnAdds({NPC_PP_VOLATILE_OOZE, NPC_PP_GAS_CLOUD});
}
