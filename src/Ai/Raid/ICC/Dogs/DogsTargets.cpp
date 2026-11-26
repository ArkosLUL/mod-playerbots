/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DogsTargets.h"

#include "Creature.h"
#include "DogsGuard.h"
#include "DogsTanks.h"
#include "ICCSharedHelpers.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "Timer.h"

namespace IccDogs
{
namespace
{
constexpr float ZOMBIE_RANGE = 30.0f;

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
        Note(bot, "dogs.target", "dog");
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

    Note(bot, "dogs.target", pick ? why : "none");
    return pick;
}
}

Unit* GetDogsTarget(PlayerbotAI* botAI)
{
    Creature* dog = GetDogsBoss(botAI);
    Player* bot = botAI->GetBot();
    DogsState* state = dog && bot->GetInstanceId() ? dogsStates.Find(bot->GetInstanceId()) : nullptr;
    if (!state)
        return nullptr;

    TargetMemo& memo = state->targets[bot->GetGUID()];
    uint32 const now = getMSTime();
    if (!memo.set || memo.ms != now)
    {
        memo.set = true;
        memo.ms = now;
        memo.pick = ResolveTarget(botAI, *state, dog);
    }

    return memo.pick;
}
}
