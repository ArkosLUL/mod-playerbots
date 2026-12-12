/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenBites.h"

#include <algorithm>
#include <iterator>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccBloodQueen
{
namespace
{
constexpr uint32 BITE_SAFE_HEALTH = 15000;
constexpr float BITE_REACH = 3.0f;
constexpr int32 BITE_WALK_SLACK_MS = 1500;
constexpr int32 BITE_RUSH_SLACK_MS = 2500;
constexpr int32 BITE_HOLD_MARGIN_MS = 1000;
constexpr int32 PAIR_WALK_MS = 2000;

enum class BiteHold : uint8
{
    None = 0,
    Air = 1,
    Chain = 2
};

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

int32 FrenzyLeftMs(Player* biter)
{
    Aura const* frenzy =
        biter->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_BQL_FRENZIED_BLOODTHIRST, biter));
    return frenzy ? frenzy->GetDuration() : -1;
}

int32 WalkMs(Player* biter, float distance)
{
    float const speed = biter->GetSpeed(MOVE_RUN);
    return speed > 0.0f ? static_cast<int32>(std::max(0.0f, distance - BITE_REACH) / speed * IN_MILLISECONDS) : -1;
}

bool ReachesInFrenzy(Player* biter, float distance, int32 slackMs)
{
    int32 const left = FrenzyLeftMs(biter);
    int32 const walk = WalkMs(biter, distance);
    return left >= 0 && walk >= 0 && left >= walk + slackMs;
}

int32 MaxDurationMs(uint32 spellId, Player* member)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(spellId, member));
    return info ? info->GetMaxDuration() : 0;
}

uint32 AirSpreadEndMs(BqlState const& st, Creature* queen, uint32 now)
{
    if (Aura const* whirl = queen->GetAura(SPELL_BQL_BLOODBOLT_WHIRL))
        return now + static_cast<uint32>(std::max(whirl->GetDuration(), 0)) + BQL_WHIRL_TAIL_MS;

    if (st.whirlSeen)
        return st.whirlLastMs + BQL_WHIRL_TAIL_MS;

    return st.centerSinceMs + BQL_AIR_SPREAD_MS;
}

BiteHold HoldFor(BqlState const& st, Player* biter, Player* target, Creature* queen, uint32 now)
{
    if (IsCarrier(biter) || biter->HasAura(SPELL_BQL_PACT))
        return BiteHold::None;

    int32 const left = FrenzyLeftMs(biter);
    int32 const walk = WalkMs(biter, biter->GetExactDist2d(target));
    int32 const room = left - walk - BITE_WALK_SLACK_MS - BITE_HOLD_MARGIN_MS;
    if (left < 0 || walk < 0 || room <= 0)
        return BiteHold::None;

    if (IsAirSpread(st))
        return static_cast<int32>(AirSpreadEndMs(st, queen, now) - now) <= room ? BiteHold::Air : BiteHold::None;

    if (!st.pullMs || !st.nextCenterMs || getMSTimeDiff(st.pullMs, st.nextCenterMs) >= BQL_BERSERK_MS)
        return BiteHold::None;

    int32 const essence = MaxDurationMs(SPELL_BQL_ESSENCE, biter);
    int32 const frenzy = MaxDurationMs(SPELL_BQL_FRENZIED_BLOODTHIRST, biter);
    int32 const toAir = static_cast<int32>(st.nextCenterMs - now);
    int32 const pairWait = frenzy - PAIR_WALK_MS - BITE_WALK_SLACK_MS - BITE_HOLD_MARGIN_MS;
    int32 const waitsOutAir = toAir + static_cast<int32>(BQL_AIR_SPREAD_MS) - pairWait;
    auto const clearOfAir = [&](int32 pairFrenzyIn)
    { return pairFrenzyIn + PAIR_WALK_MS <= toAir || pairFrenzyIn >= waitsOutAir; };

    int32 const biteNow = walk + essence;
    return !clearOfAir(biteNow) && clearOfAir(biteNow + room) ? BiteHold::Chain : BiteHold::None;
}

void UpdateBiteHold(BqlState& st, Player* bot, Player* biter, Creature* queen, uint32 now)
{
    auto const itr = st.bite.find(biter->GetGUID());
    Player* target = itr != st.bite.end() ? ObjectAccessor::GetPlayer(*bot, itr->second) : nullptr;
    BiteHold hold = target ? HoldFor(st, biter, target, queen, now) : BiteHold::None;
    if (hold == BiteHold::Chain && st.biteChainOff.count(biter->GetGUID()))
        hold = BiteHold::None;

    if (hold == BiteHold::None)
    {
        st.biteHold.erase(biter->GetGUID());
        if (target)
            st.biteChainOff.insert(biter->GetGUID());
    }
    else
        st.biteHold[biter->GetGUID()] = static_cast<uint8>(hold);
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
           !IsMindControlled(member) && !IsCarrier(member) && !member->IsImmunedToDamage(SPELL_SCHOOL_MASK_NORMAL);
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

    std::vector<ObjectGuid> released;
    for (auto const& entry : st.biteHold)
        if (!biterByGuid.count(entry.first))
            released.push_back(entry.first);

    for (ObjectGuid const& guid : released)
        st.biteHold.erase(guid);

    for (auto itr = st.biteChainOff.begin(); itr != st.biteChainOff.end();)
        itr = biterByGuid.count(*itr) ? std::next(itr) : st.biteChainOff.erase(itr);

    uint32 const now = getMSTime();
    for (Player* biter : biters)
        UpdateBiteHold(st, bot, biter, queen, now);
}

bool IsBiteTargetWaiting(BqlState const& st, Player* target, bool waiting)
{
    for (auto const& [biterGuid, held] : st.bite)
    {
        if (held != target->GetGUID() || st.biteHold.count(biterGuid))
            continue;

        Player* biter = ObjectAccessor::GetPlayer(*target, biterGuid);
        if (biter && IccSameInstance(target, biter) && biter->IsAlive() && IsFrenzied(biter) &&
            (waiting || target->GetExactDist2d(biter) > BITE_REACH))
            return true;
    }

    return false;
}

bool IsBqlBiting(PlayerbotAI* botAI) { return IsBqlLive(botAI) && IsBiteDue(botAI->GetBot()); }

Player* GetBqlBiteTarget(PlayerbotAI* botAI)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    Player* bot = botAI->GetBot();
    if (!st || !IsFrenzied(bot) || st->biteHold.count(bot->GetGUID()))
        return nullptr;

    auto const itr = st->bite.find(bot->GetGUID());
    Player* target = itr != st->bite.end() ? ObjectAccessor::GetPlayer(*bot, itr->second) : nullptr;
    return target && IccSameInstance(bot, target) && BiteCandidate(*st, target, queen->GetVictim()) ? target : nullptr;
}

bool IsBqlBiteRush(Player* biter, Player* target)
{
    return FrenzyLeftMs(biter) >= 0 && !ReachesInFrenzy(biter, biter->GetExactDist2d(target), BITE_RUSH_SLACK_MS);
}
}
