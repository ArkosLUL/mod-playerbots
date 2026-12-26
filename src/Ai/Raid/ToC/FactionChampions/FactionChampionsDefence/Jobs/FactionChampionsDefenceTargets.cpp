/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefenceTargets.h"

#include "Creature.h"
#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsIce.h"
#include "FactionChampionsTargets.h"

namespace ToCFactionChampionsFight
{
namespace
{
bool PhysicallyImmune(Unit* unit) { return unit->IsImmunedToDamage(SPELL_SCHOOL_MASK_NORMAL); }
}

void UpdatePhysicalLatch(FactionChampionsDefenceState& state, Player* bot, std::vector<Unit*> const& champions,
                         Unit* killTarget)
{
    Unit* next = nullptr;
    if (killTarget && PhysicallyImmune(killTarget) && !killTarget->IsImmunedToDamage(SPELL_SCHOOL_MASK_MAGIC))
    {
        Unit* suspended = SuspendedTarget(bot);
        ObjectGuid const latched = state.physical.Get();
        next = Lowest(
            champions,
            [&](Unit* champion)
            {
                return champion != killTarget && champion != suspended && !PhysicallyImmune(champion) &&
                       ChampionIs(bot, champion, &Champion::pulled) && !IsCcProtected(bot, champion);
            },
            [latched](Unit* champion) { return champion->GetGUID() != latched; });
    }

    state.physical = next ? next->GetGUID() : ObjectGuid::Empty;
}

Unit* PhysicalPick(Player* bot)
{
    bool const physical =
        !PlayerbotAI::IsHeal(bot) && (PlayerbotAI::IsMelee(bot) || bot->getClass() == CLASS_HUNTER);
    FactionChampionsDefenceState const* state =
        physical && IceDutyOf(bot).IsEmpty() ? DefenceOf(bot) : nullptr;
    return state ? AliveCreature(bot, state->physical.Get()) : nullptr;
}

bool PhysicalSwitchDue(Player* bot)
{
    Unit* target = PhysicalPick(bot);
    return target && CurrentTargetOf(bot) != target;
}
}
