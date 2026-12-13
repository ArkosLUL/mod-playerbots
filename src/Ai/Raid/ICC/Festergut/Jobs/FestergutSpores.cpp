/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutSpores.h"

#include <algorithm>
#include <cmath>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Playerbots.h"
#include "SpellAuras.h"

namespace IccFestergut
{
namespace
{
constexpr float SHIFT_STEP = 0.75f;
constexpr float SHIFT_SEARCH = 12.0f;
constexpr int32 SPORE_BURST_SPREAD_MS = 1000;

void ClearDeal(FgState& state)
{
    state.wave.clear();
    std::vector<ObjectGuid> released;
    for (auto const& [guid, group] : state.carrier.Raw())
        released.push_back(guid);
    for (ObjectGuid const& guid : released)
        state.carrier.erase(guid);
    for (SporeStack& stack : state.stacks)
        stack = SporeStack();
}

bool OnlyCarriersLeft(std::vector<ObjectGuid> const& before, std::vector<ObjectGuid> const& now)
{
    if (before.empty() || now.size() >= before.size() || now.back() != before.back())
        return false;

    return std::all_of(now.begin(), now.end() - 1, [&before](ObjectGuid const& guid)
                       { return std::find(before.begin(), before.end() - 1, guid) != before.end() - 1; });
}

bool SporesRunningOut(std::vector<Player*> const& carriers)
{
    return std::all_of(carriers.begin(), carriers.end(),
                       [](Player* carrier)
                       {
                           Aura const* spore = carrier->GetAura(SPELL_GAS_SPORE);
                           return spore && spore->GetDuration() <= SPORE_BURST_SPREAD_MS;
                       });
}

using SpareRanking = std::tuple<bool, float, ObjectGuid>;

SpareRanking SpareRank(FgState const& state, Player* member, Position const& to, uint8 from)
{
    return std::make_tuple(SeatedOn(state, member, SporeAnchor(state, from)), member->GetExactDist2d(to),
                           member->GetGUID());
}

Player* SpareCarrier(FgState const& state, std::vector<Player*> const& carriers, Unit* holder, Position const& to,
                     uint8 from)
{
    Player* pick = nullptr;
    SpareRanking pickRank;
    for (Player* member : carriers)
    {
        if (!IsDutyBot(member) || member == holder || (from == GROUP_CLOSE && IsTankPlayer(member)))
            continue;

        SpareRanking const rank = SpareRank(state, member, to, from);
        if (!pick || rank < pickRank)
        {
            pick = member;
            pickRank = rank;
        }
    }

    return pick;
}

ObjectGuid GroupAnchorOn(std::vector<Player*> const& carriers, Unit* holder)
{
    Player* human = nullptr;
    bool holderCarries = false;
    for (Player* member : carriers)
    {
        if (member == holder)
            holderCarries = true;
        else if (IsDutyBot(member))
            return ObjectGuid::Empty;
        else if (!human)
            human = member;
    }

    if (holderCarries)
        return holder->GetGUID();

    return human ? human->GetGUID() : ObjectGuid::Empty;
}

Player* AnchorPlayer(Player* bot, ObjectGuid const& on)
{
    Player* player = on.IsEmpty() ? nullptr : ObjectAccessor::GetPlayer(*bot, on);
    return player && player->IsAlive() && IccSameInstance(bot, player) ? player : nullptr;
}

bool FindShiftSpot(Position const& base, Position const* fixed, std::vector<Position> const& impacts, Position& spot)
{
    Position const& centre = fixed ? *fixed : base;
    float const reach = fixed ? FG_SHIFT_REACH : SHIFT_SEARCH;
    bool found = false;
    float best = 0.0f;
    for (uint32 step = 0; static_cast<float>(step) * SHIFT_STEP <= reach; ++step)
    {
        float const radius = static_cast<float>(step) * SHIFT_STEP;
        uint32 const headings = step ? 16 : 1;
        for (uint32 i = 0; i < headings; ++i)
        {
            float const angle = static_cast<float>(i) * static_cast<float>(M_PI) / 8.0f;
            Position const candidate(centre.GetPositionX() + std::cos(angle) * radius,
                                     centre.GetPositionY() + std::sin(angle) * radius,
                                     ICC_FG_BOSS_SPOT.GetPositionZ());
            if (candidate.GetExactDist2d(ICC_FG_BOSS_SPOT) > FG_FLOOR_RADIUS ||
                !ClearOf(candidate, impacts, FG_GOO_CLEARANCE))
                continue;

            float const distance = candidate.GetExactDist2d(base);
            if (!found || distance < best)
            {
                found = true;
                best = distance;
                spot = candidate;
            }
        }
    }

    return found;
}

void UpdateShift(Shift& shift, Position const& base, Unit* fixed, std::vector<Position> const& impacts)
{
    Position const fixedAt = fixed ? fixed->GetPosition() : Position();
    if (shift.on)
    {
        bool const inReach = !fixed || !shift.fixedIn ||
                             shift.spot.GetExactDist2d(fixedAt) <= FG_SPORE_BURST - FG_STAND_PARK;
        if (inReach && ClearOf(shift.spot, impacts, FG_GOO_CLEARANCE))
            return;
    }
    else if (ClearOf(base, impacts, FG_GOO_CLEARANCE + FG_SPORE_RING))
        return;

    Position spot;
    if (fixed && FindShiftSpot(base, &fixedAt, impacts, spot))
        shift = Shift{true, true, spot};
    else if (FindShiftSpot(base, nullptr, impacts, spot))
        shift = Shift{true, !fixed, spot};
    else
        shift = Shift();
}

uint8 ShiftValue(Shift const& shift) { return shift.on ? (shift.fixedIn ? 1 : 2) : 0; }
}

int32 SporeLeftMs(std::vector<Player*> const& members)
{
    int32 left = -1;
    for (Player* member : members)
    {
        Aura const* spore = member->IsAlive() ? member->GetAura(SPELL_GAS_SPORE) : nullptr;
        if (spore)
            left = left < 0 ? spore->GetDuration() : std::min(left, spore->GetDuration());
    }

    return left;
}

void UpdateDeal(FgState& state, Creature* boss, std::vector<Player*> const& members)
{
    std::vector<Player*> carriers;
    for (Player* member : members)
        if (member->HasAura(SPELL_GAS_SPORE))
            carriers.push_back(member);
    std::sort(carriers.begin(), carriers.end(), IccGuidLess());

    if (carriers.empty())
    {
        if (!state.wave.empty() || !state.carrier.empty())
            ClearDeal(state);
        return;
    }

    Unit* holder = boss->GetVictim();
    std::vector<ObjectGuid> wave;
    for (Player* member : carriers)
        wave.push_back(member->GetGUID());
    wave.push_back(holder ? holder->GetGUID() : ObjectGuid::Empty);
    if (wave == state.wave)
        return;

    if (OnlyCarriersLeft(state.wave, wave) && SporesRunningOut(carriers))
    {
        for (auto gone = state.wave.begin(); gone + 1 != state.wave.end(); ++gone)
            if (std::find(wave.begin(), wave.end() - 1, *gone) == wave.end() - 1)
                state.carrier.erase(*gone);

        state.wave = wave;
        return;
    }

    ClearDeal(state);
    state.wave = wave;

    uint8 const groups = state.split ? FG_SPORE_GROUPS : FG_SPORE_GROUPS - 1;
    std::vector<Player*> dealt[FG_SPORE_GROUPS];
    for (Player* member : carriers)
        dealt[SporeGroupOf(state, member) - 1].push_back(member);

    for (uint8 empty = 0; empty < groups; ++empty)
    {
        if (!dealt[empty].empty())
            continue;

        Position const& to = SporeAnchor(state, empty + 1);
        Player* pick = nullptr;
        uint8 from = 0;
        SpareRanking pickRank;
        for (uint8 source = 0; source < groups; ++source)
        {
            uint8 const group = static_cast<uint8>(source + 1);
            Player* spare =
                dealt[source].size() >= 2 ? SpareCarrier(state, dealt[source], holder, to, group) : nullptr;
            if (!spare)
                continue;

            SpareRanking const rank = SpareRank(state, spare, to, group);
            if (!pick || rank < pickRank)
            {
                pick = spare;
                from = source;
                pickRank = rank;
            }
        }

        if (pick)
        {
            dealt[from].erase(std::find(dealt[from].begin(), dealt[from].end(), pick));
            dealt[empty].push_back(pick);
        }
    }

    for (uint8 group = 0; group < groups; ++group)
    {
        for (Player* member : dealt[group])
            state.carrier.Set(member->GetGUID(), group + 1);

        state.stacks[group].carried = !dealt[group].empty();
        state.stacks[group].on = GroupAnchorOn(dealt[group], holder);
    }
}

void UpdateShifts(FgState& state, Player* bot, Creature* boss, std::vector<Position> const& impacts)
{
    for (uint8 group = GROUP_CLOSE; group <= FG_SPORE_GROUPS; ++group)
    {
        SporeStack& stack = state.stacks[group - 1];
        if (state.wave.empty() || !stack.carried)
            continue;

        Player* on = AnchorPlayer(bot, stack.on);
        Unit* fixed = on;
        Unit* holder = boss->GetVictim();
        if (!fixed && group == GROUP_CLOSE && holder && holder->IsPlayer() && IsTankPlayer(holder->ToPlayer()))
            fixed = holder;

        UpdateShift(stack.shift, on ? on->GetPosition() : SporeAnchor(state, group), fixed, impacts);
    }

    state.closeShifted = ShiftValue(state.stacks[GROUP_CLOSE - 1].shift);
    state.farShifted = ShiftValue(state.stacks[GROUP_FAR - 1].shift);
    if (state.split)
        state.farShifted2 = ShiftValue(state.stacks[GROUP_FAR2 - 1].shift);
}
}
