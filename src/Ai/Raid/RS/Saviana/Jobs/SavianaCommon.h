/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANACOMMON_H
#define PLAYERBOTS_RSSAVIANACOMMON_H

#include "Position.h"

namespace RsSaviana
{
inline const Position RS_SAVIANA_TANK_POSITION = Position(3152.36f, 619.4369f, 78.645874f);

inline constexpr int RS_SAVIANA_BEACON_SLOTS = 8;
inline constexpr float RS_SAVIANA_BEACON_RING = 18.0f;
inline constexpr float RS_SAVIANA_BEACON_REACH = 3.0f;
inline constexpr int RS_SAVIANA_MELEE_INNER = 8;
inline constexpr int RS_SAVIANA_MELEE_OUTER = 12;
inline constexpr int RS_SAVIANA_MELEE_SLOTS = RS_SAVIANA_MELEE_INNER + RS_SAVIANA_MELEE_OUTER;
inline constexpr float RS_SAVIANA_MELEE_REACH = 3.0f;
inline constexpr float RS_SAVIANA_BEACON_DANGER = 12.0f;
inline constexpr float RS_SAVIANA_FRONT_RANGE = 30.0f;

Position RsSavianaBeaconSlotPos(int slot);
Position RsSavianaMeleeSlotPos(int slot);
}

#endif
