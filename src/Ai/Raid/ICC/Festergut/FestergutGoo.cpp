/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutGoo.h"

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
}

void UpdateFlips(FgState& state, std::vector<Position> const& impacts)
{
    float const legClear = FG_GOO_CLEARANCE + FG_STAND_PARK;
    uint8 leg = state.leg.Get() == 2 ? 2 : 1;
    if (!ClearOf(ICC_FG_LEGS[leg - 1], impacts, legClear) && ClearOf(ICC_FG_LEGS[2 - leg], impacts, legClear))
        leg = static_cast<uint8>(3 - leg);
    state.leg = leg;

    float const farClear = FG_GOO_CLEARANCE + FG_SPORE_RING + FG_STAND_PARK;
    uint8 farAnchor = state.farAnchor.Get() == 2 ? 2 : 1;
    if (!ClearOf(ICC_FG_FAR_ANCHORS[farAnchor - 1], impacts, farClear) &&
        ClearOf(ICC_FG_FAR_ANCHORS[2 - farAnchor], impacts, farClear))
        farAnchor = static_cast<uint8>(3 - farAnchor);
    state.farAnchor = farAnchor;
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

    std::vector<EncounterHelpers::HazardCircle> hazards;
    for (Position const& impact : impacts)
        hazards.emplace_back(impact, FG_GOO_CLEARANCE);

    std::vector<EncounterHelpers::HazardCircle> spread = hazards;
    if (!IsCloseRole(bot) && state->wave.empty())
        for (Player* member : MembersOnMap(bot))
            if (member != bot)
                spread.emplace_back(member->GetPosition(), SPREAD_KEEPOUT);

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

    bool const found = spot != Position();
    NoteDerived(bot, "fg.goo", found ? branch : "none");
    return found;
}
}
