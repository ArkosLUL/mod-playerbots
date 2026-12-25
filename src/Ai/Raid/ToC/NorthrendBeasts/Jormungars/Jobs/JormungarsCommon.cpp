/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JormungarsCommon.h"

#include <algorithm>

#include "InstanceScript.h"
#include "Spell.h"
#include "SpellMgr.h"
#include "ToCEncounterGate.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr uint32 MODEL_ACIDMAW_MOBILE = 29816;
constexpr uint32 MODEL_DREADSCALE_MOBILE = 24564;
constexpr uint32 SPELL_ACIDIC_SPEW_TICK = 66819;
constexpr float WORM_SPEW_REACH = WORM_SPEW_HIT_RANGE + 1.0f;
constexpr float WORM_SPEW_DEFAULT_HALF_ARC = 12.0f * RAID_PI / 180.0f;
constexpr float WORM_POOL_BASE_RADIUS = 2.0f;
constexpr float WORM_POOL_GROWTH_PER_TICK = 0.3f;
constexpr float WORM_POOL_PATH_PAD = 1.0f;
constexpr float WORM_PREFER_JITTER = 0.5f;
constexpr double PREFER_JITTER_STEP = 2.39996;
constexpr float SPEW_PATH_STEP = 1.0f;
constexpr float SPEW_EXIT_SLACK = 4.0f;

bool ShowsMobile(Unit* worm)
{
    uint32 const displayId = worm->GetNativeDisplayId();
    return displayId == MODEL_ACIDMAW_MOBILE || displayId == MODEL_DREADSCALE_MOBILE;
}

Creature* OtherLivingWorm(Unit* worm)
{
    InstanceScript* instance = worm->GetInstanceScript();
    if (!instance)
        return nullptr;

    bool const acidmaw = worm->GetEntry() == static_cast<uint32>(ToCNpcs::NPC_ACIDMAW);
    Creature* other =
        worm->GetMap()->GetCreature(instance->GetGuidData(acidmaw ? TOC_DATA_DREADSCALE : TOC_DATA_ACIDMAW));
    return other && other->IsAlive() ? other : nullptr;
}

float AngleOffFacing(Position const& origin, Position const& at)
{
    return TurnBetween(origin.GetOrientation(), origin.GetAngle(&at));
}

bool CircleBlocksWalk(Position const& from, Position const& to, Position const& centre, float radius)
{
    if (centre.GetExactDist2d(from) >= radius)
        return EncounterHelpers::SegmentCrossesCircle(from, to, HazardCircle(centre, radius));

    float const outward = (to.GetPositionX() - from.GetPositionX()) * (from.GetPositionX() - centre.GetPositionX()) +
                          (to.GetPositionY() - from.GetPositionY()) * (from.GetPositionY() - centre.GetPositionY());
    return outward <= 0.0f || centre.GetExactDist2d(to) < radius;
}

float SpewSideExit(Position const& cone, Position const& at, float halfArc)
{
    float const ax = std::cos(cone.GetOrientation());
    float const ay = std::sin(cone.GetOrientation());
    float const px = at.GetPositionX() - cone.GetPositionX();
    float const py = at.GetPositionY() - cone.GetPositionY();
    float const along = px * ax + py * ay;
    if (along <= 0.0f)
        return 0.0f;

    auto const halfChord = [along](float radius) { return std::sqrt(std::max(radius * radius - along * along, 0.0f)); };
    float const coneEdge = std::min(along * std::tan(halfArc), halfChord(WORM_SPEW_REACH));
    return std::max(std::max(coneEdge, halfChord(WORM_TANK_OFFSET)) - std::fabs(px * ay - py * ax), 0.0f);
}
}

bool IsWormSubmerged(Unit* worm) { return worm->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE); }

bool IsWormMobile(Unit* worm)
{
    if (!IsWormSubmerged(worm))
        return ShowsMobile(worm);

    Creature* other = OtherLivingWorm(worm);
    return !ShowsMobile(other && !IsWormSubmerged(other) ? other : worm);
}

float WormSpewHalfArc(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return HalfArcOf(bot ? sSpellMgr->GetSpellIdForDifficulty(SPELL_ACIDIC_SPEW_TICK, bot) : SPELL_ACIDIC_SPEW_TICK);
}

float HalfArcOf(uint32 tickSpellId)
{
    SpellCone const* cone = sSpellMgr->GetSpellCone(tickSpellId);
    return cone ? static_cast<float>(cone->cone_degrees) * RAID_PI / 360.0f : WORM_SPEW_DEFAULT_HALF_ARC;
}

uint32 PoolTicksIn(uint32 ms) { return (ms + 999) / 1000; }

float PoolRadiusIn(WormPool const& pool, uint32 ticks)
{
    return WORM_POOL_BASE_RADIUS +
           WORM_POOL_GROWTH_PER_TICK * static_cast<float>(std::min(pool.tick + ticks, pool.lastTick));
}

