/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionRoles.h"

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <utility>

#include "AiFactory.h"
#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
using RsHalionPlan::Fixed;
using RsHalionPlan::IsInsideDuty;
using RsHalionPlan::Kind;
using RsHalionPlan::Member;

constexpr uint32 HUMAN_HOLD_MS = 3000;
constexpr std::size_t DAMAGE_INSIDE_FLOOR = 2;
constexpr uint32 SPELL_BLOODLUST = 2825;
constexpr uint32 SPELL_HEROISM = 32182;

uint32 TankRank(Player* player)
{
    if (PlayerbotAI::IsMainTank(player))
        return 0;

    for (uint8 index = 0; index < 4; ++index)
        if (PlayerbotAI::IsAssistTankOfIndex(player, index, true))
            return index + 1u;

    return 10;
}

uint32 HealerRank(Player* player)
{
    switch (player->getClass())
    {
        case CLASS_PALADIN:
            return RsHalionPlan::BEACON_HEALER;
        case CLASS_PRIEST:
            return AiFactory::GetPlayerSpecTab(player) == PRIEST_TAB_DISCIPLINE ? RsHalionPlan::SHIELD_HEALER : 2;
        case CLASS_SHAMAN:
            return 3;
        default:
            return 4;
    }
}

uint32 DamageRank(Player* player)
{
    switch (player->getClass())
    {
        case CLASS_WARRIOR:
        case CLASS_PALADIN:
            return 0;
        case CLASS_SHAMAN:
            return PlayerbotAI::IsRanged(player) ? 2 : 0;
        case CLASS_ROGUE:
        case CLASS_DEATH_KNIGHT:
            return 1;
        case CLASS_DRUID:
            return PlayerbotAI::IsRanged(player) ? 2 : 1;
        case CLASS_PRIEST:
            return 2;
        case CLASS_HUNTER:
            return 3;
        default:
            return 4;
    }
}

bool WearsPlate(Player* player)
{
    return player->getClass() == CLASS_WARRIOR || player->getClass() == CLASS_PALADIN ||
           player->getClass() == CLASS_DEATH_KNIGHT;
}

bool CanStandIn(Player* player)
{
    return IsDutyBot(player) && WearsPlate(player) && !IsTankPlayer(player) && !IsHealer(player);
}

bool CanLust(Player* player)
{
    return IsDutyBot(player) && (player->HasSpell(SPELL_BLOODLUST) || player->HasSpell(SPELL_HEROISM));
}

bool IsTankJob(Duty duty)
{
    return duty == Duty::PhysicalTank || duty == Duty::TwilightTank || duty == Duty::EmberTank;
}

HalionRealm RealmOfJob(HalionState const& state, Duty job)
{
    return job == Duty::TwilightTank && state.stage != HalionStage::Physical ? HalionRealm::Twilight
                                                                            : HalionRealm::Physical;
}

Member Describe(HalionState const& state, Player* player, bool both)
{
    Member member;
    member.kind = IsTankPlayer(player) ? Kind::Tank : IsHealer(player) ? Kind::Healer : Kind::Damage;
    member.rank = member.kind == Kind::Tank     ? TankRank(player)
                  : member.kind == Kind::Healer ? HealerRank(player)
                                                : DamageRank(player);
    member.standIn = CanStandIn(player) ? player->GetMaxHealth() : 0;
    member.lust = CanLust(player);
    if (!both)
        return member;

    Duty const duty = DutyOf(state, player);
    member.held = IsTankJob(duty) ? duty : Duty::None;
    if (RealmOf(player) == HalionRealm::Physical)
        member.fixed = Fixed::Outside;
    else if (!IsDutyBot(player))
        member.fixed = Fixed::Inside;

    return member;
}

std::size_t CountDuty(HalionState const& state, std::vector<Player*> const& members, Duty duty)
{
    return static_cast<std::size_t>(std::count_if(members.begin(), members.end(), [&](Player* member)
                                                  { return DutyOf(state, member) == duty; }));
}

std::vector<Player*> InOrder(std::vector<Player*> members)
{
    std::sort(members.begin(), members.end(), [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); });
    return members;
}

std::vector<Duty> SplitOf(HalionState const& state, Player* bot, std::vector<Player*> const& order, bool both)
{
    std::vector<Member> sheet;
    for (Player* player : order)
        sheet.push_back(Describe(state, player, both));

    return RsHalionPlan::Split(sheet, SizeOf(bot));
}

void DealDuties(HalionState& state, Player* bot, std::vector<Player*> const& members)
{
    bool const both = state.stage == HalionStage::Both;
    std::vector<Player*> const order = InOrder(members);
    std::vector<Duty> const dealt = SplitOf(state, bot, order, both);
    for (std::size_t i = 0; i < order.size(); ++i)
        state.duty.Set(order[i]->GetGUID(), dealt[i]);

    state.splitFor = state.stage;
    state.healersPlanned = CountDuty(state, members, Duty::InsideHealer);
    state.damagePlanned = CountDuty(state, members, Duty::InsideDamage);
}

