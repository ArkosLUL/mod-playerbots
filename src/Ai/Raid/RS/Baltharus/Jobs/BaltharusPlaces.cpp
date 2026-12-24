/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BaltharusPlaces.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>

#include "BaltharusCommon.h"
#include "BaltharusTanks.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RSData.h"

using namespace RsMiniboss;

namespace RsBaltharus
{
namespace
{
Position const TANK_SPOT(3138.3f, 381.0f, 87.6f);
Position const CLONE_WAIT_SPOT(3125.1f, 389.5f, 85.6f);
Position const CLONE_HOLD_SPOT(3109.1f, 389.5f, 85.5f);

constexpr uint8 STAND_TANK = 1;
constexpr uint8 STAND_CLONE_WAIT = 2;
constexpr uint8 STAND_CLONE_HOLD = 3;
constexpr uint8 STAND_PLACE_BASE = 10;
constexpr uint8 STAND_RUN_BASE = 100;

constexpr float PLACE_DISTANCE = 28.0f;
constexpr float SLOT_DEGREES = 7.2f;
constexpr float PLACES_BOSS_DRIFT = 15.0f;
constexpr uint32 GROUP_SLOTS = 7;
constexpr uint32 GROUP_HEALERS = 0;
constexpr uint32 GROUP_COUNT = 3;
constexpr float GROUP_DEGREES[GROUP_COUNT] = {125.0f, 75.0f, 28.0f};
constexpr int8 SLOT_OFFSETS[GROUP_SLOTS] = {0, 1, -1, 2, -2, 3, -3};

constexpr float RUN_CLEAR_OF_RAID = 12.5f;
constexpr float RUN_CLEAR_OF_BOSS = 27.5f;
constexpr float RUN_KEEP_OF_BOSS = 26.5f;
constexpr float RUN_BOSS_REACH = 45.0f;

struct Spot
{
    float x;
    float y;
    float z;
};

constexpr Spot RUN_SPOTS[] = {
    {3194.1f, 389.5f, 85.7f}, {3192.7f, 400.1f, 85.5f}, {3188.6f, 410.0f, 85.6f}, {3182.1f, 418.5f, 85.8f},
    {3173.6f, 425.0f, 84.6f}, {3163.7f, 429.1f, 84.2f}, {3153.1f, 430.5f, 84.7f}, {3142.4f, 429.1f, 84.3f},
    {3132.6f, 425.0f, 84.8f}, {3124.1f, 418.5f, 84.5f}, {3197.1f, 389.5f, 85.5f}, {3191.2f, 411.5f, 85.5f},
    {3175.1f, 427.6f, 84.3f}, {3153.1f, 433.5f, 84.5f}, {3131.1f, 427.6f, 87.4f}, {3115.0f, 411.5f, 83.9f},
    {3122.8f, 407.0f, 85.1f},
};

Position RunSpot(size_t index) { return Position(RUN_SPOTS[index].x, RUN_SPOTS[index].y, RUN_SPOTS[index].z); }

Position PlaceSpot(uint32 place)
{
    uint32 const index = place - 1;
    return Around(BAL_SPAWN, GROUP_DEGREES[index / GROUP_SLOTS] + SLOT_OFFSETS[index % GROUP_SLOTS] * SLOT_DEGREES,
                  PLACE_DISTANCE);
}

uint32 PlaceId(uint32 group, uint32 slot) { return group * GROUP_SLOTS + slot + 1; }

uint32 FreePlace(std::array<bool, GROUP_COUNT * GROUP_SLOTS + 1> const& taken, uint32 group)
{
    for (uint32 slot = 0; slot < GROUP_SLOTS; ++slot)
        if (!taken[PlaceId(group, slot)])
            return PlaceId(group, slot);

    return 0;
}

bool HasRun(BaltharusState const& state, ObjectGuid const& guid)
{
    auto const run = state.run.find(guid);
    return run != state.run.end() && run->second != BAL_RUN_NONE_FREE;
}

Position SettledSpot(BaltharusState const& state, Player* member)
{
    if (HasRun(state, member->GetGUID()))
        return RunSpot(state.run.find(member->GetGUID())->second - 1);

    auto const stand = state.stands.find(member->GetGUID());
    return stand != state.stands.end() && stand->second.held && stand->second.id < STAND_RUN_BASE
               ? stand->second.spot
               : member->GetPosition();
}

bool ClearOfUnits(std::vector<Creature*> const& units, Position const& spot, float distance)
{
    return std::none_of(units.begin(), units.end(),
                        [&](Creature* unit) { return unit->GetExactDist2d(spot) < distance; });
}

uint32 PickRun(BaltharusState const& state, Player* runner, Creature* boss, std::vector<Creature*> const& units,
               std::vector<Player*> const& members)
{
    uint32 pick = BAL_RUN_NONE_FREE;
    float pickDistance = 0.0f;
    for (size_t i = 0; i < std::size(RUN_SPOTS); ++i)
    {
        Position const spot = RunSpot(i);
        if (boss->GetExactDist2d(spot) > RUN_BOSS_REACH || !ClearOfUnits(units, spot, RUN_CLEAR_OF_BOSS))
            continue;

        if (std::any_of(members.begin(), members.end(),
                        [&](Player* member)
                        {
                            return member != runner &&
                                   SettledSpot(state, member).GetExactDist2d(spot) < RUN_CLEAR_OF_RAID;
                        }))
            continue;

        float const distance = runner->GetExactDist2d(spot);
        if (pick == BAL_RUN_NONE_FREE || distance < pickDistance)
        {
            pick = static_cast<uint32>(i) + 1;
            pickDistance = distance;
        }
    }

    return pick;
}

bool TankStand(BaltharusState const& state, Player* bot, Creature* boss, uint8& id, Position& spot)
{
    auto const waits = [bot](Creature* unit)
    {
        return unit->GetVictim() == bot || TauntUsable(bot) || bot->GetExactDist2d(unit) <= BAL_MELEE_REACH;
    };

    if (state.bossSeat.tank == bot->GetGUID())
    {
        id = STAND_TANK;
        spot = TANK_SPOT;
        return waits(boss);
    }

    std::vector<Creature*> const clones = BaltharusClonesOf(state, bot);
    if (!clones.empty())
    {
        id = STAND_CLONE_HOLD;
        spot = CLONE_HOLD_SPOT;
        return std::all_of(clones.begin(), clones.end(), waits);
    }

    id = STAND_CLONE_WAIT;
    spot = CLONE_WAIT_SPOT;
    return state.waitingTank == bot->GetGUID();
}

bool DesiredStand(BaltharusState const& state, Player* bot, Creature* boss, uint8& id, Position& spot)
{
    if (!bot->IsAlive() || !IsDutyBot(bot))
        return false;

    if (IsTankPlayer(bot))
        return TankStand(state, bot, boss, id, spot);

    if (HasRun(state, bot->GetGUID()))
    {
        uint32 const run = state.run.find(bot->GetGUID())->second;
        id = static_cast<uint8>(STAND_RUN_BASE + run);
        spot = RunSpot(run - 1);
        return true;
    }

    auto const place = state.place.find(bot->GetGUID());
    if (place == state.place.end() || boss->GetExactDist2d(BAL_SPAWN) > PLACES_BOSS_DRIFT)
        return false;

    id = static_cast<uint8>(STAND_PLACE_BASE + place->second);
    spot = PlaceSpot(place->second);
    return true;
}

Stand const* StandOf(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    BaltharusState const* state = StateOf(bot);
    if (!state)
        return nullptr;

    auto const stand = state->stands.find(bot->GetGUID());
    return stand != state->stands.end() && stand->second.held ? &stand->second : nullptr;
}
}

void DealBaltharusPlaces(BaltharusState& state, std::vector<Player*> const& members)
{
    std::array<bool, GROUP_COUNT * GROUP_SLOTS + 1> taken{};
    std::array<uint32, GROUP_COUNT> filled{};
    std::vector<Player*> open;
    std::vector<ObjectGuid> placed;

    auto const take = [&](Player* member, uint32 place)
    {
        taken[place] = true;
        ++filled[(place - 1) / GROUP_SLOTS];
        placed.push_back(member->GetGUID());
        state.place.Set(member->GetGUID(), place);
    };

    for (Player* member : members)
    {
        if (!IsDutyBot(member) || !IsBackline(member))
            continue;

        auto const held = state.place.find(member->GetGUID());
        if (held != state.place.end() && !taken[held->second])
            take(member, held->second);
        else
            open.push_back(member);
    }

    std::stable_partition(open.begin(), open.end(), &IsHealer);
    for (Player* member : open)
    {
        uint32 const lighter = filled[1] <= filled[2] ? 1 : 2;
        uint32 place = FreePlace(taken, IsHealer(member) ? GROUP_HEALERS : lighter);
        for (uint32 group = 0; group < GROUP_COUNT && !place; ++group)
            place = FreePlace(taken, group);

        if (place)
            take(member, place);
    }

    std::vector<ObjectGuid> gone;
    for (auto const& [guid, place] : state.place)
        if (std::find(placed.begin(), placed.end(), guid) == placed.end())
            gone.push_back(guid);
    for (ObjectGuid const& guid : gone)
        state.place.erase(guid);
}

void DealBaltharusRuns(BaltharusState& state, Player* bot, Creature* boss, std::vector<Player*> const& members)
{
    std::vector<Creature*> units = {boss};
    for (ObjectGuid const& guid : state.clones)
        if (Creature* clone = CreatureOf(bot, guid))
            units.push_back(clone);

    std::vector<Player*> marked;
    std::copy_if(members.begin(), members.end(), std::back_inserter(marked),
                 [](Player* member)
                 { return IsDutyBot(member) && IsBackline(member) && member->HasAura(SPELL_ENERVATING_BRAND); });

    std::vector<ObjectGuid> over;
    for (auto const& [guid, run] : state.run)
        if (std::none_of(marked.begin(), marked.end(), [&guid](Player* member) { return member->GetGUID() == guid; }))
            over.push_back(guid);
    for (ObjectGuid const& guid : over)
        state.run.erase(guid);

    for (Player* member : marked)
        if (!HasRun(state, member->GetGUID()) ||
            !ClearOfUnits(units, SettledSpot(state, member), RUN_KEEP_OF_BOSS))
            state.run.Set(member->GetGUID(), PickRun(state, member, boss, units, members));
}

void UpdateBaltharusStand(BaltharusState& state, Player* bot, Creature* boss)
{
    uint8 id = 0;
    Position spot;
    bool const wanted = DesiredStand(state, bot, boss, id, spot);
    Stand& stand = state.stands[bot->GetGUID()];
    if (wanted && id >= STAND_PLACE_BASE && id < STAND_RUN_BASE)
        spot = stand.held && stand.id == id ? stand.spot : OnFloor(bot, spot);

    HoldStand(stand, bot, wanted, id, spot);
    NoteDerived(bot, "bal.stand", !wanted ? "none" : stand.parked ? "held" : "walk");
}

bool HoldsBaltharusStand(PlayerbotAI* botAI) { return StandOf(botAI) != nullptr; }

bool GetBaltharusRun(PlayerbotAI* botAI, Walk& walk)
{
    Stand const* stand = StandOf(botAI);
    return stand && stand->id >= STAND_RUN_BASE && StandWalk(stand, walk);
}

bool GetBaltharusStand(PlayerbotAI* botAI, Walk& walk)
{
    Stand const* stand = StandOf(botAI);
    return stand && stand->id < STAND_RUN_BASE && StandWalk(stand, walk);
}

bool IsBaltharusFrontMelee(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetBaltharus(botAI);
    return boss && boss->GetVictim() != bot && !IsTankPlayer(bot) && PlayerbotAI::IsMelee(bot) &&
           bot->GetExactDist2d(boss) <= BAL_MELEE_REACH + 1.0f && boss->HasInArc(static_cast<float>(M_PI), bot);
}
}
