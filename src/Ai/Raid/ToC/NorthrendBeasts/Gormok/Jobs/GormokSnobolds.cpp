/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GormokSnobolds.h"

#include <algorithm>
#include <list>
#include <string>
#include <vector>

#include "Creature.h"
#include "Map.h"
#include "NorthrendBeastsState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Timer.h"
#include "Unit.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr float SNOBOLD_SEARCH_RADIUS = 200.0f;
constexpr float SNOBOLD_PICK_REACH_MARGIN = 2.0f;

enum class SnoboldRider : uint8
{
    Heal,
    Ranged,
    Melee,
    Tank,
    None
};

struct SnoboldCache
{
    uint32 instanceId = 0;
    uint32 memoMs = 0;
    bool memoValid = false;
    std::vector<ObjectGuid> guids;
};

std::vector<Creature*> GetLivingSnobolds(Player* bot)
{
    std::vector<Creature*> living;
    Map* map = bot->FindMap();
    if (!map || map->GetId() != TRIAL_OF_THE_CRUSADER_MAP_ID || !bot->GetInstanceId())
        return living;

    thread_local SnoboldCache cache;
    uint32 const now = getMSTime();
    if (!cache.memoValid || cache.memoMs != now || cache.instanceId != bot->GetInstanceId())
    {
        cache.instanceId = bot->GetInstanceId();
        cache.memoMs = now;
        cache.memoValid = true;
        cache.guids.clear();

        std::list<Creature*> snobolds;
        bot->GetCreatureListWithEntryInGrid(snobolds, static_cast<uint32>(ToCNpcs::NPC_SNOBOLD_VASSAL),
                                            SNOBOLD_SEARCH_RADIUS);
        for (Creature const* snobold : snobolds)
            cache.guids.push_back(snobold->GetGUID());
    }

    for (ObjectGuid const& guid : cache.guids)
    {
        Creature* snobold = map->GetCreature(guid);
        if (snobold && snobold->IsAlive())
            living.push_back(snobold);
    }

    return living;
}

Player* RiderOf(Creature* snobold)
{
    Unit* base = snobold->GetVehicleBase();
    Player* rider = base ? base->ToPlayer() : nullptr;
    return rider && rider->IsAlive() ? rider : nullptr;
}

SnoboldRider ClassifyRider(Player* rider)
{
    if (IsBeastsTank(rider))
        return SnoboldRider::Tank;
    if (PlayerbotAI::IsHeal(rider))
        return SnoboldRider::Heal;
    return PlayerbotAI::IsRanged(rider) ? SnoboldRider::Ranged : SnoboldRider::Melee;
}

char const* RiderName(SnoboldRider rider)
{
    switch (rider)
    {
        case SnoboldRider::Heal:
            return "heal";
        case SnoboldRider::Ranged:
            return "ranged";
        case SnoboldRider::Melee:
            return "melee";
        case SnoboldRider::Tank:
            return "tank";
        default:
            return "free";
    }
}

bool IsRangedDpsOrHealer(PlayerbotAI* /*botAI*/, Player* bot)
{
    return !IsBeastsTank(bot) && (PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsRanged(bot));
}

bool IsCarryingSnobold(Player* bot)
{
    if (bot->HasAura(SPELL_SNOBOLLED))
        return true;

    std::vector<Creature*> const living = GetLivingSnobolds(bot);
    return std::any_of(living.begin(), living.end(), [bot](Creature* snobold) { return RiderOf(snobold) == bot; });
}

bool LeavesLastSnobolds(PlayerbotAI* botAI, Unit* gormok)
{
    if (gormok->GetHealthPct() > GORMOK_SNOBOLD_LEAVE_HEALTH_PCT)
        return false;

    Map* map = nullptr;
    BeastsState const* state = BeastsStateOf(botAI, map);
    if (!state || Resolve(map, state->beasts[Index(NorthrendBeast::Dreadscale)]))
        return false;

    return GetLivingSnobolds(botAI->GetBot()).size() <= GORMOK_SNOBOLDS_LEFT;
}
}

