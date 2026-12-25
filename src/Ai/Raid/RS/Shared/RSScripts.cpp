/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSScripts.h"

#include "Creature.h"
#include "Halion.h"
#include "RSEncounterGate.h"
#include "RaidObs.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"

namespace
{
class RsCreatureUpdateScript : public AllCreatureScript
{
public:
    RsCreatureUpdateScript() : AllCreatureScript("RsCreatureUpdateScript") {}

    void OnAllCreatureUpdate(Creature* creature, uint32 /*diff*/) override
    {
        if (!creature || creature->GetMapId() != MAP_THE_RUBY_SANCTUM)
            return;

        RsHalion::OnHalionCreatureUpdate(creature);
    }
};

class RsHalionCastScript : public AllSpellScript
{
public:
    RsHalionCastScript() : AllSpellScript("RsHalionCastScript", {ALLSPELLHOOK_ON_CAST}) {}

    void OnSpellCast(Spell* /*spell*/, Unit* caster, SpellInfo const* spellInfo, bool /*skipCheck*/) override
    {
        if (!caster || !spellInfo || caster->GetMapId() != MAP_THE_RUBY_SANCTUM || !caster->ToCreature())
            return;

        RsHalion::OnHalionCast(caster->ToCreature(), spellInfo->Id);
    }
};
}

void AddSC_RubySanctumBotScripts()
{
    RaidObs::NameBossStates(MAP_THE_RUBY_SANCTUM, {
        {RS_BOSS_BALTHARUS_THE_WARBORN, "baltharus-the-warborn"},
        {RS_BOSS_GENERAL_ZARITHRIAN, "general-zarithrian"},
        {RS_BOSS_SAVIANA_RAGEFIRE, "saviana-ragefire"},
        {RS_BOSS_HALION, "halion"},
    });

    new RsCreatureUpdateScript();
    new RsHalionCastScript();
}