void PickStayHealer(HalionState& state, Player* bot, std::vector<Player*> const& members)
{
    std::vector<Player*> const order = InOrder(members);
    std::vector<Member> sheet;
    std::vector<Duty> duty;
    for (Player* player : order)
    {
        sheet.push_back(Describe(state, player, false));
        duty.push_back(DutyOf(state, player));
    }

    std::size_t const pick = SizeOf(bot).big ? RsHalionPlan::StaysOut(sheet, duty) : order.size();
    state.stayHealer = pick < order.size() ? order[pick]->GetGUID() : ObjectGuid::Empty;
}

void ForgetFallen(HalionState& state, Player* bot)
{
    std::vector<ObjectGuid> fallen;
    for (auto const& [guid, duty] : state.duty)
        if (!PlayerOf(bot, guid) && (state.stage == HalionStage::Both || IsTankJob(duty)))
            fallen.push_back(guid);

    for (ObjectGuid const& guid : fallen)
        state.duty.erase(guid);
}

Player* BestOf(std::vector<Player*> const& members, std::function<bool(Player*)> const& fits,
               std::function<bool(Player*, Player*)> const& better)
{
    Player* best = nullptr;
    for (Player* member : members)
        if (fits(member) && (!best || better(member, best)))
            best = member;

    return best;
}

Player* NextTank(HalionState const& state, Player* bot, std::vector<Player*> const& members, Duty job)
{
    HalionRealm const realm = RealmOfJob(state, job);
    auto const closer = [realm](Player* a, Player* b)
    {
        return std::make_pair(RealmOf(a) != realm, TankRank(a)) < std::make_pair(RealmOf(b) != realm, TankRank(b));
    };

    if (Player* spare = BestOf(
            members, [&](Player* member) { return IsTankPlayer(member) && !IsTankJob(DutyOf(state, member)); },
            closer))
        return spare;

    bool const idleNow = job == Duty::PhysicalTank ? state.stage == HalionStage::Twilight
                                                   : state.stage == HalionStage::Physical;
    if (idleNow || (job == Duty::EmberTank && state.stage != HalionStage::Both))
        return nullptr;

    if (job != Duty::EmberTank)
    {
        if (Player* ember = HolderOf(state, bot, Duty::EmberTank))
            return ember;

        Duty const idle = job == Duty::PhysicalTank ? Duty::TwilightTank : Duty::PhysicalTank;
        if (state.stage != HalionStage::Both)
            if (Player* other = HolderOf(state, bot, idle))
                return other;
    }

    auto const sturdier = [realm](Player* a, Player* b)
    {
        return std::make_pair(RealmOf(a) == realm, a->GetMaxHealth()) >
               std::make_pair(RealmOf(b) == realm, b->GetMaxHealth());
    };
    return BestOf(
        members, [&](Player* member) { return CanStandIn(member) && !IsTankJob(DutyOf(state, member)); }, sturdier);
}

void TendTanks(HalionState& state, Player* bot, std::vector<Player*> const& members)
{
    std::vector<Duty> jobs = state.stage == HalionStage::Twilight
                                 ? std::vector<Duty>{Duty::TwilightTank, Duty::PhysicalTank}
                                 : std::vector<Duty>{Duty::PhysicalTank, Duty::TwilightTank};
    if (SizeOf(bot).big && SizeOf(bot).heroic)
        jobs.push_back(Duty::EmberTank);

    for (Duty const job : jobs)
        if (!HolderOf(state, bot, job))
            if (Player* next = NextTank(state, bot, members, job))
                state.duty.Set(next->GetGUID(), job);
}

void FollowHumanTank(HalionState& state, Player* bot, HalionDragon const& dragon, Duty job, uint32 now)
{
    Player* human = dragon.active ? PlayerOf(bot, dragon.victim) : nullptr;
    if (!human || IsDutyBot(human) || !IsTankPlayer(human) || DutyOf(state, human) == job ||
        getMSTimeDiff(dragon.victimSinceMs, now) < HUMAN_HOLD_MS)
        return;

    Duty const before = DutyOf(state, human);
    if (Player* holder = HolderOf(state, bot, job))
        state.duty.Set(holder->GetGUID(), before == Duty::None ? Duty::OutsideDamage : before);

    state.duty.Set(human->GetGUID(), job);
}

Duty DutyForReturned(HalionState const& state, Player* bot, std::vector<Player*> const& members, Player* player)
{
    if (IsTankPlayer(player))
        return Duty::OutsideDamage;

    bool const both = state.stage == HalionStage::Both;
    if (IsHealer(player))
    {
        std::size_t const outside = CountDuty(state, members, Duty::OutsideHealer);
        bool const inside = both ? CountDuty(state, members, Duty::InsideHealer) < state.healersPlanned
                                 : outside >= RsHalionPlan::HealersOutside(outside + state.healersPlanned, SizeOf(bot));
        return inside ? Duty::InsideHealer : Duty::OutsideHealer;
    }

    std::size_t const wanted = both ? std::min(DAMAGE_INSIDE_FLOOR, state.damagePlanned) : state.damagePlanned;
    return CountDuty(state, members, Duty::InsideDamage) < wanted ? Duty::InsideDamage : Duty::OutsideDamage;
}

