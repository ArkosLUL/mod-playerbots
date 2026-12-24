/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SavianaCommon.h"

#include <cmath>

namespace RsSaviana
{
namespace
{
constexpr float RS_SAVIANA_MELEE_INNER_RING = 12.0f;
constexpr float RS_SAVIANA_MELEE_OUTER_RING = 20.0f;
}

Position RsSavianaBeaconSlotPos(int slot)
{
    float const angle = slot * (2.0f * static_cast<float>(M_PI) / RS_SAVIANA_BEACON_SLOTS);
    return Position(RS_SAVIANA_TANK_POSITION.GetPositionX() + std::cos(angle) * RS_SAVIANA_BEACON_RING,
                    RS_SAVIANA_TANK_POSITION.GetPositionY() + std::sin(angle) * RS_SAVIANA_BEACON_RING,
                    RS_SAVIANA_TANK_POSITION.GetPositionZ());
}

Position RsSavianaMeleeSlotPos(int slot)
{
    bool const inner = slot < RS_SAVIANA_MELEE_INNER;
    int const count = inner ? RS_SAVIANA_MELEE_INNER : RS_SAVIANA_MELEE_OUTER;
    int const index = inner ? slot : slot - RS_SAVIANA_MELEE_INNER;
    float const ring = inner ? RS_SAVIANA_MELEE_INNER_RING : RS_SAVIANA_MELEE_OUTER_RING;

    float const offset = inner ? 0.0f : (static_cast<float>(M_PI) / count);
    float const angle = index * (2.0f * static_cast<float>(M_PI) / count) + offset;

    return Position(RS_SAVIANA_TANK_POSITION.GetPositionX() + std::cos(angle) * ring,
                    RS_SAVIANA_TANK_POSITION.GetPositionY() + std::sin(angle) * ring,
                    RS_SAVIANA_TANK_POSITION.GetPositionZ());
}
}
