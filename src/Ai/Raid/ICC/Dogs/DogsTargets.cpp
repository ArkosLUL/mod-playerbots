/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DogsTargets.h"

#include <unordered_map>

#include "Creature.h"
#include "DogsGuard.h"
#include "DogsTanks.h"
#include "ICCSharedHelpers.h"
#include "ObjectGuid.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "Timer.h"

namespace IccDogs
{
namespace
{
constexpr float ZOMBIE_RANGE = 30.0f;

struct TargetMemo
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, Unit*> picks;
};

bool IsDog(Unit* unit) { return unit && (unit->GetEntry() == NPC_STINKY || unit->GetEntry() == NPC_PRECIOUS); }

bool IsZombie(Unit* unit) { return unit && unit->GetEntry() == NPC_DOGS_PLAGUED_ZOMBIE; }

bool IsDogsUnit(Unit* unit) { return IsDog(unit) || IsZombie(unit); }

Unit* LooseZombie(Player* bot)
{
    Unit* pick = nullptr;
    float pickDistance = 0.0f;
    for (Creature* zombie : IccGetCreaturesByEntries(bot, {NPC_DOGS_PLAGUED_ZOMBIE}, ZOMBIE_RANGE))
    {
        Unit* victim = zombie->IsInCombat() ? zombie->GetVictim() : nullptr;
        Player* player = victim ? victim->ToPlayer() : nullptr;
        if (!player || IsTankPlayer(player))
            continue;

        float const distance = bot->GetExactDist2d(zombie);
        if (!pick || distance < pickDistance || (distance == pickDistance && zombie->GetGUID() < pick->GetGUID()))
        {
            pick = zombie;
            pickDistance = distance;
        }
    }

    return pick;
}

Unit* ResolveTarget(PlayerbotAI* botAI, DogsState const& state, Creature* dog)
{
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if (!tank && !IsRaidDpsBot(bot))
        return nullptr;

    if (tank && dog->GetVictim() == bot)
    {
        NoteDerived(bot, "dogs.target", "dog");
        return dog;
    }

    bool const yielding = tank && Yields(&state, bot, dog);
    char const* why = "skull";
    Unit* pick = GetRaidHumanSkull(botAI, yielding ? &IsZombie : &IsDogsUnit);
    if (!pick && (tank || IsGuard(&state, bot)))
    {
        why = "zombie";
        pick = LooseZombie(bot);
    }

    if (!pick && !yielding)
    {
        why = "dog";
        pick = dog;
    }

    NoteDerived(bot, "dogs.target", pick ? why : "none");
    return pick;
}
}

Unit* GetDogsTarget(PlayerbotAI* botAI)
{
    Creature* dog = nullptr;
    DogsState const* state = LiveState(botAI, &dog);
    if (!state)
        return nullptr;

    thread_local TargetMemo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (memo.instance != bot->GetInstanceId() || memo.ms != now)
    {
        memo.instance = bot->GetInstanceId();
        memo.ms = now;
        memo.picks.clear();
    }

    auto const cached = memo.picks.find(bot->GetGUID());
    if (cached != memo.picks.end())
        return cached->second;

    Unit* pick = ResolveTarget(botAI, *state, dog);
    memo.picks[bot->GetGUID()] = pick;
    return pick;
}
}
