/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenBites.h"

#include <algorithm>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"

namespace IccBloodQueen
{
namespace
{
constexpr uint32 BITE_SAFE_HEALTH = 15000;

uint8 BiteTier(BqlState const& st, Player* candidate)
{
    bool const tank = IsTankPlayer(candidate) || RoleOf(st, candidate) == TankRole::Mirror;
    uint8 tier = tank ? 1 : PlayerbotAI::IsHeal(candidate) ? 2 : 0;
    if (candidate->GetHealth() < BITE_SAFE_HEALTH)
        tier += 3;

    return tier;
}

bool BiteCandidate(BqlState const& st, Player* member, Unit* victim)
{
    return member->IsAlive() && member != victim && member->GetGUID() != st.mainTank && !IsVampire(member) &&
           !IsMindControlled(member) && !IsCarrier(member);
}
}

void AssignBites(BqlState& st, Player* bot, std::vector<Player*> const& members, Creature* queen)
{
    Unit* victim = queen->GetVictim();
    std::vector<Player*> biters;
    std::unordered_set<ObjectGuid> biterGuids;
    for (Player* member : members)
        if (IsDutyBot(member) && IsFrenzied(member))
        {
            biters.push_back(member);
            biterGuids.insert(member->GetGUID());
        }

    std::sort(biters.begin(), biters.end(), IccGuidLess());

    std::unordered_set<ObjectGuid> claimed;
    std::vector<ObjectGuid> ended;
    for (auto const& [biter, target] : st.bite)
    {
        Player* held = ObjectAccessor::GetPlayer(*bot, target);
        if (!biterGuids.count(biter) || !held || !IccSameInstance(bot, held) || !BiteCandidate(st, held, victim))
            ended.push_back(biter);
        else
            claimed.insert(target);
    }

    for (ObjectGuid const& biter : ended)
        st.bite.erase(biter);

    for (Player* biter : biters)
    {
        if (st.bite.count(biter->GetGUID()))
            continue;

        Player* best = nullptr;
        uint8 bestTier = 0;
        float bestDistance = 0.0f;
        for (Player* member : members)
        {
            if (claimed.count(member->GetGUID()) || !BiteCandidate(st, member, victim))
                continue;

            uint8 const tier = BiteTier(st, member);
            float const distance = biter->GetExactDist2d(member);
            if (!best || tier < bestTier || (tier == bestTier && distance < bestDistance))
            {
                best = member;
                bestTier = tier;
                bestDistance = distance;
            }
        }

        if (!best)
            continue;

        claimed.insert(best->GetGUID());
        st.bite[biter->GetGUID()] = best->GetGUID();
    }
}

bool IsBqlBiting(PlayerbotAI* botAI) { return IsBqlLive(botAI) && IsFrenzied(botAI->GetBot()); }

Player* GetBqlBiteTarget(PlayerbotAI* botAI)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    Player* bot = botAI->GetBot();
    if (!st || !IsFrenzied(bot))
        return nullptr;

    auto const itr = st->bite.find(bot->GetGUID());
    Player* target = itr != st->bite.end() ? ObjectAccessor::GetPlayer(*bot, itr->second) : nullptr;
    return target && IccSameInstance(bot, target) && BiteCandidate(*st, target, queen->GetVictim()) ? target : nullptr;
}
}
