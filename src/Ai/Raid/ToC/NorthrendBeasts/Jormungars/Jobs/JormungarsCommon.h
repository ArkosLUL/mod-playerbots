/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJORMUNGARSCOMMON_H
#define PLAYERBOTS_TOCJORMUNGARSCOMMON_H

#include "NorthrendBeastsCommon.h"

namespace ToCNorthrendBeasts
{
inline constexpr uint32 SPELL_PARALYTIC_TOXIN = 66823;
inline constexpr uint32 SPELL_BURNING_BILE = 66869;

inline constexpr float WORM_MOBILE_COMBAT_REACH = 12.0f;
inline constexpr float WORM_STATIONARY_COMBAT_REACH = 5.0f;
inline constexpr float WORM_MOBILE_MELEE_RANGE = PlayerMeleeRange(WORM_MOBILE_COMBAT_REACH);
inline constexpr float WORM_STATIONARY_MELEE_RANGE = PlayerMeleeRange(WORM_STATIONARY_COMBAT_REACH);
inline constexpr float WORM_MELEE_RING = 9.3f;
inline constexpr float WORM_SPEW_RANGE = 55.0f;
inline constexpr float WORM_SPEW_HIT_RANGE = WORM_SPEW_RANGE + DEFAULT_COMBAT_REACH;
inline constexpr float WORM_SPOT_FLOOR_RADIUS = 44.0f;
inline constexpr float WORM_TANK_OFFSET = 10.0f;
inline constexpr float WORM_SWEEP_RADIUS = 15.0f;
inline constexpr float WORM_SWEEP_TRIGGER = 16.0f;
inline constexpr float WORM_SWEEP_CLEARANCE = 18.0f;
inline constexpr float WORM_SPLASH_RADIUS = 10.0f;
inline constexpr float WORM_BILE_TRIGGER = 10.5f;
inline constexpr float WORM_BILE_CLEARANCE = 12.0f;
inline constexpr float WORM_SPREAD_TRIGGER = 10.0f;
inline constexpr float WORM_SPREAD_CLEARANCE = 13.0f;
inline constexpr float WORM_SPRAY_TRIGGER = WORM_SPLASH_RADIUS + 2.0f;
inline constexpr float WORM_SPRAY_CLEARANCE = WORM_SPLASH_RADIUS + 3.0f;
inline constexpr float WORM_MELEE_STACK_TRIGGER = WORM_MELEE_RING + WORM_SPREAD_TRIGGER;
inline constexpr float WORM_MELEE_STACK_CLEARANCE = WORM_MELEE_RING + WORM_SPREAD_CLEARANCE;
inline constexpr float WORM_CASTER_CLUMP_CLEARANCE = WORM_MELEE_RING + 2.0f;
inline constexpr float WORM_MELEE_STAND = WORM_MELEE_RING - 1.0f;
inline constexpr float WORM_MELEE_GROUP_DEG = 54.0f;
inline constexpr float WORM_MELEE_REAR_ARC_DEG = 108.0f;
inline constexpr float WORM_CURE_REACH = 6.0f;
inline constexpr float WORM_CURE_TRIGGER = 8.0f;
inline constexpr float WORM_RUN_REACH = 8.5f;
inline constexpr float WORM_RUN_TRIGGER = 9.0f;
inline constexpr int32 WORM_TOXIN_STUCK_SLOW = -70;
inline constexpr float WORM_HOLD_ARRIVE = 1.0f;
inline constexpr float WORM_HOLD_TRIGGER = 2.5f;
inline constexpr float WORM_SEARCH_RADIUS = 30.0f;
inline constexpr float WORM_SPEW_TRIGGER_PAD = 5.0f * RAID_PI / 180.0f;
inline constexpr float WORM_SPEW_CLEAR_PAD = 12.0f * RAID_PI / 180.0f;
inline constexpr uint32 WORM_POOL_SOON_TICKS = 5;
inline constexpr float WORM_POOL_TRIGGER_PAD = 1.0f;
inline constexpr float WORM_POOL_CLEARANCE_PAD = 2.0f;
inline constexpr uint32 WORM_WALK_LATCH_MS = 5000;
inline constexpr float FEET_CLEARANCE = 1.0f;

static_assert(WORM_SWEEP_RADIUS < WORM_SWEEP_TRIGGER && WORM_SWEEP_TRIGGER < WORM_SWEEP_CLEARANCE, "sweep band");
static_assert(WORM_SPLASH_RADIUS < WORM_BILE_TRIGGER && WORM_BILE_TRIGGER < WORM_BILE_CLEARANCE, "bile band");
static_assert(WORM_SPREAD_TRIGGER < WORM_SPREAD_CLEARANCE, "spread band");
static_assert(WORM_SPRAY_TRIGGER < WORM_SPRAY_CLEARANCE, "spray band");
static_assert(WORM_MELEE_STACK_TRIGGER < WORM_MELEE_STACK_CLEARANCE, "melee stack band");
static_assert(WORM_POOL_TRIGGER_PAD < WORM_POOL_CLEARANCE_PAD, "pool band");
static_assert(WORM_SPEW_TRIGGER_PAD < WORM_SPEW_CLEAR_PAD, "spew band");
static_assert(WORM_CURE_REACH < WORM_CURE_TRIGGER && WORM_CURE_TRIGGER < WORM_SPLASH_RADIUS,
              "a cure walk ends inside its trigger, and the trigger inside the pulse");
static_assert(WORM_CURE_REACH < WORM_RUN_REACH && WORM_RUN_REACH < WORM_RUN_TRIGGER &&
                  WORM_RUN_TRIGGER < WORM_SPLASH_RADIUS,
              "the far run band sits past the cure band and inside the pulse");
static_assert(WORM_CASTER_CLUMP_CLEARANCE < WORM_MELEE_STACK_TRIGGER,
              "the melee group circle sits inside the casters' spread circle on the worm");
static_assert(WORM_HOLD_ARRIVE < WORM_HOLD_TRIGGER, "a walk has to end inside its own trigger");
static_assert(WORM_MELEE_STAND <= WORM_MOBILE_MELEE_RANGE - 1.0f, "the melee stand is inside the role reach");
static_assert(180.0f - WORM_MELEE_GROUP_DEG >= WORM_MELEE_REAR_ARC_DEG, "the dealt stands sit in the rear arc");

struct WormPool
{
    Position pos;
    uint32 tick = 0;
    uint32 lastTick = 0;
};

struct WormGround
{
    Position from;
    float speed = 1.0f;
    std::vector<WormPool> pools;
    std::vector<Position> sweeps;
    std::vector<Position> cones;
    std::vector<Position> pathCones;
    float coneArc = 0.0f;
    std::optional<HazardCircle> partner;
    std::optional<Position> rearOf;
};

struct WormReach
{
    Circles all;
    Circles any;
    Circles floors;
};

bool IsWormSubmerged(Unit* worm);
bool IsWormMobile(Unit* worm);
float WormSpewHalfArc(PlayerbotAI* botAI);
float HalfArcOf(uint32 tickSpellId);

uint32 PoolTicksIn(uint32 ms);
float PoolRadiusIn(WormPool const& pool, uint32 ticks = 0);

bool InCone(Position const& cone, Position const& at, float halfArc);
bool InSpewDanger(Position const& cone, Position const& at, float halfArc);
bool SpewBlocksWalk(Position const& from, Position const& to, Position const& cone, float halfArc);

WormGround GroundFrom(Player* bot, std::vector<WormPool> const& pools);
bool PathBlocked(WormGround const& ground, Position const& from, Position const& to, bool poolsOnly);
char const* SpotFailure(WormGround const& ground, Position const& from, Position const& to, bool fleeing,
                        bool crossing = false);
bool Reaches(WormReach const& reach, Position const& at, float slack = 0.0f);

uint32 PinnedCastRemainingMs(Player* player);
Position Jittered(Unit* unit);
}

#endif
