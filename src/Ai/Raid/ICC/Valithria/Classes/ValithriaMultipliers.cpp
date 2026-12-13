/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaMultipliers.h"

#include "AiObjectContext.h"
#include "GenericSpellActions.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "ShamanActions.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ValithriaCommon.h"
#include "ValithriaTargets.h"

using namespace IccValithria;

float IccValithriaSplashMultiplier::GetValue(Action* action)
{
    if (dynamic_cast<CastHealingSpellAction*>(action) || !IsRaidAreaDamage(botAI, action, _splash))
        return 1.0f;

    return IsVdSplashHeld(botAI) ? 0.0f : 1.0f;
}

float IccValithriaDreamTotemMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<CastTotemAction*>(action) && !dynamic_cast<CastCallOfTheElementsAction*>(action))
        return 1.0f;

    return Dreaming(botAI->GetBot()) ? 0.0f : 1.0f;
}

bool IccValithriaWormDotMultiplier::IsDot(Action* action)
{
    auto const cached = _dots.find(action);
    if (cached != _dots.end())
        return cached->second;

    bool dot = false;
    if (CastSpellAction* cast = dynamic_cast<CastSpellAction*>(action))
    {
        uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", cast->getSpell())->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        for (uint8 i = 0; info && !info->IsChanneled() && i < MAX_SPELL_EFFECTS; ++i)
        {
            SpellEffectInfo const& effect = info->Effects[i];
            dot = dot || (effect.Effect == SPELL_EFFECT_APPLY_AURA &&
                          (effect.ApplyAuraName == SPELL_AURA_PERIODIC_DAMAGE ||
                           effect.ApplyAuraName == SPELL_AURA_PERIODIC_DAMAGE_PERCENT ||
                           effect.ApplyAuraName == SPELL_AURA_PERIODIC_LEECH));
        }
    }

    _dots.emplace(action, dot);
    return dot;
}

float IccValithriaWormDotMultiplier::GetValue(Action* action)
{
    if (!action || bot->getClass() != CLASS_WARLOCK || !IsDot(action))
        return 1.0f;

    Unit* target = action->GetTarget();
    if (!target)
        target = AI_VALUE(Unit*, "current target");

    if (!target || target->GetEntry() != NPC_ROT_WORM)
        return 1.0f;

    Player* victim = target->GetVictim() ? target->GetVictim()->ToPlayer() : nullptr;
    return victim && IsTankPlayer(victim) ? 1.0f : 0.0f;
}
