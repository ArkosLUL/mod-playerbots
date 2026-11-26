/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DogsGuard.h"

#include <algorithm>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "Playerbots.h"
#include "Timer.h"

namespace IccDogs
{
namespace
{
constexpr uint32 GUARD_REFRESH_MS = 1000;
constexpr size_t GUARD_BELOW_TANKS = 2;

bool GuardClass(Player* member)
{
    return member->getClass() == CLASS_DEATH_KNIGHT || member->getClass() == CLASS_PALADIN;
}
}

bool IsGuard(DogsState const* state, Player* bot) { return state && state->guard.count(bot->GetGUID()); }

void UpdateGuard(DogsState& state, Player* bot, Creature* dog, uint32 now)
{
    if (state.guardRan && getMSTimeDiff(state.guardMs, now) < GUARD_REFRESH_MS)
        return;

    state.guardRan = true;
    state.guardMs = now;

    std::vector<Player*> const members = MembersOnMap(bot);
    auto const tanks = static_cast<size_t>(std::count_if(members.begin(), members.end(), &IsTankPlayer));
    auto const rank = [](Player* player)
    { return std::make_pair(player->getClass() != CLASS_DEATH_KNIGHT, player->GetGUID()); };
    Player* pick = nullptr;
    if (dog->GetEntry() == NPC_PRECIOUS && tanks < GUARD_BELOW_TANKS)
    {
        for (Player* member : members)
        {
            if (!IsDutyBot(member) || IsTankPlayer(member) || PlayerbotAI::IsHeal(member) || !GuardClass(member))
                continue;

            if (!pick || rank(member) < rank(pick))
                pick = member;
        }
    }

    std::vector<ObjectGuid> stale;
    for (ObjectGuid const& guid : state.guard)
        if (!pick || guid != pick->GetGUID())
            stale.push_back(guid);
    for (ObjectGuid const& guid : stale)
        state.guard.erase(guid);
    if (pick)
        state.guard.insert(pick->GetGUID());
}

Unit* GetDogsZombieTaunt(PlayerbotAI* botAI)
{
    Creature* dog = GetDogsBoss(botAI);
    Player* bot = botAI->GetBot();
    DogsState* state = dog && bot->GetInstanceId() ? dogsStates.Find(bot->GetInstanceId()) : nullptr;
    if (!state || !IsGuard(state, bot) || !TauntUsable(bot))
        return nullptr;

    Unit* pick = nullptr;
    float pickDistance = 0.0f;
    for (Creature* zombie : IccGetCreaturesByEntries(bot, {NPC_DOGS_PLAGUED_ZOMBIE}, TAUNT_RANGE))
    {
        Unit* victim = zombie->IsInCombat() ? zombie->GetVictim() : nullptr;
        Player* player = victim ? victim->ToPlayer() : nullptr;
        if (!player || !PlayerbotAI::IsHeal(player) || zombie->HasAuraType(SPELL_AURA_MOD_TAUNT))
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
}
