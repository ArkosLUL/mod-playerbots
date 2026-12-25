/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GluthMultipliers.h"

#include "ChooseTargetActions.h"
#include "GenericSpellActions.h"
#include "GluthSpellIds.h"
#include "MovementActions.h"
#include "NaxxSpellIds.h"
#include "PetsAction.h"
#include "Playerbots.h"
#include "RaidEncounter.h"
#include "SpellAuras.h"

float GluthGenericMultiplier::GetValue(Action* action)
{
    if (!helper.UpdateBossAI())
    {
        return 1.0f;
    }
    if ((dynamic_cast<DpsAssistAction*>(action) || dynamic_cast<TankAssistAction*>(action) ||
         dynamic_cast<FleeAction*>(action) || dynamic_cast<CastDebuffSpellOnAttackerAction*>(action)))
    {
        return 0.0f;
    }

    if (PlayerbotAI::IsMainTank(bot))
    {
        Aura* aura = NaxxSpellIds::GetAnyAura(bot, {NaxxSpellIds::MortalWound10, NaxxSpellIds::MortalWound25});
        if (!aura)
        {
            // Fallback to name for custom spell data.
            aura = botAI->GetAura("mortal wound", bot, false, true);
        }
        if (aura && aura->GetStackAmount() >= 5 && (ClassifyAction(action) & RaidEncounterRules::Family::Taunt))
        {
            return 0.0f;
        }
    }
    if (dynamic_cast<PetAttackAction*>(action))
    {
        Unit* target = AI_VALUE(Unit*, "current target");
        if (helper.IsZombieChow(target))
        {
            return 0.0f;
        }
    }
    return 1.0f;
}
