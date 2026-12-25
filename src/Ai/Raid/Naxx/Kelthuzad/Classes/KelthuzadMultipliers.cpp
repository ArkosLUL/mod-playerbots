/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadMultipliers.h"

#include <string>

#include "ChooseTargetActions.h"
#include "DKActions.h"
#include "GenericSpellActions.h"
#include "HunterActions.h"
#include "KelthuzadActions.h"
#include "KelthuzadSpellIds.h"
#include "MageActions.h"
#include "MovementActions.h"
#include "PetsAction.h"
#include "Playerbots.h"
#include "PriestActions.h"
#include "RogueActions.h"
#include "ShamanActions.h"

float KelthuzadGenericMultiplier::GetValue(Action* action)
{
    if (!helper.UpdateBossAI())
    {
        return 1.0f;
    }

    bool guardiansPresent = !helper.GetGuardians().empty();
    bool isOffTankForKT = PlayerbotAI::IsTank(bot) && !PlayerbotAI::IsMainTank(bot) &&
                          (PlayerbotAI::IsAssistTank(bot) || botAI->HasStrategy("tank assist", BOT_STATE_COMBAT));

    if (dynamic_cast<PetAttackAction*>(action))
    {
        Unit* target = AI_VALUE(Unit*, "current target");
        if (!target)
            return 0.0f;

        if (!helper.IsWithinRoom(target, KelthuzadBossHelper::ROOM_MAX_RADIUS))
            return 0.0f;

        if (Unit* pet = bot->GetPet())
            if (!helper.IsWithinRoom(pet, KelthuzadBossHelper::ROOM_MAX_RADIUS + 2.0f))
                return 0.0f;
        if (Unit* guardianPet = bot->GetGuardianPet())
            if (!helper.IsWithinRoom(guardianPet, KelthuzadBossHelper::ROOM_MAX_RADIUS + 2.0f))
                return 0.0f;

        return 1.0f;
    }

    if (helper.IsPhaseTwo() &&
        helper.IsBossCastingAny({NaxxSpellIds::FrostBoltSingle, NaxxSpellIds::FrostBoltSingle25}))
    {
        std::string const name = action->getName();
        if (name == "kick" || name == "pummel" || name == "shield bash" ||
            name == "mind freeze" || name == "strangulate" ||
            name == "counterspell" || name == "wind shear" ||
            name == "spell lock" || name == "silencing shot" ||
            name == "bash" || name == "hammer of justice")
        {
            return 5.0f;
        }
    }

    if (helper.HasChains(bot))
    {
        if (dynamic_cast<MovementAction*>(action))
        {
            return 1.0f;
        }
        return 0.0f;
    }
    if (PlayerbotAI::IsHeal(bot))
    {
        if (helper.HasAuraInGroup(NaxxSpellIds::FrostBlast))
        {
            if (dynamic_cast<KelthuzadPositionAction*>(action) ||
                dynamic_cast<KelthuzadFleeShadowFissureAction*>(action) ||
                dynamic_cast<KelthuzadCycloneChainedAction*>(action) ||
                dynamic_cast<CastHealingSpellAction*>(action) ||
                dynamic_cast<HealPartyMemberAction*>(action) ||
                dynamic_cast<CastAoeHealSpellAction*>(action) ||
                dynamic_cast<CurePartyMemberAction*>(action))
            {
                return 1.0f;
            }
            return 0.0f;
        }
        if (helper.HasAuraInGroup(NaxxSpellIds::ChainsOfKelthuzad))
        {
            if (dynamic_cast<KelthuzadPositionAction*>(action) ||
                dynamic_cast<KelthuzadFleeShadowFissureAction*>(action) ||
                dynamic_cast<KelthuzadCycloneChainedAction*>(action) ||
                dynamic_cast<CastHealingSpellAction*>(action) ||
                dynamic_cast<HealPartyMemberAction*>(action) ||
                dynamic_cast<CastAoeHealSpellAction*>(action) ||
                dynamic_cast<CurePartyMemberAction*>(action))
            {
                return 1.0f;
            }
            return 0.0f;
        }
    }
    if (helper.HasDetonateMana(bot))
    {
        if (dynamic_cast<KelthuzadPositionAction*>(action) || dynamic_cast<MovementAction*>(action))
        {
            return 1.0f;
        }
        return 0.0f;
    }

    if (dynamic_cast<TankAssistAction*>(action))
    {
        if (isOffTankForKT && guardiansPresent)
        {
            return 2.0f;
        }
        return 1.0f;
    }

    if (isOffTankForKT && guardiansPresent)
    {
        if (dynamic_cast<CastDebuffSpellOnAttackerAction*>(action))
            return 1.0f;
    }

    if ((dynamic_cast<DpsAssistAction*>(action) || dynamic_cast<FleeAction*>(action) ||
         dynamic_cast<CastDebuffSpellOnAttackerAction*>(action)))
    {
        return 0.0f;
    }
    if (helper.IsPhaseOne())
    {
        if (dynamic_cast<CastTotemAction*>(action) || dynamic_cast<CastShadowfiendAction*>(action) ||
            dynamic_cast<CastRaiseDeadAction*>(action) || dynamic_cast<CastFeignDeathAction*>(action) ||
            dynamic_cast<CastInvisibilityAction*>(action) || dynamic_cast<CastVanishAction*>(action) ||
            dynamic_cast<PetAttackAction*>(action))
        {
            return 0.0f;
        }
    }
    if (helper.IsPhaseTwo())
    {
        if (dynamic_cast<CastBlizzardAction*>(action) || dynamic_cast<CastFrostNovaAction*>(action))
        {
            return 0.0f;
        }
    }
    return 1.0f;
}
