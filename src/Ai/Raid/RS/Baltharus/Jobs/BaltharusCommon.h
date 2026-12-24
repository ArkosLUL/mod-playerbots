/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSBALTHARUSCOMMON_H
#define PLAYERBOTS_RSBALTHARUSCOMMON_H

#include <vector>

#include "Define.h"
#include "Position.h"

class PlayerbotAI;
class Unit;

namespace RsBaltharus
{
inline const Position RS_BALTHARUS_TANK_POSITION = Position(3138.6873f, 381.2857f, 87.57249f);
inline const Position RS_BALTHARUS_HEALER_POSITION = Position(3133.5005f, 414.67023f, 85.509735f);

inline constexpr float RS_BALTHARUS_TANK_FACING = 0.0f;
inline constexpr float RS_BALTHARUS_HEALER_REACH = 5.0f;
inline constexpr float RS_BALTHARUS_BRAND_RANGE = 14.0f;

std::vector<Unit*> RsBaltharusCasters(PlayerbotAI* botAI);
bool RsBaltharusSpotInFrontOfAny(std::vector<Unit*> const& casters, float x, float y);
}

#endif
