/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenBaiters.h"
#include "Creature.h"
#include "FourHorsemenSpread.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDifficulty.h"
#include "Timer.h"
#include <algorithm>
#include <array>
#include <tuple>

namespace NaxxFourHorsemen
{
namespace
{
constexpr Point LADY_PLACE = {2490.0f, -2940.0f};
constexpr Point SIR_PLACE = {2510.0f, -2918.0f};
constexpr Point BOTH_PLACE = {2500.0f, -2929.0f};
constexpr std::array<Point, 2> STAGE_PLACES = {{{2527.0f, -2999.0f}, {2568.0f, -2945.0f}}};
constexpr uint32 SWAP_MARKS = 3;

enum class BaitRank : uint8
{
    FirstHealer,
    FirstPaladin,
    ShadowPriest,
    BalanceDruid,
    Warlock,
    Ranged,
    Healer,
    PaladinHealer,
    Melee
};

BaitRank RankOf(Player* member, bool healerFirst)
{
    if (PlayerbotAI::IsHeal(member))
    {
        if (member->getClass() == CLASS_PALADIN)
            return healerFirst ? BaitRank::FirstPaladin : BaitRank::PaladinHealer;

        return healerFirst ? BaitRank::FirstHealer : BaitRank::Healer;
    }

    if (!PlayerbotAI::IsRanged(member))
        return BaitRank::Melee;

    switch (member->getClass())
    {
        case CLASS_PRIEST:
            return BaitRank::ShadowPriest;
        case CLASS_DRUID:
            return BaitRank::BalanceDruid;
        case CLASS_WARLOCK:
            return BaitRank::Warlock;
        default:
            return BaitRank::Ranged;
    }
}

bool WantsHealer(Player* bot, Player* partner)
{
    if (!partner || PlayerbotAI::IsHeal(partner) || IsRaid25Man(bot))
        return false;

    std::vector<Player*> const raid = LivingRaiders(bot);
    return std::count_if(raid.begin(), raid.end(), [](Player* member) { return PlayerbotAI::IsHeal(member); }) > 1;
}

Player* NextBaiter(Player* bot, Player* partner)
{
    bool const healerFirst = WantsHealer(bot, partner);
    return Lowest(LivingRaiders(bot),
                  [=](Player* member)
                  { return member != partner && IsDutyBot(member) && !PlayerbotAI::IsTank(member); },
                  [=](Player* member) { return std::make_tuple(RankOf(member, healerFirst), member->GetGUID()); });
}

Player* StartBaiter(Player* bot, std::size_t seat)
{
    Player* first = NextBaiter(bot, nullptr);
    return seat ? NextBaiter(bot, first) : first;
}

Player* BaiterAt(HorsemenState const& state, Player* bot, std::size_t seat)
{
    Player* baiter = ObjectAccessor::GetPlayer(*bot, state.Baiter(seat).Get());
    return baiter && baiter->IsAlive() && IsDutyBot(baiter) ? baiter : nullptr;
}

Creature* BaitAt(HorsemenState const& state, FightView const& view, std::size_t seat, uint32 turn)
{
    Creature* lady = state.baitLady ? view.lady : nullptr;
    Creature* sir = state.baitSir ? view.sir : nullptr;
    if (lady && sir)
        return (turn + seat) % 2 ? sir : lady;

    return lady ? lady : sir;
}

bool NeedsBait(HorsemenState const& state, Player* bot, Creature* boss, bool raidIsDue)
{
    if (!boss)
        return false;

    Player* holder = HeldBy(boss);
    if (holder && !IsDutyBot(holder) && InShotReach(holder, boss))
        return false;

    std::vector<Player*> const raid = LivingRaiders(bot);
    return !raidIsDue || std::none_of(raid.begin(), raid.end(),
                                      [&](Player* member)
                                      {
                                          return !SeatOf(state, member) && !state.resting.count(member->GetGUID()) &&
                                                 InShotReach(member, boss);
                                      });
}

void FillSeats(HorsemenState& state, Player* bot)
{
    bool const starts = state.fightStartMs == state.refreshedMs;
    for (std::size_t seat = 0; seat < BAITERS; ++seat)
    {
        if (BaiterAt(state, bot, seat))
            continue;

        Player* next = NextBaiter(bot, BaiterAt(state, bot, 1 - seat));
        state.Baiter(seat) = next ? next->GetGUID() : ObjectGuid::Empty;
        if (next && !starts)
            state.filler = next->GetGUID();
    }
}

bool FillerArrived(HorsemenState const& state, Player* bot)
{
    Player* filler = ObjectAccessor::GetPlayer(*bot, state.filler.Get());
    std::optional<std::size_t> const seat = filler ? SeatOf(state, filler) : std::nullopt;
    Creature* bait = seat ? BaitAt(state, ViewOf(bot), *seat, state.turn) : nullptr;
    return !bait || InShotReach(filler, bait);
}

uint32 WorstMarks(HorsemenState const& state, Player* bot, uint32 turn)
{
    uint32 worst = 0;
    for (std::size_t seat = 0; seat < BAITERS; ++seat)
        if (Player* baiter = BaiterAt(state, bot, seat))
            worst = std::max(worst, MarksOf(baiter, BaitAt(state, ViewOf(bot), seat, turn)));

    return worst;
}

bool SwapDue(HorsemenState const& state, Player* bot)
{
    if (!state.baitLady || !state.baitSir || state.filler.Get() || !BaiterAt(state, bot, 0) || !BaiterAt(state, bot, 1))
        return false;

    uint32 const now = WorstMarks(state, bot, state.turn);
    return now >= SWAP_MARKS && WorstMarks(state, bot, state.turn + 1) < now;
}

bool HoldsBoth(HorsemenState const& state, Player* bot, std::size_t seat)
{
    ObjectGuid const partner = state.Baiter(1 - seat).Get();
    return state.baitLady && state.baitSir && (!partner || state.filler.Get() == partner) &&
           state.filler.Get() != bot->GetGUID();
}
}

std::optional<std::size_t> SeatOf(HorsemenState const& state, Player const* player)
{
    for (std::size_t seat = 0; seat < BAITERS; ++seat)
        if (state.Baiter(seat).Get() == player->GetGUID())
            return seat;

    return std::nullopt;
}

Creature* BaitOf(Player* bot)
{
    HorsemenState const& state = HorsemenStateOf(bot);
    std::optional<std::size_t> const seat = SeatOf(state, bot);
    return seat ? BaitAt(state, ViewOf(bot), *seat, state.turn) : nullptr;
}

std::optional<Stand> BaitPlace(Player* bot)
{
    HorsemenState const& state = HorsemenStateOf(bot);
    Creature* bait = BaitOf(bot);
    if (!bait || state.resting.count(bot->GetGUID()))
        return std::nullopt;

    std::size_t const seat = *SeatOf(state, bot);
    if (HoldsBoth(state, bot, seat))
        return OnFloor(BOTH_PLACE, STAND_TOLERANCE, true);

    if (bait == ViewOf(bot).lady)
        return OnFloor(LADY_PLACE, STAND_TOLERANCE, true);

    return OnFloor(state.baitLady ? SIR_PLACE : HolderPlace(seat), STAND_TOLERANCE, true);
}

bool IsHeldByAnother(HorsemenState const& state, Player* member, Creature* boss)
{
    std::vector<Player*> const raid = LivingRaiders(member);
    return std::any_of(raid.begin(), raid.end(),
                       [&](Player* other)
                       {
                           return other != member && !state.resting.count(other->GetGUID()) &&
                                  InShotReach(other, boss);
                       });
}

std::optional<Stand> StagePlace(Player* bot)
{
    Player* tank = bot->IsInCombat() ? nullptr : TankAt(TanksOf(bot, nullptr), 0);
    if (!tank || !tank->IsInMap(bot) || !InRoom(tank))
        return std::nullopt;

    for (std::size_t seat = 0; seat < STAGE_PLACES.size(); ++seat)
        if (StartBaiter(bot, seat) == bot)
            return OnFloor(STAGE_PLACES[seat]);

    return std::nullopt;
}

bool Staged(Player* bot) { return StagePlace(bot).has_value(); }

void UpdateBaiters(HorsemenState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    state.baitLady = NeedsBait(state, bot, view.lady, view.stage != Stage::Front);
    state.baitSir = NeedsBait(state, bot, view.sir, view.stage == Stage::Zeliek);
    FillSeats(state, bot);
    if (state.filler.Get() && FillerArrived(state, bot))
        state.filler = ObjectGuid::Empty;

    if (SwapDue(state, bot))
        state.turn = state.turn + 1;
}
}
