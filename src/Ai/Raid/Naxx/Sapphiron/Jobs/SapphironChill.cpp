/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SapphironChill.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "SapphironFlight.h"
#include "SapphironStands.h"
#include "SapphironState.h"
#include <algorithm>

namespace NaxxSapphiron
{
namespace
{
constexpr uint32 SPELL_CHILL_10 = 28547;
constexpr uint32 SPELL_CHILL_25 = 55699;
constexpr float CHILL_YARDS = 4.5f;
constexpr float CHILL_SEARCH = 80.0f;

constexpr float STEP_CLEAR = 5.0f;
constexpr float STEP_SWEEP = 10.0f;
constexpr float STEP_YARDS = 1.0f;
constexpr float STEP_ANGLE = RAID_PI / 8.0f;
constexpr float STEP_TOLERANCE = 0.75f;

constexpr float TAIL_DEGREES = 86.0f;
constexpr float FRONT_DEGREES = 90.0f;
constexpr float STAYS_WITHIN_RANGED = 50.0f;
constexpr float STAYS_WITHIN_MELEE = 22.0f;

bool StaysInChill(Player* bot) { return Hides(bot) || Frozen(bot) || HoldsHim(bot); }

Position StepOut(SapphironEncounterState const& state, Player* bot)
{
    std::vector<EncounterHelpers::HazardCircle> circles;
    for (Point const& chill : state.chills)
        circles.emplace_back(Position(chill.x, chill.y, bot->GetPositionZ()), STEP_CLEAR);

    Creature* boss = ViewOf(bot).boss;
    Stance const front = StanceOf(boss);
    Stance const tail = {front.at, front.facing + RAID_PI};
    bool const grounded = !boss->IsFlying();
    float const reach = StandsOff(bot) ? STAYS_WITHIN_RANGED : STAYS_WITHIN_MELEE;
    auto const allowed = [=](float x, float y)
    {
        Point const at = {x, y};
        return !grounded || (Distance(front.at, at) <= reach && !InArc(tail, at, TAIL_DEGREES) &&
                             !InArc(front, at, FRONT_DEGREES));
    };
    return EncounterHelpers::FindNearestPositionClearOfHazards(bot, circles, STEP_SWEEP, STEP_YARDS, STEP_ANGLE, bot,
                                                               allowed);
}
}

bool InChill(SapphironEncounterState const& state, Point at)
{
    return std::any_of(state.chills.begin(), state.chills.end(),
                       [at](Point const& chill) { return Distance(chill, at) < CHILL_YARDS; });
}

std::optional<Stand> ChillStep(Player* bot)
{
    auto const& steps = SapphironStateOf(bot).chillSteps;
    auto const step = Fighting(bot) ? steps.find(bot->GetGUID()) : steps.end();
    return step == steps.end() ? std::nullopt : std::optional<Stand>(step->second);
}

void UpdateChills(SapphironEncounterState& state, Player* bot)
{
    state.chills.clear();
    for (Position const& at :
         EncounterHelpers::GetDynamicObjectPositions(bot, CHILL_SEARCH, {SPELL_CHILL_10, SPELL_CHILL_25}))
        state.chills.push_back({at.GetPositionX(), at.GetPositionY()});
}

void UpdateChillStep(SapphironEncounterState& state, Player* bot)
{
    if (!InChill(state, At(bot)) || StaysInChill(bot))
    {
        state.chillSteps.erase(bot->GetGUID());
        return;
    }

    auto const known = state.chillSteps.find(bot->GetGUID());
    if (known != state.chillSteps.end() && !InChill(state, known->second.at))
        return;

    Position const spot = StepOut(state, bot);
    if (spot == Position())
        state.chillSteps.erase(bot->GetGUID());
    else
        state.chillSteps[bot->GetGUID()] =
            Stand{{spot.GetPositionX(), spot.GetPositionY()}, STEP_TOLERANCE, true, spot.GetPositionZ()};
}
}
