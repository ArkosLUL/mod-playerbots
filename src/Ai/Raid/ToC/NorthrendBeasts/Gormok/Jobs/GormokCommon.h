/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCGORMOKCOMMON_H
#define PLAYERBOTS_TOCGORMOKCOMMON_H

#include "NorthrendBeastsCommon.h"
#include "ObjectDefines.h"

namespace ToCNorthrendBeasts
{
inline constexpr float FIRE_BOMB_IMPACT_RADIUS = 8.0f;
inline constexpr float FIRE_BOMB_TRIGGER = 9.0f;
inline constexpr float FIRE_BOMB_TIGHT_CLEARANCE = 9.5f;
inline constexpr float FIRE_BOMB_CLEARANCE = 11.0f;
inline constexpr float FIRE_BOMB_PULSE_RADIUS = 2.0f;
inline constexpr float FIRE_BOMB_COMBAT_REACH = 1.0f;
inline constexpr float FIRE_BOMB_PULSE_CLEARANCE = 6.0f;
static_assert(FIRE_BOMB_IMPACT_RADIUS < FIRE_BOMB_TRIGGER && FIRE_BOMB_TRIGGER < FIRE_BOMB_TIGHT_CLEARANCE &&
              FIRE_BOMB_TIGHT_CLEARANCE < FIRE_BOMB_CLEARANCE);
static_assert(FIRE_BOMB_PULSE_CLEARANCE > FIRE_BOMB_PULSE_RADIUS + FIRE_BOMB_COMBAT_REACH + DEFAULT_COMBAT_REACH,
              "a dodge spot sits past avoid aoe's reach for a landed bomb");

inline constexpr float GORMOK_STOMP_INTERRUPT_RADIUS = 20.0f;
inline constexpr float GORMOK_STOMP_TRIGGER = 22.0f;
inline constexpr float GORMOK_STOMP_CLEARANCE = 24.0f;
static_assert(GORMOK_STOMP_TRIGGER > GORMOK_STOMP_INTERRUPT_RADIUS && GORMOK_STOMP_CLEARANCE > GORMOK_STOMP_TRIGGER);

inline constexpr float GORMOK_COMBAT_REACH = 10.5f;
inline constexpr float GORMOK_CARRIER_MELEE_RANGE = 10.0f;
static_assert(GORMOK_CARRIER_MELEE_RANGE < PlayerMeleeRange(GORMOK_COMBAT_REACH),
              "the rider stops inside his melee ring");

inline constexpr float GORMOK_SNOBOLD_LEAVE_HEALTH_PCT = 45.0f;
inline constexpr float GORMOK_SNOBOLD_CALL_IN_HEALTH_PCT = 14.0f;
inline constexpr float GORMOK_SNOBOLD_MELEE_HEALTH_PCT = 9.0f;
static_assert(GORMOK_SNOBOLD_MELEE_HEALTH_PCT < GORMOK_SNOBOLD_CALL_IN_HEALTH_PCT &&
                  GORMOK_SNOBOLD_CALL_IN_HEALTH_PCT < GORMOK_SNOBOLD_LEAVE_HEALTH_PCT,
              "a ranged rider is in the melee before they turn to its snobold");
}

#endif