bool InCone(Position const& cone, Position const& at, float halfArc)
{
    return cone.GetExactDist2d(at) <= WORM_SPEW_REACH && AngleOffFacing(cone, at) <= halfArc;
}

bool InSpewDanger(Position const& cone, Position const& at, float halfArc)
{
    return InCone(cone, at, halfArc) ||
           (cone.GetExactDist2d(at) < WORM_TANK_OFFSET && AngleOffFacing(cone, at) < RAID_PI / 2.0f);
}

bool SpewBlocksWalk(Position const& from, Position const& to, Position const& cone, float halfArc)
{
    float const length = from.GetExactDist2d(to);
    bool inside = InSpewDanger(cone, from, halfArc);
    float const budget = inside ? SpewSideExit(cone, from, halfArc) + SPEW_EXIT_SLACK : 0.0f;
    uint32 const steps = std::max<uint32>(1, static_cast<uint32>(std::ceil(length / SPEW_PATH_STEP)));
    for (uint32 step = 1; step <= steps; ++step)
    {
        float const share = static_cast<float>(step) / static_cast<float>(steps);
        Position const at(from.GetPositionX() + (to.GetPositionX() - from.GetPositionX()) * share,
                          from.GetPositionY() + (to.GetPositionY() - from.GetPositionY()) * share);
        bool const in = InSpewDanger(cone, at, halfArc);
        if (in && (!inside || length * share > budget))
            return true;

        inside = in;
    }
    return inside;
}

WormGround GroundFrom(Player* bot, std::vector<WormPool> const& pools)
{
    WormGround ground;
    ground.from = bot->GetPosition();
    ground.speed = std::max(bot->GetSpeed(MOVE_RUN), 1.0f);
    ground.pools = pools;
    return ground;
}

bool PathBlocked(WormGround const& ground, Position const& from, Position const& to, bool poolsOnly)
{
    float const walked = ground.from.GetExactDist2d(from) + from.GetExactDist2d(to);
    uint32 const ticks = static_cast<uint32>(std::ceil(walked / ground.speed));
    auto const crossed = [&](Position const& centre, float radius)
    { return CircleBlocksWalk(from, to, centre, radius); };
    return std::ranges::any_of(ground.pools, [&](WormPool const& pool)
                               { return crossed(pool.pos, PoolRadiusIn(pool, ticks) + WORM_POOL_PATH_PAD); }) ||
           (!poolsOnly && (std::ranges::any_of(ground.sweeps, [&](Position const& worm)
                                               { return crossed(worm, WORM_SWEEP_TRIGGER); }) ||
                           std::ranges::any_of(ground.pathCones, [&](Position const& cone)
                                               { return SpewBlocksWalk(from, to, cone, ground.coneArc); })));
}

char const* SpotFailure(WormGround const& ground, Position const& from, Position const& to, bool fleeing,
                        bool crossing)
{
    if (ARENA_CENTER.GetExactDist2d(to) > WORM_SPOT_FLOOR_RADIUS)
        return "path";

    if (std::ranges::any_of(ground.cones, [&](Position const& cone) { return InSpewDanger(cone, to, ground.coneArc); }))
        return "spew";

    if (!fleeing && ground.partner && ground.partner->first.GetExactDist2d(to) > ground.partner->second)
        return "target";

    if (!fleeing && ground.rearOf && AngleOffFacing(*ground.rearOf, to) < Radians(WORM_MELEE_REAR_ARC_DEG))
        return "melee";

    return !crossing && PathBlocked(ground, from, to, false) ? "path" : nullptr;
}

bool Reaches(WormReach const& reach, Position const& at, float slack)
{
    auto const inside = [&](HazardCircle const& circle)
    { return circle.first.GetExactDist2d(at) <= circle.second + slack; };
    return std::ranges::all_of(reach.all, inside) && (reach.any.empty() || std::ranges::any_of(reach.any, inside)) &&
           ClearOf(reach.floors, at);
}

uint32 PinnedCastRemainingMs(Player* player)
{
    if (!player->IsMovementPreventedByCasting())
        return 0;

    int32 remaining = 0;
    for (auto const& [slot, running] : {std::pair(CURRENT_GENERIC_SPELL, SPELL_STATE_PREPARING),
                                        std::pair(CURRENT_CHANNELED_SPELL, SPELL_STATE_CASTING)})
        if (Spell* cast = player->GetCurrentSpell(slot); cast && cast->getState() == running)
            remaining = std::max(remaining, cast->GetCastTimeRemaining());

    return static_cast<uint32>(remaining);
}

Position Jittered(Unit* unit)
{
    double const angle = std::fmod(static_cast<double>(unit->GetGUID().GetCounter()) * PREFER_JITTER_STEP, 2.0 * M_PI);
    return Offset(*unit, static_cast<float>(angle), WORM_PREFER_JITTER);
}
}
