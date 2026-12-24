/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenBites.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "BloodQueenPact.h"
#include "BloodQueenShadows.h"
#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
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
constexpr float BITE_MEET = 2.5f;
static_assert(BITE_MEET < BITE_REACH, "a target beside its biter has to stand in its bite's reach");
constexpr float BITE_SWAP_GAIN = 2.0f;
constexpr int32 BITE_SETTLE_MS = 8000;
constexpr int32 BITE_CALL_MS = 1000;
constexpr int32 BITE_CUT_MS = 500;
constexpr float BITE_AIM_NEAR = 5.0f;
constexpr float BITE_AIM_STEP = 2.0f;
constexpr float BITE_AIM_RISE = 2.5f;
constexpr int32 BITE_WALK_SLACK_MS = 1500;
constexpr int32 BITE_RUSH_SLACK_MS = 2500;
constexpr int32 BITE_HOLD_MARGIN_MS = 1000;

enum class BiteHold : uint8
{
    None = 0,
    Air = 1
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

int32 EssenceLeftMs(Player* member)
{
    for (uint32 essence : {SPELL_BQL_ESSENCE, SPELL_BQL_ESSENCE_BITTEN})
        if (Aura const* aura = member->GetAura(sSpellMgr->GetSpellIdForDifficulty(essence, member)))
            return aura->GetDuration();

    return -1;
}

int32 FrenzyInMs(Player* member) { return IsFrenzied(member) ? 0 : EssenceLeftMs(member); }

int32 BiteLeftMs(Player* biter)
{
    uint32 const spellId = sSpellMgr->GetSpellIdForDifficulty(SPELL_BQL_FRENZIED_BLOODTHIRST, biter);
    if (Aura const* frenzy = biter->GetAura(spellId))
        return frenzy->GetDuration();

    int32 const essence = EssenceLeftMs(biter);
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    return essence >= 0 && info ? essence + info->GetMaxDuration() : -1;
}

int32 WalkMs(Player* walker, float distance)
{
    float const speed = walker->GetSpeed(MOVE_RUN);
    return speed > 0.0f ? static_cast<int32>(std::max(0.0f, distance - BITE_REACH) / speed * IN_MILLISECONDS) : -1;
}

bool ReachesInFrenzy(Player* biter, float distance, int32 slackMs)
{
    int32 const left = BiteLeftMs(biter);
    int32 const walk = WalkMs(biter, distance);
    return left >= 0 && walk >= 0 && left >= walk + slackMs;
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

    int32 const left = BiteLeftMs(biter);
    int32 const walk = WalkMs(biter, biter->GetExactDist2d(target));
    int32 const room = left - walk - BITE_WALK_SLACK_MS - BITE_HOLD_MARGIN_MS;
    if (left < 0 || walk < 0 || room <= 0 || !IsAirSpread(st))
        return BiteHold::None;

    return static_cast<int32>(AirSpreadEndMs(st, queen, now) - now) <= room ? BiteHold::Air : BiteHold::None;
}

void UpdateBiteHold(BqlState& st, Player* bot, Player* biter, Creature* queen, uint32 now)
{
    auto const itr = st.bite.find(biter->GetGUID());
    Player* target = itr != st.bite.end() ? ObjectAccessor::GetPlayer(*bot, itr->second) : nullptr;
    BiteHold const hold = target ? HoldFor(st, biter, target, queen, now) : BiteHold::None;
    if (hold == BiteHold::None)
        st.biteHold.erase(biter->GetGUID());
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

bool BitesSoon(Player* member)
{
    int32 const wait = FrenzyInMs(member);
    return wait >= 0 && wait <= BITE_SETTLE_MS;
}

Player* TargetOf(BqlState const& st, Player* biter)
{
    auto const itr = st.bite.find(biter->GetGUID());
    return itr != st.bite.end() ? ObjectAccessor::GetPlayer(*biter, itr->second) : nullptr;
}

void SwapFarTargets(BqlState& st, std::vector<Player*> const& biters)
{
    std::vector<Player*> open;
    std::vector<Player*> targets;
    for (Player* biter : biters)
        if (Player* target = IsFrenzied(biter) ? nullptr : TargetOf(st, biter))
            if (!st.biteCall.count(target->GetGUID()))
            {
                open.push_back(biter);
                targets.push_back(target);
            }

    for (bool swapped = true; swapped;)
    {
        swapped = false;
        for (size_t i = 0; i < open.size(); ++i)
            for (size_t j = i + 1; j < open.size(); ++j)
            {
                float const held = open[i]->GetExactDist2d(targets[i]) + open[j]->GetExactDist2d(targets[j]);
                float const crossed = open[i]->GetExactDist2d(targets[j]) + open[j]->GetExactDist2d(targets[i]);
                if (crossed + BITE_SWAP_GAIN > held)
                    continue;

                std::swap(targets[i], targets[j]);
                swapped = true;
            }
    }

    for (size_t i = 0; i < open.size(); ++i)
        st.bite[open[i]->GetGUID()] = targets[i]->GetGUID();
}

bool WalksToBiter(BqlState const& st, Player* target)
{
    TankRole const role = RoleOf(st, target);
    return IsDutyBot(target) && role != TankRole::Main && role != TankRole::Mirror;
}

int32 MeetSpareMs(Player* biter, Player* target)
{
    return FrenzyInMs(biter) - std::max(WalkMs(target, target->GetExactDist2d(biter)), 0);
}

void CallTargets(BqlState& st, std::vector<Player*> const& biters)
{
    std::unordered_set<ObjectGuid> called;
    for (Player* biter : biters)
    {
        Player* target = TargetOf(st, biter);
        if (!target || !WalksToBiter(st, target) || IsCarrier(biter) || st.biteHold.count(biter->GetGUID()))
            continue;

        if (st.biteCall.count(target->GetGUID()) || MeetSpareMs(biter, target) <= BITE_CALL_MS)
            called.insert(target->GetGUID());
    }

    std::vector<ObjectGuid> released;
    for (ObjectGuid const& guid : st.biteCall)
        if (!called.count(guid))
            released.push_back(guid);

    for (ObjectGuid const& guid : released)
        st.biteCall.erase(guid);

    for (ObjectGuid const& guid : called)
        st.biteCall.insert(guid);
}

void BreakMeetCasts(BqlState const& st, std::vector<Player*> const& biters)
{
    for (Player* biter : biters)
    {
        Player* target = TargetOf(st, biter);
        if (!target || !IsBiteCalled(st, target) || !target->IsMovementPreventedByCasting() ||
            MeetSpareMs(biter, target) > BITE_CUT_MS)
            continue;

        PlayerbotAI* targetAI = GET_PLAYERBOT_AI(target);
        Position spot;
        if (!targetAI || !GetBqlBiteMeet(targetAI, spot))
            continue;

        bool blocked = false;
        GetBqlWalkVia(targetAI, spot, nullptr, &blocked);
        if (!blocked)
            targetAI->RequestSpellInterrupt();
    }
}

Player* BiterOf(BqlState const& st, Player* target)
{
    for (auto const& [biterGuid, held] : st.bite)
        if (held == target->GetGUID())
        {
            Player* biter = ObjectAccessor::GetPlayer(*target, biterGuid);
            return biter && biter->IsAlive() && IccSameInstance(target, biter) ? biter : nullptr;
        }

    return nullptr;
}

Position BesideOffVictim(Player* other, Creature* queen)
{
    Unit* victim = queen ? queen->GetVictim() : nullptr;
    if (!victim || victim == other || other->GetExactDist2d(victim) > BITE_AIM_NEAR)
        return other->GetPosition();

    float const away = victim->GetAngle(other);
    float const x = other->GetPositionX() + BITE_AIM_STEP * std::cos(away);
    float const y = other->GetPositionY() + BITE_AIM_STEP * std::sin(away);
    float const z = other->GetMapHeight(x, y, other->GetPositionZ() + 2.0f);
    if (z <= INVALID_HEIGHT || std::fabs(z - other->GetPositionZ()) >= BITE_AIM_RISE)
        return other->GetPosition();

    return Position(x, y, z);
}
}

void AssignBites(BqlState& st, Player* bot, std::vector<Player*> const& members, Creature* queen)
{
    Unit* victim = queen->GetVictim();
    std::vector<Player*> biters;
    std::unordered_map<ObjectGuid, Player*> biterByGuid;
    for (Player* member : members)
        if (BitesSoon(member))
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

    SwapFarTargets(st, biters);

    uint32 const now = getMSTime();
    for (Player* biter : biters)
        UpdateBiteHold(st, bot, biter, queen, now);

    CallTargets(st, biters);
    BreakMeetCasts(st, biters);
}

bool IsBiteCalled(BqlState const& st, Player* target) { return st.biteCall.count(target->GetGUID()); }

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

bool IsBqlBiteCalled(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    return st && IsBiteCalled(*st, botAI->GetBot());
}

bool GetBqlBiteMeet(PlayerbotAI* botAI, Position& spot)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    Player* bot = botAI->GetBot();
    Player* biter = st && IsBiteCalled(*st, bot) && !IsPactWalker(bot) ? BiterOf(*st, bot) : nullptr;
    if (!biter || bot->GetExactDist2d(biter) <= BITE_MEET)
        return false;

    spot = st->pactPlaced && IsPactWalker(biter) ? PactMeeting(*st, bot) : BesideOffVictim(biter, queen);
    return bot->GetExactDist2d(spot) > BITE_MEET;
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
    return BiteLeftMs(biter) >= 0 && !ReachesInFrenzy(biter, biter->GetExactDist2d(target), BITE_RUSH_SLACK_MS);
}

Position GetBqlBiteAim(PlayerbotAI* botAI, Player* target)
{
    Creature* queen = nullptr;
    LiveState(botAI, &queen);
    return BesideOffVictim(target, queen);
}
}
