/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenBites.h"

#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellAuras.h"
#include "SpellMgr.h"

namespace IccBloodQueen
{
namespace
{
constexpr uint32 BITE_SAFE_HEALTH = 15000;
constexpr float BITE_REACH = 3.0f;
constexpr int32 BITE_WALK_SLACK_MS = 1500;

struct BiteRank
{
    bool late = false;
    uint8 tier = 0;
    uint64 damage = 0;
    float distance = 0.0f;

    bool operator<(BiteRank const& other) const
    {
        if (late != other.late)
            return !late;

        if (tier != other.tier)
            return tier < other.tier;

        if (damage != other.damage)
            return damage > other.damage;

        return distance < other.distance;
    }
};

bool BiteTank(BqlState const& st, Player* candidate)
{
    return IsTankPlayer(candidate) || RoleOf(st, candidate) == TankRole::Mirror;
}

uint8 BiteTier(BqlState const& st, Player* candidate)
{
    uint8 tier = BiteTank(st, candidate) ? 1 : PlayerbotAI::IsHeal(candidate) ? 2 : 0;
    if (candidate->GetHealth() < BITE_SAFE_HEALTH)
        tier += 3;

    return tier;
}

bool ReachesInFrenzy(Player* biter, float distance, int32 slackMs)
{
    Aura const* frenzy =
        biter->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_BQL_FRENZIED_BLOODTHIRST, biter));
    float const speed = biter->GetSpeed(MOVE_RUN);
    if (!frenzy || speed <= 0.0f)
        return false;

    float const walkMs = std::max(0.0f, distance - BITE_REACH) / speed * IN_MILLISECONDS;
    return frenzy->GetDuration() >= static_cast<int32>(walkMs) + slackMs;
}

BiteRank RankBite(BqlState const& st, Player* biter, Player* candidate)
{
    BiteRank rank;
    rank.tier = BiteTier(st, candidate);
    rank.distance = biter->GetExactDist2d(candidate);
    rank.late = !ReachesInFrenzy(biter, rank.distance, BITE_WALK_SLACK_MS);
    if (rank.late || BiteTank(st, candidate) || PlayerbotAI::IsHeal(candidate))
        return rank;

    auto const dealt = st.damage.find(candidate->GetGUID());
    rank.damage = dealt != st.damage.end() ? dealt->second : 0;
    return rank;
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
    std::unordered_map<ObjectGuid, Player*> biterByGuid;
    for (Player* member : members)
        if (IsDutyBot(member) && IsFrenzied(member))
        {
            biters.push_back(member);
            biterByGuid[member->GetGUID()] = member;
        }

    std::sort(biters.begin(), biters.end(), IccGuidLess());

    std::unordered_set<ObjectGuid> claimed;
    std::unordered_set<ObjectGuid> rehanded;
    std::vector<ObjectGuid> ended;
    for (auto const& [biter, target] : st.bite)
    {
        auto const biting = biterByGuid.find(biter);
        Player* held = ObjectAccessor::GetPlayer(*bot, target);
        if (biting == biterByGuid.end() || !held || !IccSameInstance(bot, held) || !BiteCandidate(st, held, victim))
            ended.push_back(biter);
        else if (!ReachesInFrenzy(biting->second, biting->second->GetExactDist2d(held), 0))
            rehanded.insert(biter);
        else
            claimed.insert(target);
    }

    for (ObjectGuid const& biter : ended)
        st.bite.erase(biter);

    for (Player* biter : biters)
    {
        if (st.bite.count(biter->GetGUID()) && !rehanded.count(biter->GetGUID()))
            continue;

        Player* best = nullptr;
        BiteRank bestRank;
        for (Player* member : members)
        {
            if (claimed.count(member->GetGUID()) || !BiteCandidate(st, member, victim))
                continue;

            BiteRank const rank = RankBite(st, biter, member);
            if (!best || rank < bestRank)
            {
                best = member;
                bestRank = rank;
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
