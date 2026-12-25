/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GothikBossHelper.h"

#include "EncounterHelpers.h"
#include "GothikSpellIds.h"
#include "ObjectAccessor.h"
#include "ObjectGuid.h"

bool GothikBossHelper::UpdateBossAI()
{
    _unit = ObjectAccessor::GetUnit(*bot, _unitGuid);
    if (!bot->IsInCombat())
    {
        Reset();
    }
    if (_unitGuid && (!_unit || !_unit->IsAlive()))
    {
        Reset();
    }
    if (!_unit)
    {
        // JustEngagedWith calls SetInCombatWithZone(), so he is on everyone's threat list from the
        // pull onward even while he is REACT_PASSIVE up on the balcony.
        _unit = AI_VALUE2(Unit*, "find target", "gothik the harvester");
    }
    if (!_unit)
    {
        // A bot that battle-rezzed or arrived after the pull never made that threat list.
        _unit = EncounterHelpers::GetFirstAliveUnitByEntry(botAI, NaxxSpellIds::GothikEntry);
    }
    _unitGuid = _unit ? _unit->GetGUID() : ObjectGuid::Empty;
    return _unit != nullptr;
}

uint32 GothikBossHelper::GetAddPriority(uint32 entry)
{
    switch (entry)
    {
        // Drain Life heals it and Unholy Frenzy snowballs the rest of the wave.
        case NaxxSpellIds::GothikDeadRiderEntry:
            return 70;
        // Shadow Bolt Volley is the biggest raid damage in the wave phase.
        case NaxxSpellIds::GothikLivingRiderEntry:
            return 60;
        case NaxxSpellIds::GothikDeadKnightEntry:
            return 50;
        case NaxxSpellIds::GothikDeadHorseEntry:
            return 40;
        case NaxxSpellIds::GothikLivingKnightEntry:
            return 30;
        case NaxxSpellIds::GothikDeadTraineeEntry:
            return 20;
        case NaxxSpellIds::GothikLivingTraineeEntry:
            return 10;
        default:
            return 0;
    }
}

Unit* GothikBossHelper::GetBestAdd()
{
    bool const myLiveSide = IsLiveSide(bot);
    GuidVector candidates = context->GetValue<GuidVector>("possible targets no los")->Get();

    Unit* best = nullptr;
    uint32 bestPriority = 0;
    float bestDistance = 0.0f;

    for (ObjectGuid const& guid : candidates)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
        {
            continue;
        }

        uint32 priority = GetAddPriority(unit->GetEntry());
        if (!priority || IsLiveSide(unit) != myLiveSide)
        {
            continue;
        }

        float distance = bot->GetDistance(unit);
        if (!best || priority > bestPriority || (priority == bestPriority && distance < bestDistance))
        {
            best = unit;
            bestPriority = priority;
            bestDistance = distance;
        }
    }
    return best;
}
