/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IgnisTanks.h"

#include <cmath>

#include "IgnisState.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Unit.h"

namespace UldIgnis
{
static IgnisTankArcState& IgnisTankArcStateFor(Player* bot) { return _ignisTankArcStates.For(bot->GetInstanceId()); }

Position GetIgnisMainTankPosition(Player* bot, Unit* boss)
{
    IgnisTankArcState& state = IgnisTankArcStateFor(bot);

    if (PlayerbotAI::IsMainTank(bot))
    {
        bool const scorchUp = IsIgnisScorchWindow(boss);
        if (scorchUp && !state.scorchUp)
            state.slot = (state.slot + 1) % ULDUAR_IGNIS_TANK_ARC_SLOTS;

        state.scorchUp = scorchUp;
    }

    float const angle = Position::NormalizeOrientation(
        ULDUAR_IGNIS_TANK_BEARING + (static_cast<float>(state.slot) - 1.0f) * ULDUAR_IGNIS_TANK_ARC_STEP);

    float x = ULDUAR_IGNIS_BOSS_ANCHOR.GetPositionX() + std::cos(angle) * ULDUAR_IGNIS_TANK_RADIUS;
    float y = ULDUAR_IGNIS_BOSS_ANCHOR.GetPositionY() + std::sin(angle) * ULDUAR_IGNIS_TANK_RADIUS;

    float z = bot->GetMapWaterOrGroundLevel(x, y, ULDUAR_IGNIS_BOSS_ANCHOR.GetPositionZ());
    if (z <= INVALID_HEIGHT)
        z = ULDUAR_IGNIS_BOSS_ANCHOR.GetPositionZ();

    bot->GetMap()->CheckCollisionAndGetValidCoords(bot, bot->GetPositionX(), bot->GetPositionY(),
                                                   bot->GetPositionZ(), x, y, z, false);

    return Position(x, y, z);
}

Position GetIgnisMainTankLeg(Player* bot, Unit* boss, Position const& spot)
{
    float const distance = bot->GetExactDist2d(&spot);
    if (distance <= ULDUAR_IGNIS_TANK_DRAG_LEG || boss->GetExactDist(&spot) < bot->GetMeleeRange(boss))
        return spot;

    float const ratio = ULDUAR_IGNIS_TANK_DRAG_LEG / distance;
    float const x = bot->GetPositionX() + (spot.GetPositionX() - bot->GetPositionX()) * ratio;
    float const y = bot->GetPositionY() + (spot.GetPositionY() - bot->GetPositionY()) * ratio;

    float z = bot->GetMapWaterOrGroundLevel(x, y, bot->GetPositionZ());
    if (z <= INVALID_HEIGHT)
        z = spot.GetPositionZ();

    return Position(x, y, z);
}

bool IsIgnisScorchWindow(Unit const* boss)
{
    return boss && (boss->HasAura(SPELL_IGNIS_SCORCH) || boss->HasAura(SPELL_IGNIS_SCORCH_25));
}

bool IsIgnisMainTankMoveDue(PlayerbotAI* botAI, Player* bot)
{
    if (!PlayerbotAI::IsMainTank(bot))
        return false;

    Unit* boss = GetEngagedIgnis(botAI);
    if (!boss || boss->GetVictim() != bot)
        return false;

    Position const spot = GetIgnisMainTankPosition(bot, boss);

    return bot->GetExactDist2d(&spot) > ULDUAR_IGNIS_TANK_SPOT_TOLERANCE;
}
}
