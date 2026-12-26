/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MaexxnaActions.h"

#include <limits>

#include "MaexxnaSpellIds.h"
#include "ObjectGuid.h"
#include "Playerbots.h"

bool MaexxnaAttackWebWrapAction::isUseful()
{
    // Prefer ranged DPS/casters for cocoon breaking to minimize movement and boss downtime.
    if (PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsTank(bot))
        return false;

    return PlayerbotAI::IsRanged(bot);
}

bool MaexxnaAttackWebWrapAction::Execute(Event /*event*/)
{
    Unit* best = nullptr;
    float bestDist = std::numeric_limits<float>::max();

    GuidVector targets = AI_VALUE(GuidVector, "possible targets no los");
    for (ObjectGuid const& guid : targets)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit)
            continue;

        if (unit->GetEntry() != NaxxSpellIds::MaexxnaWebWrapEntry)
            continue;

        float d = bot->GetDistance(unit);
        if (!best || d < bestDist)
        {
            best = unit;
            bestDist = d;
        }
    }

    if (!best)
        return false;

    if (AI_VALUE(Unit*, "current target") == best)
        return false;

    return Attack(best);
}

bool MaexxnaTankSpiderlingsAction::isUseful()
{
    // Keep main tank on Maexxna; use this only for an off-tank (25-man typical).
    return PlayerbotAI::IsTank(bot) && !PlayerbotAI::IsMainTank(bot);
}

bool MaexxnaTankSpiderlingsAction::Execute(Event /*event*/)
{
    Unit* best = nullptr;
    float bestDist = std::numeric_limits<float>::max();

    GuidVector attackers = AI_VALUE(GuidVector, "attackers");
    for (ObjectGuid const& guid : attackers)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit)
            continue;

        if (unit->GetEntry() != NaxxSpellIds::MaexxnaSpiderlingEntry)
            continue;

        float d = bot->GetDistance(unit);
        if (!best || d < bestDist)
        {
            best = unit;
            bestDist = d;
        }
    }

    if (!best)
        return false;

    if (AI_VALUE(Unit*, "current target") == best)
        return false;

    return Attack(best);
}
