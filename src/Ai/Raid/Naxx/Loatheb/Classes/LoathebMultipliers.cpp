/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LoathebMultipliers.h"

#include "ChooseTargetActions.h"
#include "GenericSpellActions.h"
#include "LoathebSpellIds.h"
#include "MovementActions.h"
#include "NaxxSpellIds.h"
#include "Playerbots.h"
#include "PriestActions.h"
#include "SpellAuras.h"

float LoathebGenericMultiplier::GetValue(Action* action)
{
    Unit* boss = AI_VALUE2(Unit*, "find target", "loatheb");
    if (!boss)
    {
        return 1.0f;
    }
    context->GetValue<bool>("neglect threat")->Set(true);
    if (botAI->GetState() == BOT_STATE_COMBAT &&
        (dynamic_cast<DpsAssistAction*>(action) || dynamic_cast<TankAssistAction*>(action) ||
         dynamic_cast<CastDebuffSpellOnAttackerAction*>(action) || dynamic_cast<FleeAction*>(action) ||
         dynamic_cast<CombatFormationMoveAction*>(action)))
    {
        return 0.0f;
    }
    if (!dynamic_cast<CastHealingSpellAction*>(action))
    {
        return 1.0f;
    }

    // Necrotic Aura blocks healing but not absorbs.
    if (dynamic_cast<CastPowerWordShieldOnPartyAction*>(action) ||
        dynamic_cast<CastPowerWordShieldOnNotFullAction*>(action))
    {
        return 1.0f;
    }

    Aura* aura = NaxxSpellIds::GetAnyAura(bot, {NaxxSpellIds::NecroticAura10});
    if (!aura)
    {
        // Fallback to name for custom spell data.
        aura = botAI->GetAura("necrotic aura", bot);
    }
    if (!aura || aura->GetDuration() <= 1500)
    {
        return 1.0f;
    }
    return 0.0f;
}
