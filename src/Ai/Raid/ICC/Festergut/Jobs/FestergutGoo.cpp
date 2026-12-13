/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutGoo.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "FestergutStands.h"
#include "ICCScripts.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"

namespace IccFestergut
{
namespace
{
constexpr float DODGE_SWEEP_RADIUS = 16.0f;
constexpr float SPREAD_KEEPOUT = FG_VILE_GAS_RADIUS + 0.5f;

void Flip(RaidObs::ObsValue<uint8>& value, Position const* spots, float clear, std::vector<Position> const& impacts,
          bool home)
{
    uint8 const current = value.Get() == 2 ? 2 : 1;
    uint8 pick = home ? 1 : current;
    if (!ClearOf(spots[pick - 1], impacts, clear))
        pick = ClearOf(spots[2 - pick], impacts, clear) ? static_cast<uint8>(3 - pick) : current;
    value = pick;
}

std::vector<Position> SpreadFrom(FgState const& state, Player* bot)
{
    std::vector<Position> others;
    for (Player* member : MembersOnMap(bot))
    {
        if (member == bot || !member->IsAlive())
            continue;

        others.push_back(member->GetPosition());
        auto const stand = state.stands.find(member->GetGUID());
        if (stand != state.stands.end() && stand->second.held)
            others.push_back(stand->second.spot);
    }

    return others;
}
}

void UpdateFlips(FgState& state, std::vector<Position> const& impacts, int32 sporeLeftMs)
{
    Flip(state.leg, ICC_FG_LEGS, FG_GOO_CLEARANCE + FG_STAND_PARK, impacts, false);

    float const farClear = FG_GOO_CLEARANCE + FG_SPORE_RING + FG_STAND_PARK;
    bool const between = state.wave.empty();
    if (!between && sporeLeftMs >= 0 && sporeLeftMs < FG_FLIP_CUTOFF_MS)
        return;

    Flip(state.farAnchor, FarAnchors(state, GROUP_FAR), farClear, impacts, between);
    if (state.split)
        Flip(state.farAnchor2, FarAnchors(state, GROUP_FAR2), farClear, impacts, between);
}

bool GetFgGoo(PlayerbotAI* botAI, std::vector<Position>& impacts)
{
    impacts.clear();
    Player* bot = botAI->GetBot();
    if (!IsFgFight(botAI))
        return false;

    impacts = IcecrownHelpers::ActiveGooPositions(bot->GetInstanceId(), FG_GOO_HAZARD_MS);
    return !impacts.empty();
}

bool IsFgInGoo(PlayerbotAI* botAI)
{
    std::vector<Position> impacts;
    Player* bot = botAI->GetBot();
    if (!GetFgGoo(botAI, impacts))
        return false;

    Creature* boss = GetFgBoss(botAI);
    return boss && boss->GetVictim() != bot && !ClearOf(bot->GetPosition(), impacts, FG_GOO_RUN);
}

bool GetFgGooDodge(PlayerbotAI* botAI, Position& spot)
{
    std::vector<Position> impacts;
    FgState const* state = LiveState(botAI);
    if (!state || !GetFgGoo(botAI, impacts))
        return false;

    Player* bot = botAI->GetBot();
    Stand const* stand = HeldStand(botAI);
    if (stand && ClearOf(stand->spot, impacts, FG_GOO_CLEARANCE))
    {
        spot = stand->spot;
        NoteDerived(bot, "fg.goo", "stand");
        return true;
    }

    std::vector<EncounterHelpers::HazardCircle> goo;
    for (Position const& impact : impacts)
        goo.emplace_back(impact, FG_GOO_CLEARANCE);

    std::vector<EncounterHelpers::HazardCircle> hazards = goo;
    if (state->gasStepsOpen)
        for (auto const& cloud : state->gasClouds)
            if (cloud.first != bot->GetGUID())
                hazards.emplace_back(cloud.second, FG_GAS_KEEPOUT);

    std::vector<EncounterHelpers::HazardCircle> spread = hazards;
    if (!IsCloseRole(bot) && state->wave.empty())
        for (Position const& other : SpreadFrom(*state, bot))
            spread.emplace_back(other, SPREAD_KEEPOUT);

    Position const prefer = stand ? stand->spot : bot->GetPosition();
    float const angleStep = static_cast<float>(M_PI) / 8.0f;
    EncounterHelpers::HazardSweepCache sweep;
    char const* branch = "spread";
    spot = EncounterHelpers::FindNearestPositionClearOfHazards(bot, spread, DODGE_SWEEP_RADIUS, 2.0f, angleStep,
                                                               &prefer, {}, &sweep);
    if (spot == Position() && spread.size() > hazards.size())
    {
        branch = "tight";
        spot = EncounterHelpers::FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP_RADIUS, 2.0f, angleStep,
                                                                   &prefer, {}, &sweep);
    }

    if (spot == Position() && hazards.size() > goo.size())
    {
        branch = "goo";
        spot = EncounterHelpers::FindNearestPositionClearOfHazards(bot, goo, DODGE_SWEEP_RADIUS, 2.0f, angleStep,
                                                                   &prefer, {}, &sweep);
    }

    bool const found = spot != Position();
    NoteDerived(bot, "fg.goo", found ? branch : "none");
    return found;
}

bool GetFgGooWait(PlayerbotAI* botAI, Position& spot)
{
    FgState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || IsCloseRole(bot) || !state->wave.empty() || bot->isMoving())
        return false;

    std::vector<Position> const others = SpreadFrom(*state, bot);
    Position const here = bot->GetPosition();
    if (std::none_of(others.begin(), others.end(),
                     [&here](Position const& other) { return other.GetExactDist2d(here) < FG_VILE_GAS_RADIUS; }))
        return false;

    return GetFgGooDodge(botAI, spot);
}
}
