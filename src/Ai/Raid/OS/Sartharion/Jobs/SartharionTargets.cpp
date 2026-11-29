/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionTargets.h"

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Group.h"
#include "GroupReference.h"
#include "OSShared.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "SartharionDrakes.h"
#include "SharedDefines.h"

#include <algorithm>
#include <list>
#include <vector>

namespace OsSartharion
{
namespace
{
std::vector<std::vector<uint32>> const PRIORITY = {
    {NpcId::AcolyteOfShadron}, {NpcId::AcolyteOfVesperon}, {NpcId::DiscipleOfShadron},
    {NpcId::DiscipleOfVesperon}, {NpcId::Tenebron}, {NpcId::Shadron},
    {NpcId::Vesperon}, {NpcId::LavaBlaze}, {NpcId::Sartharion},
};

int32 HunterIndex(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return -1;

    int32 index = 0;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || member->getClass() != CLASS_HUNTER || !IsOsDutyBot(member))
            continue;

        if (member == bot)
            return index;

        ++index;
    }
    return -1;
}

bool IsSartharionFightUnit(Unit* unit)
{
    if (!unit || !InsideRoom(unit))
        return false;

    for (std::vector<uint32> const& tier : PRIORITY)
        if (std::find(tier.begin(), tier.end(), unit->GetEntry()) != tier.end())
            return true;

    return false;
}
}

Unit* GetSartharionTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !IsRaidDpsBot(bot) || (!SartharionEncounterActive(bot) && !HasTwilightShift(bot)))
        return nullptr;

    if (Unit* skull = GetRaidHumanSkull(botAI, &IsSartharionFightUnit))
    {
        if (RaidObs::Active())
            RaidObs::NoteDerived(bot, "sartharion.target", "skull " + RaidObs::DescribeAssignment(skull->GetGUID()));

        return skull;
    }

    return PriorityTarget(bot);
}

bool SartharionTargetPicks(PlayerbotAI* botAI) { return GetSartharionTarget(botAI) != nullptr; }

Unit* PriorityTarget(Player* bot)
{
    Unit* target = nullptr;
    for (std::vector<uint32> const& tier : PRIORITY)
    {
        target = FindUnitByEntries(bot, tier, ROOM_SEARCH_RADIUS);
        if (target)
            break;
    }

    if (RaidObs::Active())
    {
        RaidObs::NoteDerived(bot, "sartharion.target",
                             target ? RaidObs::DescribeAssignment(target->GetGUID()) : "none");
    }

    return target;
}

Unit* TranquilizeTargetFor(Player* bot)
{
    int32 const index = HunterIndex(bot);
    if (index < 0)
        return nullptr;

    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, NpcId::LavaBlaze, TRANQUILIZING_SHOT_RANGE);

    std::vector<Unit*> enraged;
    for (Creature* creature : found)
    {
        if (!creature || !creature->IsAlive() || creature->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) ||
            !InsideRoom(creature))
        {
            continue;
        }

        if (creature->HasAura(SpellId::MoltenFury))
            enraged.push_back(creature);
    }

    if (enraged.empty())
        return nullptr;

    std::sort(enraged.begin(), enraged.end(),
              [](Unit const* lhs, Unit const* rhs) { return lhs->GetGUID() < rhs->GetGUID(); });

    return enraged[index % enraged.size()];
}

Player* RedirectTarget(Player* bot)
{
    Player* mainTank = EncounterHelpers::GetGroupMainTank(bot);

    if (EncounterElapsedMs(bot) < PULL_WINDOW_MS)
        return mainTank;

    Player* offTank = GetOffTank(bot);
    if (!offTank)
        return mainTank;

    if (!LandedDrakes(bot).empty() || FindUnitByEntries(bot, OFFTANK_PICKUP_ENTRIES, ROOM_SEARCH_RADIUS))
        return offTank;

    return mainTank;
}

Player* RedirectTankFor(Player* bot)
{
    if (!bot || bot->getClass() != CLASS_ROGUE)
        return RedirectTarget(bot);

    Unit* victim = bot->GetVictim();
    if (!victim)
        return nullptr;

    if (IsDrakeEntry(victim->GetEntry()))
        return GetOffTank(bot);

    Unit* boss = GetSartharion(bot);
    return boss && victim == boss ? EncounterHelpers::GetGroupMainTank(bot) : nullptr;
}
}