void PlaceReturned(HalionState& state, Player* bot, std::vector<Player*> const& members)
{
    for (Player* member : members)
        if (DutyOf(state, member) == Duty::None)
            state.duty.Set(member->GetGUID(), DutyForReturned(state, bot, members, member));
}

uint32 InsideRank(Player* player)
{
    return player->getClass() == CLASS_DRUID ? 0 : player->getClass() == CLASS_ROGUE ? 1 : 2;
}

void SendOneInside(HalionState& state, Player* bot, std::vector<Player*> const& members)
{
    if (state.sentInside || !state.embersLeft || state.stage != HalionStage::Both || state.burn ||
        state.physicalStep >= RsHalionPlan::STEP_AHEAD || !HolderOf(state, bot, Duty::TwilightTank) ||
        CountDuty(state, members, Duty::OutsideDamage) <= CountDuty(state, members, Duty::InsideDamage) + 1)
        return;

    Player* next = BestOf(
        members,
        [&](Player* member)
        {
            return IsDutyBot(member) && DutyOf(state, member) == Duty::OutsideDamage && !IsTankPlayer(member) &&
                   PlayerbotAI::IsMelee(member) && RealmOf(member) == HalionRealm::Physical;
        },
        [](Player* a, Player* b) { return InsideRank(a) < InsideRank(b); });
    if (!next)
        return;

    state.duty.Set(next->GetGUID(), Duty::InsideDamage);
    state.sentInside = true;
}

bool BelongsInside(HalionState const& state, HalionStage stage, Player const* player)
{
    Duty const duty = DutyOf(state, player);
    switch (stage)
    {
        case HalionStage::Twilight:
            return duty != Duty::PhysicalTank && duty != Duty::EmberTank && player->GetGUID() != state.stayHealer;
        case HalionStage::Both:
            return IsInsideDuty(duty);
        default:
            return false;
    }
}
}

void ForecastLeavers(HalionState& state, Player* bot, std::vector<Player*> const& members)
{
    std::vector<Player*> const order = InOrder(members);
    std::vector<Duty> const dealt = SplitOf(state, bot, order, true);
    state.leavers.clear();
    for (std::size_t i = 0; i < order.size(); ++i)
        if (RealmOf(order[i]) == HalionRealm::Twilight && !IsInsideDuty(dealt[i]))
            state.leavers.insert(order[i]->GetGUID());
}

bool ChangesRealm(HalionState const& state, Player const* player)
{
    if (state.stage == HalionStage::Physical)
        return BelongsInside(state, HalionStage::Twilight, player);

    return state.stage == HalionStage::Twilight && state.leavers.count(player->GetGUID());
}

bool PassTwilightJob(HalionState& state, Player* bot, std::vector<Player*> const& members)
{
    Player* late = HolderOf(state, bot, Duty::TwilightTank);
    if (late)
        state.duty.Set(late->GetGUID(), Duty::InsideDamage);

    std::vector<Player*> others;
    std::copy_if(members.begin(), members.end(), std::back_inserter(others),
                 [late](Player* member) { return member != late; });
    Player* next = NextTank(state, bot, others, Duty::TwilightTank);
    if (!next)
    {
        if (late)
            state.duty.Set(late->GetGUID(), Duty::TwilightTank);
        return false;
    }

    Duty const had = DutyOf(state, next);
    if (late && IsTankJob(had))
        state.duty.Set(late->GetGUID(), had);

    state.duty.Set(next->GetGUID(), Duty::TwilightTank);
    return true;
}

void UpdateRoles(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    ForgetFallen(state, bot);
    bool const due = state.splitFor == HalionStage::None ||
                     (state.stage == HalionStage::Both && state.splitFor != HalionStage::Both);
    if (due)
        DealDuties(state, bot, members);

    PlaceReturned(state, bot, members);
    SendOneInside(state, bot, members);
    TendTanks(state, bot, members);
    FollowHumanTank(state, bot, state.physical, Duty::PhysicalTank, now);
    FollowHumanTank(state, bot, state.twilight, Duty::TwilightTank, now);
    if (due || state.stage == HalionStage::Physical)
        PickStayHealer(state, bot, members);

    bool const nobodyInside = state.stage == HalionStage::Twilight &&
                              std::none_of(members.begin(), members.end(), [&](Player* member)
                                           { return BelongsInside(state, state.stage, member); });
    for (Player* member : members)
        state.side.Set(member->GetGUID(), nobodyInside || BelongsInside(state, state.stage, member)
                                              ? HalionRealm::Twilight
                                              : HalionRealm::Physical);
}
}
