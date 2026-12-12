/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MarrowgarMultipliers.h"

#include "Creature.h"
#include "GenericSpellActions.h"
#include "MarrowgarCommon.h"
#include "MarrowgarState.h"
#include "MarrowgarTargets.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

using namespace IccMarrowgar;

bool IccLmBrakeMultiplier::LeavesGroundArea(Action* action)
{
    RaidSplashCache::Facts& facts = _splash.Of(action);
    if (!facts.cast || facts.heal)
        return false;

    uint32 const spellId = facts.spellId.Get(botAI, facts.cast);
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && info->HasEffect(SPELL_EFFECT_PERSISTENT_AREA_AURA);
}

float IccLmBrakeMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action))
        return 1.0f;

    bool const braked = IsLmBraked(botAI);
    bool const opening = !braked && IsRaidDpsBot(bot) && IsLmOpening(botAI);
    if (!braked && !opening)
        return 1.0f;

    Creature* boss = GetLmBoss(botAI);
    if (!boss)
        return 1.0f;

    Unit* target = action->GetTarget();
    if (braked && (target == boss || (!target && AI_VALUE(Unit*, "current target") == boss)))
        return 0.0f;

    if (opening ? !LeavesGroundArea(action) : !IsRaidAreaDamage(botAI, action, _splash))
        return 1.0f;

    return bot->GetExactDist2d(boss) <= LM_COMBAT_REACH || (target && target->GetExactDist2d(boss) <= LM_COMBAT_REACH)
               ? 0.0f
               : 1.0f;
}
