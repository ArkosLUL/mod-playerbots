/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FaerlinaRain.h"

#include "Creature.h"
#include "EncounterHelpers.h"
#include "FaerlinaEmbrace.h"
#include "FaerlinaState.h"
#include "FaerlinaTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

#include <algorithm>

namespace NaxxFaerlina
{
namespace
{
constexpr uint32 SPELL_RAIN_OF_FIRE_10 = 28794;
constexpr uint32 SPELL_RAIN_OF_FIRE_25 = 54099;
constexpr float RAIN_YARDS = 12.0f;
constexpr float RAIN_SEARCH = 70.0f;
constexpr float SAME_RAIN_YARDS = 0.5f;
constexpr uint32 TANK_STEPS_MS = 2000;

constexpr float DODGE_SWEEP = 14.0f;
constexpr float DODGE_STEP = 2.0f;
constexpr float DODGE_ANGLE = RAID_PI / 8.0f;
constexpr float DODGE_TOLERANCE = 1.0f;
constexpr float KEEPS_CASTING_YARDS = 30.0f;
constexpr float KEEPS_HEALING_YARDS = 36.0f;

RainPatch const* RainOver(FaerlinaEncounterState const& state, Point at)
{
    for (RainPatch const& rain : state.rains)
        if (Distance(rain.at, at) < RAIN_YARDS)
            return &rain;

    return nullptr;
}

bool HoldsHerSide(Player* bot) { return IsBossTank(bot) || IsFollowerTank(bot); }

bool LeavesRain(FaerlinaEncounterState const& state, Player* bot)
{
    RainPatch const* rain = RainOver(state, At(bot));
    return rain && !IsControlPriest(bot) &&
           (!HoldsHerSide(bot) || getMSTimeDiff(rain->seenMs, getMSTime()) <= TANK_STEPS_MS);
}

Position DodgeSpot(FaerlinaEncounterState const& state, Player* bot)
{
    std::vector<EncounterHelpers::HazardCircle> circles;
    for (RainPatch const& rain : state.rains)
        circles.emplace_back(Position(rain.at.x, rain.at.y, bot->GetPositionZ()), RAIN_YARDS);

    Creature* boss = ViewOf(bot).boss;
    Point const her = At(boss);
    float const reach = PlayerbotAI::IsHeal(bot) ? KEEPS_HEALING_YARDS : KEEPS_CASTING_YARDS;
    auto const keepsReach = [=](float x, float y) { return Distance(her, {x, y}) <= reach; };
    return EncounterHelpers::FindNearestPositionClearOfHazards(bot, circles, DODGE_SWEEP, DODGE_STEP, DODGE_ANGLE, boss,
                                                               keepsReach);
}
}

bool RainedOn(Player* bot, Point at) { return RainOver(FaerlinaStateOf(bot), at); }

std::optional<Stand> RainStep(Player* bot)
{
    auto const& dodges = FaerlinaStateOf(bot).dodges;
    auto const step = Fighting(bot) ? dodges.find(bot->GetGUID()) : dodges.end();
    return step == dodges.end() ? std::nullopt : std::optional<Stand>(step->second);
}

bool WaitsForRain(Player* bot)
{
    if (!Fighting(bot) || StandsOff(bot) || PlayerbotAI::IsTank(bot) || RainedOn(bot, At(bot)))
        return false;

    Unit* target = FaerlinaTarget(bot);
    float const reach = target ? MeleeStandReach(bot, target) : 0.0f;
    return target && Distance(At(bot), At(target)) > reach &&
           RainedOn(bot, Ahead(At(target), Bearing(At(target), At(bot)), reach));
}

void UpdateRain(FaerlinaEncounterState& state, Player* bot)
{
    std::vector<RainPatch> rains;
    for (Position const& at :
         EncounterHelpers::GetDynamicObjectPositions(bot, RAIN_SEARCH, {SPELL_RAIN_OF_FIRE_10, SPELL_RAIN_OF_FIRE_25}))
    {
        Point const point = {at.GetPositionX(), at.GetPositionY()};
        auto const known = std::find_if(state.rains.begin(), state.rains.end(), [point](RainPatch const& rain)
                                        { return Distance(rain.at, point) < SAME_RAIN_YARDS; });
        rains.push_back(known == state.rains.end() ? RainPatch{point, getMSTime()} : *known);
    }
    state.rains = std::move(rains);
}

void UpdateDodge(FaerlinaEncounterState& state, Player* bot)
{
    if (!LeavesRain(state, bot))
    {
        state.dodges.erase(bot->GetGUID());
        return;
    }

    auto const known = state.dodges.find(bot->GetGUID());
    if (known != state.dodges.end() && !RainOver(state, known->second.at))
        return;

    Position const spot = DodgeSpot(state, bot);
    if (spot == Position())
        state.dodges.erase(bot->GetGUID());
    else
        state.dodges[bot->GetGUID()] =
            Stand{{spot.GetPositionX(), spot.GetPositionY()}, DODGE_TOLERANCE, true, spot.GetPositionZ()};
}
}
