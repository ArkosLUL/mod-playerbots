/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenSpread.h"
#include "Creature.h"
#include "FourHorsemenBaiters.h"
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
// keep the order: the first two are the holders' places, the healers' five come last
constexpr std::array<Point, 16> SLOTS = {{{2510.0f, -2918.0f},
                                          {2528.0f, -2920.5f},
                                          {2495.1f, -2913.1f},
                                          {2500.9f, -2898.4f},
                                          {2485.8f, -2896.6f},
                                          {2497.0f, -2884.6f},
                                          {2531.6f, -2906.6f},
                                          {2543.7f, -2915.4f},
                                          {2545.5f, -2901.0f},
                                          {2534.2f, -2892.2f},
                                          {2547.3f, -2887.0f},
                                          {2508.2f, -2932.3f},
                                          {2539.0f, -2929.3f},
                                          {2492.6f, -2927.7f},
                                          {2481.3f, -2915.2f},
                                          {2558.8f, -2896.6f}}};
constexpr uint32 FIRST_HEALER_SLOT = 11;
constexpr float SLOT_TOLERANCE = 1.0f;
constexpr float TAKEN_YARDS = 10.0f;

constexpr std::size_t HEAP_OF_25 = 4;
constexpr uint32 HEAP_MARKS = 3;
constexpr float HEAP_YARDS = 10.0f;

constexpr float NEAREST_YARDS = 1.5f;
constexpr float NEAREST_TOLERANCE = 0.75f;

constexpr float WRATH_YARDS = 13.5f;
constexpr float LINE_FROM_YARDS = 62.0f;
constexpr float LINE_TO_YARDS = 46.0f;
constexpr float ARRIVED_YARDS = 3.0f;
constexpr uint32 LINE_MS = 8000;

bool TakenByPlayer(std::vector<Player*> const& raid, Point slot)
{
    return std::any_of(raid.begin(), raid.end(),
                       [slot](Player* member)
                       {
                           return !IsDutyBot(member) && !member->isMoving() &&
                                  Distance(At(member), slot) <= TAKEN_YARDS;
                       });
}

bool IsHeld(HorsemenState const& state, uint32 slot)
{
    return std::any_of(state.slots.begin(), state.slots.end(), [slot](auto const& held) { return held.second == slot; });
}

std::optional<uint32> FreeSlot(HorsemenState const& state, std::vector<Player*> const& raid, bool heals)
{
    uint32 const first = heals ? FIRST_HEALER_SLOT : 0;
    for (uint32 step = 0; step < SLOTS.size(); ++step)
    {
        uint32 const slot = (first + step) % SLOTS.size();
        if (!IsHeld(state, slot) && !TakenByPlayer(raid, SLOTS[slot]))
            return slot;
    }
    return std::nullopt;
}

bool StillWalks(HorsemenState const& state, Player* member, Creature* sir)
{
    auto const slot = state.slots.find(member->GetGUID());
    if (slot != state.slots.end())
        return Distance(At(member), SLOTS[slot->second]) > ARRIVED_YARDS;

    return state.heap.count(member->GetGUID()) && Distance(At(member), At(sir)) > HEAP_YARDS;
}

std::vector<Player*> Fighters(Player* bot)
{
    std::vector<Player*> fighters = LivingRaiders(bot);
    std::erase_if(fighters, [](Player* member) { return StandsOff(member); });
    return fighters;
}

Player* NextInHeap(HorsemenState const& state, std::vector<Player*> const& fighters, Creature* sir)
{
    bool const hasTank = std::any_of(fighters.begin(), fighters.end(), [&state](Player* member)
                                     { return PlayerbotAI::IsTank(member) && state.heap.count(member->GetGUID()); });
    return Lowest(fighters,
                  [&](Player* member)
                  { return IsDutyBot(member) && !state.heap.count(member->GetGUID()) && !MarksOf(member, sir); },
                  [hasTank](Player* member)
                  { return std::make_tuple(PlayerbotAI::IsTank(member) == hasTank, member->GetGUID()); });
}

Player* TiredInHeap(HorsemenState const& state, std::vector<Player*> const& fighters, Creature* sir)
{
    return Lowest(fighters,
                  [&](Player* member)
                  { return state.heap.count(member->GetGUID()) && MarksOf(member, sir) >= HEAP_MARKS; },
                  [](Player* member) { return member->GetGUID(); });
}
}

Point HolderPlace(std::size_t seat) { return SLOTS[seat]; }

