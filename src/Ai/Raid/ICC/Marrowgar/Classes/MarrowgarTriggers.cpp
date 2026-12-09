/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MarrowgarTriggers.h"

#include "Creature.h"
#include "MarrowgarColdflame.h"
#include "MarrowgarDefensives.h"
#include "MarrowgarStands.h"
#include "Playerbots.h"
#include "Position.h"
#include "Spell.h"

using namespace IccMarrowgar;

bool IccLmBrakeTrigger::IsActive()
{
    Creature* boss = IsLmBraked(botAI) ? GetLmBoss(botAI) : nullptr;
    if (!boss)
        return false;

    Spell* autoRepeat = bot->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL);
    return bot->GetVictim() == boss || AI_VALUE(Unit*, "current target") == boss ||
           (autoRepeat && autoRepeat->m_targets.GetUnitTarget() == boss) || GetLmBrakeCleaveBuff(botAI);
}

bool IccLmStandTrigger::IsActive()
{
    Position spot;
    return GetLmStandWalk(botAI, spot);
}

bool IccLmColdflameTrigger::IsActive() { return IsLmInColdflame(botAI); }

bool IccLmTankStanceTrigger::IsActive() { return IsLmTankStanceDue(botAI); }

bool IccLmTankDefensiveTrigger::IsActive() { return GetLmTankDefensive(botAI, "lm.defensive") != 0; }

bool IccLmStormCoverTrigger::IsActive() { return GetLmStormCover(botAI) != RaidCover::None; }

bool IccLmStormDefensiveTrigger::IsActive() { return static_cast<bool>(GetLmStormPersonal(botAI)); }

bool IccLmStormWrathTrigger::IsActive() { return IsLmStormWrathDue(botAI); }

bool IccLmDeterrenceTrigger::IsActive() { return GetLmDeterrence(botAI) != LmDeterrence::None; }
