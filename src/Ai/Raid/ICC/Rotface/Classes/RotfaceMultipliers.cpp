/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceMultipliers.h"

#include "GenericSpellActions.h"
#include "PaladinActions.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RotfaceCommon.h"
#include "RotfaceDefensives.h"
#include "RotfaceTargets.h"

using namespace IccRotface;

float IccRotfaceOozeSplashMultiplier::GetValue(Action* action)
{
    if (dynamic_cast<CastHealingSpellAction*>(action) || !IsRaidAreaDamage(botAI, action, _splash))
        return 1.0f;

    return IsRfAreaDamageHeld(botAI) ? 0.0f : 1.0f;
}

float IccRotfaceSelfCureMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<CastCleanseDiseaseAction*>(action) && !dynamic_cast<CastPurifyDiseaseAction*>(action))
        return 1.0f;

    return IsRfLive(botAI) ? 0.0f : 1.0f;
}

float IccRotfaceRunicReserveMultiplier::GetValue(Action* action)
{
    if (!action || bot->getClass() != CLASS_DEATH_KNIGHT)
        return 1.0f;

    auto const classify = [action]
    {
        Facts facts;
        facts.cast = dynamic_cast<CastSpellAction*>(action);
        return facts;
    };

    Facts& facts = _facts.Get(action, classify);
    if (!facts.cast)
        return 1.0f;

    return IsRfRunicPowerHeld(botAI, facts.spellId.Get(botAI, facts.cast)) ? 0.0f : 1.0f;
}
