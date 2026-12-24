/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SavianaPlaces.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SavianaAirPhase.h"
#include "SavianaCommon.h"

using namespace RsMiniboss;

namespace RsSaviana
{
namespace
{
Position const TANK_SPOT(3150.0f, 645.0f, 78.2f);

constexpr uint8 STAND_TANK = 1;
constexpr uint8 STAND_STEP = 2;
constexpr uint8 STAND_PLACE_BASE = 10;
constexpr uint8 STAND_RUN_BASE = 100;

constexpr uint32 INNER_SLOTS = 8;
constexpr uint32 OUTER_SLOTS = 15;
constexpr uint32 SLOT_COUNT = 1 + INNER_SLOTS + OUTER_SLOTS;
constexpr float INNER_RING = 2.2f;
constexpr float OUTER_RING = 4.4f;
constexpr float STACK_BOSS_DRIFT = 20.0f;

Position SlotSpot(uint32 place)
{
    if (place == 1)
        return SAV_STACK;

    if (place <= 1 + INNER_SLOTS)
        return Around(SAV_STACK, (place - 2) * 360.0f / INNER_SLOTS, INNER_RING);

    return Around(SAV_STACK, (place - 2 - INNER_SLOTS) * 360.0f / OUTER_SLOTS, OUTER_RING);
}

bool TankWaits(Player* bot, Creature* boss, bool air)
{
    return air || boss->GetVictim() == bot || TauntUsable(bot) || bot->GetExactDist2d(boss) <= SAV_MELEE_REACH;
}

bool DesiredStand(SavianaState const& state, Player* bot, Creature* boss, uint8& id, Position& spot, bool& urgent)
{
    if (!bot->IsAlive() || !IsDutyBot(bot))
        return false;

    ObjectGuid const guid = bot->GetGUID();
    bool const air = state.phase.Get() == SAV_PHASE_AIR;
    if (state.seat.tank == guid)
    {
        id = STAND_TANK;
        spot = TANK_SPOT;
        return TankWaits(bot, boss, air);
    }

    auto const run = state.run.find(guid);
    if (run != state.run.end())
    {
        id = static_cast<uint8>(STAND_RUN_BASE + run->second);
        spot = SavianaRunSpot(run->second);
        urgent = true;
        return true;
    }

    auto const step = state.steps.find(guid);
    if (step != state.steps.end())
    {
        id = STAND_STEP;
        spot = step->second;
        urgent = true;
        return true;
    }

    auto const place = state.place.find(guid);
    bool const atLanding = boss->GetExactDist2d(SAV_LANDING) <= STACK_BOSS_DRIFT;
    if (place == state.place.end() || (!air && !(IsBackline(bot) && atLanding)))
        return false;

    id = static_cast<uint8>(STAND_PLACE_BASE + place->second);
    spot = SlotSpot(place->second);
    return true;
}

Stand const* StandOf(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    SavianaState const* state = StateOf(bot);
    if (!state)
        return nullptr;

    auto const stand = state->stands.find(bot->GetGUID());
    return stand != state->stands.end() && stand->second.held ? &stand->second : nullptr;
}
}

void DealSavianaPlaces(SavianaState& state, std::vector<Player*> const& members)
{
    std::array<bool, SLOT_COUNT + 1> taken{};
    std::vector<Player*> open;
    std::vector<ObjectGuid> placed;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || member->GetGUID() == state.seat.tank)
            continue;

        auto const held = state.place.find(member->GetGUID());
        if (held == state.place.end() || taken[held->second])
        {
            open.push_back(member);
            continue;
        }

        taken[held->second] = true;
        placed.push_back(member->GetGUID());
    }

    std::stable_partition(open.begin(), open.end(), &IsBackline);
    uint32 next = 1;
    for (Player* member : open)
    {
        while (next <= SLOT_COUNT && taken[next])
            ++next;

        if (next > SLOT_COUNT)
            break;

        taken[next] = true;
        placed.push_back(member->GetGUID());
        state.place.Set(member->GetGUID(), next);
    }

    std::vector<ObjectGuid> gone;
    for (auto const& [guid, place] : state.place)
        if (std::find(placed.begin(), placed.end(), guid) == placed.end())
            gone.push_back(guid);
    for (ObjectGuid const& guid : gone)
        state.place.erase(guid);
}

bool SavianaPlaceSpot(SavianaState const& state, Player* bot, Position& spot)
{
    auto const place = state.place.find(bot->GetGUID());
    if (place == state.place.end() || (state.phase.Get() != SAV_PHASE_AIR && !IsBackline(bot)))
        return false;

    spot = SlotSpot(place->second);
    return true;
}

void UpdateSavianaStand(SavianaState& state, Player* bot, Creature* boss)
{
    uint8 id = 0;
    Position spot;
    bool urgent = false;
    bool const wanted = DesiredStand(state, bot, boss, id, spot, urgent);
    Stand& stand = state.stands[bot->GetGUID()];
    if (wanted && id >= STAND_PLACE_BASE && id < STAND_RUN_BASE)
        spot = stand.held && stand.id == id ? stand.spot : OnFloor(bot, spot);

    HoldStand(stand, bot, wanted, id, spot, urgent);
    NoteDerived(bot, "sav.stand", !wanted ? "none" : stand.parked ? "held" : "walk");
}

bool HoldsSavianaStand(PlayerbotAI* botAI) { return StandOf(botAI) != nullptr; }

bool GetSavianaRun(PlayerbotAI* botAI, Walk& walk)
{
    Stand const* stand = StandOf(botAI);
    return stand && stand->id >= STAND_RUN_BASE && StandWalk(stand, walk);
}

bool GetSavianaSideStep(PlayerbotAI* botAI, Walk& walk)
{
    Stand const* stand = StandOf(botAI);
    return stand && stand->id == STAND_STEP && StandWalk(stand, walk);
}

bool GetSavianaStand(PlayerbotAI* botAI, Walk& walk)
{
    Stand const* stand = StandOf(botAI);
    return stand && stand->id < STAND_RUN_BASE && stand->id != STAND_STEP && StandWalk(stand, walk);
}

bool IsSavianaFrontMelee(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = IsSavianaAirborne(botAI) ? nullptr : GetSaviana(botAI);
    return boss && boss->GetVictim() != bot && !IsTankPlayer(bot) && PlayerbotAI::IsMelee(bot) &&
           bot->GetExactDist2d(boss) <= SAV_MELEE_REACH + 2.0f && boss->HasInArc(static_cast<float>(M_PI), bot);
}
}
