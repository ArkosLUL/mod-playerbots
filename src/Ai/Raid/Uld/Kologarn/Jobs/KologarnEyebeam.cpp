/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KologarnEyebeam.h"

#include <algorithm>
#include <utility>

#include "Creature.h"
#include "Map.h"

namespace UldKologarn
{
namespace
{
constexpr float EYE_LIST_RADIUS = 200.0f;

RaidCreatureList eyes(Position(ULDUAR_KOLOGARN_WALKWAY_X_MAX, ULDUAR_KOLOGARN_WALKWAY_Y_MIDDLE), EYE_LIST_RADIUS,
                      {NPC_KOLOGARN_EYEBEAM_LEFT, NPC_KOLOGARN_EYEBEAM_RIGHT});

Creature* EyeToLeave(Player* bot)
{
    if (!Engaged(bot) || !bot->IsAlive())
        return nullptr;

    return Lowest(
        eyes.All(bot, {NPC_KOLOGARN_EYEBEAM_LEFT, NPC_KOLOGARN_EYEBEAM_RIGHT}),
        [bot](Creature* eye)
        {
            return bot->GetExactDist2d(eye) <= (eye->GetVictim() == bot ? ULDUAR_KOLOGARN_ROOM_SEARCH_RADIUS
                                                                        : ULDUAR_KOLOGARN_EYEBEAM_REACT_RADIUS);
        },
        [bot](Creature* eye) { return std::make_pair(eye->GetVictim() != bot, bot->GetExactDist2d(eye)); });
}

Position EscapeStep(Player* bot, Creature* eye)
{
    constexpr float STEP = ULDUAR_KOLOGARN_EYEBEAM_RUN_STEP;
    float const outward = bot->GetPositionY() >= ULDUAR_KOLOGARN_WALKWAY_Y_MIDDLE ? STEP : -STEP;

    Position best(bot->GetPositionX(), bot->GetPositionY(), ULDUAR_KOLOGARN_WALKWAY_Z);
    float bestGain = 0.0f;
    for (Point const& by : {Point{-STEP, 0.0f}, Point{0.0f, outward}, Point{0.0f, -outward}, Point{STEP, 0.0f}})
    {
        float x = std::clamp(bot->GetPositionX() + by.x, ULDUAR_KOLOGARN_WALKWAY_X_MIN, ULDUAR_KOLOGARN_WALKWAY_X_MAX);
        float y = std::clamp(bot->GetPositionY() + by.y, ULDUAR_KOLOGARN_WALKWAY_Y_MIN, ULDUAR_KOLOGARN_WALKWAY_Y_MAX);
        float z = ULDUAR_KOLOGARN_WALKWAY_Z;
        if (!bot->GetMap()->CheckCollisionAndGetValidCoords(bot, bot->GetPositionX(), bot->GetPositionY(),
                                                            bot->GetPositionZ(), x, y, z, false) ||
            bot->GetExactDist2d(x, y) < ULDUAR_KOLOGARN_EYEBEAM_RADIUS)
            continue;

        float const gain = eye->GetExactDist2d(x, y) - bot->GetExactDist2d(eye);
        if (gain > bestGain)
        {
            best.Relocate(x, y, z);
            bestGain = gain;
        }
    }
    return best;
}
}

bool EyebeamDue(Player* bot) { return EyeToLeave(bot) != nullptr; }

bool KologarnEyebeamAction::Execute(Event /*event*/)
{
    Creature* eye = EyeToLeave(bot);
    if (!eye)
        return false;

    if (eye->GetVictim() != bot)
        return FleePosition(eye->GetPosition(), ULDUAR_KOLOGARN_EYEBEAM_SAFE_DISTANCE);

    Position const step = EscapeStep(bot, eye);
    return MoveTo(bot->GetMapId(), step.GetPositionX(), step.GetPositionY(), step.GetPositionZ(), false, false, false,
                  false, MovementPriority::MOVEMENT_FORCED);
}
}
