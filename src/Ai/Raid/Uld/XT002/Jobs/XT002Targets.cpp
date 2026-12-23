/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "XT002Targets.h"

#include <algorithm>
#include <list>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "Creature.h"
#include "Group.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Timer.h"
#include "UldHardMode.h"
#include "UldScripts.h"
#include "UldTargets.h"
#include "Unit.h"
#include "XT002Common.h"
#include "XT002Tanks.h"

namespace UldXT002
{
namespace
{
bool InEngageReach(Player* bot, Unit* unit)
{
    float const reach = PlayerbotAI::IsMelee(bot) ? ULDUAR_XT002_MELEE_ENGAGE_RANGE
                                                  : ULDUAR_XT002_RANGED_ENGAGE_RANGE;
    return unit->GetExactDist2d(bot) <= reach;
}

bool IsSparkShooter(Player* bot, Unit* spark)
{
    XT002State const* state = XT002StateOf(bot);
    if (!state || !state->sparks.since.contains(spark->GetGUID()) || PlayerbotAI::IsHeal(bot))
        return false;

    XT002SparkState const& sparks = state->sparks;
    if (sparks.all && (sparks.meleeToo || PlayerbotAI::IsRanged(bot)))
        return true;

    return sparks.shooters.count(bot->GetGUID()) != 0;
}

void FillSparkShooters(XT002SparkState& state, std::vector<Player*> const& dealers, Unit* spark)
{
    std::vector<Player*> pool;
    if (spark)
        for (Player* dealer : dealers)
            if (InEngageReach(dealer, spark) && (state.meleeToo || PlayerbotAI::IsRanged(dealer)))
                pool.push_back(dealer);

    std::vector<ObjectGuid> released;
    for (auto const& latch : state.shooters)
    {
        bool const fit = std::any_of(pool.begin(), pool.end(), [&latch](Player* dealer)
                                     { return dealer->GetGUID() == latch.first; });
        if (!fit || latch.second != spark->GetGUID())
            released.push_back(latch.first);
    }

    for (ObjectGuid const& guid : released)
        state.shooters.erase(guid);

    auto const seated = std::partition(pool.begin(), pool.end(), [&state](Player* dealer)
                                       { return state.shooters.count(dealer->GetGUID()) != 0; });
    size_t hunters = std::count_if(pool.begin(), seated,
                                   [](Player* dealer) { return dealer->getClass() == CLASS_HUNTER; });
    pool.erase(pool.begin(), seated);

    while (state.shooters.size() < ULDUAR_XT002_SPARK_SHOOTERS && !pool.empty())
    {
        bool const wantHunter = hunters < ULDUAR_XT002_SPARK_HUNTERS;
        auto const rank = [wantHunter, spark](Player* dealer)
        {
            return std::make_tuple(PlayerbotAI::IsMelee(dealer), (dealer->getClass() == CLASS_HUNTER) != wantHunter,
                                   dealer->GetExactDist2d(spark));
        };

        auto const pick = std::min_element(pool.begin(), pool.end(), [&rank](Player* left, Player* right)
                                           { return rank(left) < rank(right); });
        if ((*pick)->getClass() == CLASS_HUNTER)
            ++hunters;

        state.shooters[(*pick)->GetGUID()] = spark->GetGUID();
        pool.erase(pick);
    }
}

bool IsAllowedTarget(PlayerbotAI* botAI, Player* bot, Unit* unit, Unit* xt002)
{
    if (!unit || !unit->IsAlive() || unit->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
        return false;

    bool const inReach = PlayerbotAI::IsTank(bot) || InEngageReach(bot, unit);

    switch (unit->GetEntry())
    {
        case PB_NPC_XT002_LIFE_SPARK:
            return inReach && !IsXT002AddEvading(unit) && IsSparkShooter(bot, unit);

        case NPC_XS013_SCRAPBOT:
        case PB_NPC_XT002_PUMMELLER:
            return inReach && IsXT002AddEngageable(xt002, unit) && !IsXT002AddEvading(unit);

        case PB_NPC_XT002_BOOMBOT:
            return !PlayerbotAI::IsMelee(bot) && unit->GetExactDist2d(bot) >= ULDUAR_XT002_BOOMBOT_AVOID_RADIUS &&
                   inReach && IsXT002AddEngageable(xt002, unit) && !IsXT002AddEvading(unit);

        case NPC_HEART_OF_DECONSTRUCTOR:
            if (!unit->HasAura(SPELL_XT002_EXPOSED_HEART))
                return false;

            if (GetUldUnitByEntry(botAI, PB_NPC_XT002_LIFE_SPARK))
                return false;

            if (IsXT002HardModeActive(botAI))
                return true;

            return unit->GetHealthPct() > ULDUAR_XT002_HEART_SAFE_HP_PCT;

        case NPC_XT002:
            return !IsXT002Submerged(xt002);

        default:
            return true;
    }
}

Unit* SelectByEntry(Player* bot, Unit* currentTarget, uint32 entry, std::vector<Unit*> const& candidates)
{
    Unit* selected = nullptr;
    if (currentTarget && currentTarget->IsAlive() && currentTarget->GetEntry() == entry &&
        !IsXT002AddEvading(currentTarget))
        selected = currentTarget;

    float const switchMargin = 10.0f;
    for (Unit* candidate : candidates)
    {
        if (!candidate || candidate == selected || IsXT002AddEvading(candidate))
            continue;

        if (!selected)
        {
            selected = candidate;
            continue;
        }

        if (candidate->GetExactDist2d(bot) + switchMargin < selected->GetExactDist2d(bot))
            selected = candidate;
    }

    return selected;
}

bool IsPriorityEntry(uint32 entry)
{
    switch (entry)
    {
        case NPC_XT002:
        case NPC_HEART_OF_DECONSTRUCTOR:
        case PB_NPC_XT002_LIFE_SPARK:
        case NPC_XS013_SCRAPBOT:
        case PB_NPC_XT002_BOOMBOT:
        case PB_NPC_XT002_PUMMELLER:
            return true;
        default:
            return false;
    }
}

std::vector<std::pair<uint32, Unit*>> BuildPriorityList(PlayerbotAI* botAI, Player* bot, Unit*& xt002)
{
    AiObjectContext* context = botAI->GetAiObjectContext();
    Unit* boss = nullptr;
    Unit* heart = nullptr;
    std::vector<Unit*> lifeSparks;
    std::vector<Unit*> scrapbots;
    std::vector<Unit*> boombots;
    std::vector<Unit*> pummellers;
    xt002 = nullptr;
    bool const probing = RaidObs::Active();
    std::string evadingSparks;

    GuidVector const& npcs = AI_VALUE(GuidVector, "nearest npcs");
    for (ObjectGuid const& guid : npcs)
    {
        if (!IsPriorityEntry(guid.GetEntry()))
            continue;

        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        switch (unit->GetEntry())
        {
            case NPC_XT002:
                boss = unit;
                if (!xt002)
                    xt002 = unit;
                break;
            case NPC_HEART_OF_DECONSTRUCTOR:
                heart = unit;
                break;
            case PB_NPC_XT002_LIFE_SPARK:
                lifeSparks.push_back(unit);
                if (probing && IsXT002AddEvading(unit))
                    evadingSparks += (evadingSparks.empty() ? "" : " ") + RaidObs::DescribeAssignment(unit->GetGUID());
                break;
            case NPC_XS013_SCRAPBOT:
                scrapbots.push_back(unit);
                break;
            case PB_NPC_XT002_BOOMBOT:
                boombots.push_back(unit);
                break;
            case PB_NPC_XT002_PUMMELLER:
                pummellers.push_back(unit);
                break;
            default:
                break;
        }
    }

    if (probing)
        RaidObs::NoteDerived(bot, "xt002.evading", evadingSparks.empty() ? "none" : evadingSparks);

    Unit* currentTarget = AI_VALUE(Unit*, "current target");

    if (PlayerbotAI::IsTank(bot))
    {
        std::vector<std::pair<uint32, Unit*>> tankPriority;

        XT002TankRoles const roles = GetXT002TankRoles(bot, xt002);
        if (roles.pummeller == bot && roles.holder != bot)
            tankPriority.emplace_back(PB_NPC_XT002_PUMMELLER,
                                      SelectByEntry(bot, currentTarget, PB_NPC_XT002_PUMMELLER, pummellers));

        if (IsXT002HardModeActive(botAI))
            tankPriority.emplace_back(NPC_HEART_OF_DECONSTRUCTOR, heart);

        tankPriority.emplace_back(NPC_XT002, boss);
        return tankPriority;
    }

    bool const hardMode = IsXT002HardModeActive(botAI);

    std::vector<std::pair<uint32, Unit*>> priority;
    if (hardMode)
        priority.emplace_back(NPC_HEART_OF_DECONSTRUCTOR, heart);

    priority.emplace_back(PB_NPC_XT002_LIFE_SPARK,
                          SelectByEntry(bot, currentTarget, PB_NPC_XT002_LIFE_SPARK, lifeSparks));
    priority.emplace_back(NPC_XS013_SCRAPBOT, SelectByEntry(bot, currentTarget, NPC_XS013_SCRAPBOT, scrapbots));
    if (!PlayerbotAI::IsMelee(bot))
        priority.emplace_back(PB_NPC_XT002_BOOMBOT,
                              SelectByEntry(bot, currentTarget, PB_NPC_XT002_BOOMBOT, boombots));
    priority.emplace_back(PB_NPC_XT002_PUMMELLER,
                          SelectByEntry(bot, currentTarget, PB_NPC_XT002_PUMMELLER, pummellers));
    if (!hardMode)
        priority.emplace_back(NPC_HEART_OF_DECONSTRUCTOR, heart);

    priority.emplace_back(NPC_XT002, boss);

    return priority;
}
}

void WatchXT002Sparks(XT002SparkState& state, PlayerbotAI* botAI, Player* bot)
{
    uint32 const now = getMSTime();
    if (state.sweptMs && getMSTimeDiff(state.sweptMs, now) < ULDUAR_XT002_SPARK_SWEEP_MS)
        return;

    Unit* xt002 = GetXT002(botAI);
    Group* group = bot->GetGroup();
    if (!xt002 || !group)
        return;

    state.sweptMs = now;

    std::list<Creature*> found;
    if (IsXT002HeartbreakActive(bot, xt002))
        xt002->GetCreatureListWithEntryInGrid(found, PB_NPC_XT002_LIFE_SPARK, ULDUAR_XT002_SPARK_SEARCH_RADIUS);

    std::vector<Creature*> up;
    std::unordered_map<ObjectGuid, uint32> since;
    for (Creature* spark : found)
    {
        if (!spark->IsAlive())
            continue;

        auto const known = state.since.find(spark->GetGUID());
        since.emplace(spark->GetGUID(), known != state.since.end() ? known->second : now);
        if (!IsXT002AddEvading(spark))
            up.push_back(spark);
    }

    state.since.swap(since);
    state.all = up.size() > 1 || (up.size() == 1 && getMSTimeDiff(state.since[up.front()->GetGUID()], now) >=
                                                        ULDUAR_XT002_SPARK_ALL_MS);

    std::vector<Player*> dealers;
    size_t ranged = 0;
    if (!up.empty())
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        {
            Player* member = ref->GetSource();
            if (!member || !member->IsAlive() || member->GetMapId() != bot->GetMapId() ||
                PlayerbotAI::IsHeal(member) || PlayerbotAI::IsTank(member))
                continue;

            ranged += PlayerbotAI::IsRanged(member);
            if (GET_PLAYERBOT_AI(member))
                dealers.push_back(member);
        }

    state.meleeToo = ranged < ULDUAR_XT002_SPARK_SHOOTERS;

    FillSparkShooters(state, dealers, up.size() == 1 ? up.front() : nullptr);
}

Unit* GetXT002DpsTarget(PlayerbotAI* botAI, Player* bot, Unit* currentTarget)
{
    Unit* xt002 = nullptr;
    std::vector<std::pair<uint32, Unit*>> const priority = BuildPriorityList(botAI, bot, xt002);

    Unit* target = nullptr;
    for (auto const& candidate : priority)
    {
        if (IsAllowedTarget(botAI, bot, candidate.second, xt002))
        {
            target = candidate.second;
            break;
        }
    }

    auto const priorityIndex = [&](Unit* unit) -> size_t
    {
        if (!IsAllowedTarget(botAI, bot, unit, xt002))
            return priority.size();

        for (size_t index = 0; index < priority.size(); ++index)
        {
            if (priority[index].first == unit->GetEntry())
                return index;
        }

        return priority.size();
    };

    size_t const currentIndex = priorityIndex(currentTarget);
    if (currentIndex < priority.size() && currentIndex <= priorityIndex(target))
        target = currentTarget;

    return target;
}

bool IsXT002DpsPriorityDue(PlayerbotAI* botAI)
{
    Unit* xt002 = GetXT002(botAI);

    return xt002 && xt002->IsInCombat();
}
}