Stand NearestToHim(Player* bot, Creature* boss)
{
    return Stand{Ahead(At(boss), Bearing(At(boss), At(bot)), NEAREST_YARDS), NEAREST_TOLERANCE, false, std::nullopt};
}

std::optional<Stand> SpreadPlace(Player* bot)
{
    HorsemenState const& state = HorsemenStateOf(bot);
    if (StandsOff(bot))
    {
        auto const slot = state.slots.find(bot->GetGUID());
        return slot == state.slots.end() ? InTheMiddle() : OnFloor(SLOTS[slot->second], SLOT_TOLERANCE);
    }

    if (!state.heap.count(bot->GetGUID()))
        return InTheMiddle();

    return PlayerbotAI::IsTank(bot) ? std::optional<Stand>(NearestToHim(bot, ViewOf(bot).sir)) : std::nullopt;
}

bool WaitsInLine(Player* bot)
{
    HorsemenState const& state = HorsemenStateOf(bot);
    Creature* sir = ViewOf(bot).sir;
    if (!InStage(bot, Stage::Zeliek) || getMSTimeDiff(state.zeliekSinceMs, getMSTime()) > LINE_MS ||
        !StillWalks(state, bot, sir))
        return false;

    float const own = Distance(At(bot), At(sir));
    if (own < LINE_TO_YARDS || own > LINE_FROM_YARDS)
        return false;

    std::vector<Player*> const raid = LivingRaiders(bot);
    return std::any_of(raid.begin(), raid.end(),
                       [&](Player* other)
                       {
                           return other != bot && Distance(At(other), At(sir)) < own &&
                                  Distance(At(other), At(bot)) < WRATH_YARDS && StillWalks(state, other, sir);
                       });
}

void UpdateSlots(HorsemenState& state, Player* bot)
{
    if (InStage(bot, Stage::Front))
        return;

    std::vector<Player*> const raid = LivingRaiders(bot);
    for (auto held = state.slots.begin(); held != state.slots.end();)
    {
        bool const lives = std::any_of(raid.begin(), raid.end(),
                                       [&held](Player* member) { return member->GetGUID() == held->first; });
        held = lives && !TakenByPlayer(raid, SLOTS[held->second]) ? std::next(held) : state.slots.erase(held);
    }

    std::vector<Player*> seekers = raid;
    std::erase_if(seekers, [&state](Player* member)
                  { return !IsDutyBot(member) || !StandsOff(member) || state.slots.count(member->GetGUID()); });
    std::sort(seekers.begin(), seekers.end(),
              [&state](Player* lhs, Player* rhs)
              {
                  return std::make_tuple(SeatOf(state, lhs).value_or(BAITERS), lhs->GetGUID()) <
                         std::make_tuple(SeatOf(state, rhs).value_or(BAITERS), rhs->GetGUID());
              });
    for (Player* member : seekers)
    {
        bool const heals = PlayerbotAI::IsHeal(member) && !SeatOf(state, member);
        if (std::optional<uint32> const slot = FreeSlot(state, raid, heals))
            state.slots[member->GetGUID()] = *slot;
    }
}

void UpdateHeap(HorsemenState& state, Player* bot)
{
    if (!InStage(bot, Stage::Zeliek))
        return;

    Creature* sir = ViewOf(bot).sir;
    std::vector<Player*> const fighters = Fighters(bot);
    std::vector<ObjectGuid> const known(state.heap.begin(), state.heap.end());
    for (ObjectGuid const guid : known)
        if (std::none_of(fighters.begin(), fighters.end(), [guid](Player* member) { return member->GetGUID() == guid; }))
            state.heap.erase(guid);

    if (!IsRaid25Man(bot))
    {
        for (Player* member : fighters)
            if (IsDutyBot(member))
                state.heap.insert(member->GetGUID());
        return;
    }

    auto const joins = [&]
    {
        Player* next = NextInHeap(state, fighters, sir);
        if (next)
            state.heap.insert(next->GetGUID());
        return next;
    };
    std::size_t const players = std::count_if(fighters.begin(), fighters.end(), [sir](Player* member)
                                              { return !IsDutyBot(member) && Distance(At(member), At(sir)) <= HEAP_YARDS; });
    while (state.heap.size() + players < HEAP_OF_25 && joins())
    {
    }

    while (Player* tired = TiredInHeap(state, fighters, sir))
    {
        state.heap.erase(tired->GetGUID());
        if (!joins())
        {
            state.heap.insert(tired->GetGUID());
            return;
        }
    }
}
}
