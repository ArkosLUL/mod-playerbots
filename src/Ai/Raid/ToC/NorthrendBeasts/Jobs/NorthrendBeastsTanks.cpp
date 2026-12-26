/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NorthrendBeastsTanks.h"

#include <algorithm>
#include <utility>

#include "Group.h"
#include "NorthrendBeastsState.h"
#include "ObjectAccessor.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr std::array<char const*, DUTY_COUNT> DUTY_NAMES = {"none",       "gormok", "icehowl",
                                                            "wormmobile", "swap",   "wormstationary"};

BeastsTankDuty DutyWith(std::array<ObjectGuid, DUTY_COUNT> const& guids, ObjectGuid const& guid)
{
    auto const at = std::ranges::find(guids, guid);
    return at != guids.end() ? static_cast<BeastsTankDuty>(at - guids.begin()) : NO_DUTY;
}

BeastsTankDuty ReadDuty(Player* bot)
{
    BeastsState const* state = FreshPart(bot, &BeastsFight::beasts);
    if (!state)
        return NO_DUTY;

    BeastsTankDuty const duty = DutyWith(state->holder, bot->GetGUID());
    if (RaidObs::Active() && ViewOf(bot).tank)
    {
        std::string note = DUTY_NAMES[duty];
        if (duty != NO_DUTY)
            note += " " + RaidObs::DescribeAssignment(state->dutyBeast[duty]);
        NoteDerived(bot, "nb.tank", note);
    }
    return duty;
}
}

std::vector<Player*> GetBeastsTankRoster(Player* bot)
{
    if (!bot)
        return {};

    ObjectGuid flagged;
    if (Group* group = bot->GetGroup())
    {
        auto const& slots = group->GetMemberSlots();
        auto const slot = std::ranges::find_if(slots, [](auto const& member)
                                               { return member.flags & MEMBER_FLAG_MAINTANK; });
        if (slot != slots.end())
            flagged = slot->guid;
    }

    std::vector<Player*> roster = Fighters(bot);
    std::erase_if(roster, [](Player* member) { return !AiOf(member) || !IsBeastsTank(member); });
    std::ranges::sort(roster, {}, [&flagged](Player* tank)
                      { return std::pair(tank->GetGUID() != flagged, tank->GetGUID().GetRawValue()); });
    return roster;
}

void DealDuties(Player* bot, BeastsState& state, std::array<Creature*, DUTY_COUNT> const& beasts)
{
    auto const holds = [&state](Player* tank) { return DutyWith(state.holder, tank->GetGUID()) != NO_DUTY; };
    auto const gather = [bot] { return GetBeastsTankRoster(bot); };
    state.holder.fill(ObjectGuid::Empty);
    for (std::size_t duty = HOLD_GORMOK; duty < DUTY_COUNT; ++duty)
        if (Player* tank = beasts[duty] ? HeldBy(beasts[duty]) : nullptr; IsBeastsTank(tank) && !holds(tank))
            state.holder[duty] = tank->GetGUID();

    std::optional<std::vector<Player*>> roster;
    for (std::size_t duty = HOLD_GORMOK; duty < DUTY_COUNT; ++duty)
    {
        if (!beasts[duty] || state.holder[duty])
            continue;

        std::vector<Player*> const& tanks = Once(roster, gather);
        if (auto const free = std::ranges::find_if_not(tanks, holds); free != tanks.end())
        {
            state.holder[duty] = (*free)->GetGUID();
            continue;
        }

        for (std::size_t lower = DUTY_COUNT - 1; lower > duty && !state.holder[duty]; --lower)
            if (Among(tanks, state.holder[lower]))
                state.holder[duty] = std::exchange(state.holder[lower], ObjectGuid::Empty);
    }
}

BeastsTankDuty DutyOf(Player* bot)
{
    return Once(ViewOf(bot).duty, [bot] { return ReadDuty(bot); });
}

Player* HolderOf(Player* bot, BeastsTankDuty duty)
{
    BeastsState const* state = FreshPart(bot, &BeastsFight::beasts);
    return state ? ObjectAccessor::GetPlayer(bot->GetMap(), state->holder[duty]) : nullptr;
}

Creature* BeastOf(Player* bot, BeastsTankDuty duty)
{
    BeastsState const* state = FreshPart(bot, &BeastsFight::beasts);
    return state ? EngagedCreature(bot, state->dutyBeast[duty]) : nullptr;
}

BeastsTankDuty DutyOfBeast(Player* bot, Unit* beast)
{
    BeastsState const* state = beast ? FreshPart(bot, &BeastsFight::beasts) : nullptr;
    return state ? DutyWith(state->dutyBeast, beast->GetGUID()) : NO_DUTY;
}
}