bool BringsSnoboldToMelee(PlayerbotAI* botAI, Unit* gormok)
{
    Player* bot = botAI->GetBot();
    if (!IsCarryingSnobold(bot))
        return false;

    return ClassifyRider(bot) != SnoboldRider::Ranged ||
           gormok->GetHealthPct() <= GORMOK_SNOBOLD_CALL_IN_HEALTH_PCT || !LeavesLastSnobolds(botAI, gormok);
}

Unit* GetGormokSnoboldPick(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (IsBeastsTank(bot) || PlayerbotAI::IsHeal(bot))
        return nullptr;

    bool const melee = !PlayerbotAI::IsRanged(bot);
    Unit* gormok = GetEngagedBeast(botAI, NorthrendBeast::Gormok);
    bool const leaveLast = gormok && LeavesLastSnobolds(botAI, gormok);
    bool const meleeOnLast = melee && leaveLast && gormok->GetHealthPct() <= GORMOK_SNOBOLD_MELEE_HEALTH_PCT;
    bool const reachGated = gormok && !melee;
    float const range = botAI->GetRange("spell");
    Unit* current = reachGated ? botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get() : nullptr;

    Creature* pick = nullptr;
    Player* pickRider = nullptr;
    SnoboldRider pickRank = SnoboldRider::Tank;
    bool outOfReach = false;
    bool left = false;
    for (Creature* snobold : GetLivingSnobolds(bot))
    {
        Player* rider = RiderOf(snobold);
        if (!rider && (gormok || snobold->GetVehicleBase() || !snobold->IsInCombat()))
            continue;

        SnoboldRider const rank = rider ? ClassifyRider(rider) : SnoboldRider::None;
        if (leaveLast && rank != SnoboldRider::Heal &&
            !(meleeOnLast && rider->GetExactDist2d(gormok) <= PlayerMeleeRange(GORMOK_COMBAT_REACH)))
        {
            left = true;
            continue;
        }

        bool const meleeOnly = rank == SnoboldRider::Melee || rank == SnoboldRider::Tank;
        if (meleeOnly && reachGated)
            continue;

        if (reachGated &&
            !bot->IsWithinCombatRange(snobold, snobold == current ? range : range - SNOBOLD_PICK_REACH_MARGIN))
        {
            outOfReach = true;
            continue;
        }

        if (!pick || rank < pickRank || (rank == pickRank && snobold->GetGUID() < pick->GetGUID()))
        {
            pick = snobold;
            pickRider = rider;
            pickRank = rank;
        }
    }

    if (RaidObs::Active())
    {
        std::string note = left ? "left" : (outOfReach ? "far" : "none");
        if (pick)
            note = RaidObs::DescribeAssignment(pickRider ? pickRider->GetGUID() : pick->GetGUID()) + " " +
                   RiderName(pickRank);

        RaidObs::NoteDerived(bot, "nb.snobold", note);
    }

    return pick;
}

Unit* GetGormokForSnoboldCarrier(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsRangedDpsOrHealer(botAI, bot))
        return nullptr;

    Unit* gormok = GetEngagedBeast(botAI, NorthrendBeast::Gormok);
    return gormok && BringsSnoboldToMelee(botAI, gormok) ? gormok : nullptr;
}

Unit* GetGormokStompThreat(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsRangedDpsOrHealer(botAI, bot))
        return nullptr;

    Unit* gormok = GetEngagedBeast(botAI, NorthrendBeast::Gormok);
    if (!gormok || bot->GetExactDist2d(gormok) >= GORMOK_STOMP_TRIGGER)
        return nullptr;

    return BringsSnoboldToMelee(botAI, gormok) ? nullptr : gormok;
}

Unit* GetGormokForStompCaster(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsRangedDpsOrHealer(botAI, bot))
        return nullptr;

    Unit* gormok = GetEngagedBeast(botAI, NorthrendBeast::Gormok);
    return gormok && !BringsSnoboldToMelee(botAI, gormok) ? gormok : nullptr;
}
}
