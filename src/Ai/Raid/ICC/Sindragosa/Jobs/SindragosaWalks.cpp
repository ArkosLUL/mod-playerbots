/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaWalks.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "GameObject.h"
#include "SindragosaBeacons.h"
#include "SindragosaBuffet.h"
#include "SindragosaTargets.h"
#include "SindragosaTombModel.h"
#include "SindragosaUnchained.h"
#include "Map.h"
#include "PathGenerator.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccSindragosa
{
namespace
{
constexpr float PARK = 1.0f;
constexpr float UNPARK = 2.5f;
static_assert(PARK < UNPARK, "a walk has to end inside its own trigger");
constexpr float FLOOR_Z_SLACK = 10.0f;
constexpr float EDGE_KEEP = 2.0f;
constexpr float EDGE_STEP = 0.5f;
constexpr float SPLASH_TRIGGER = 12.0f;
constexpr float SPLASH_CLEAR = 13.5f;
constexpr float SPLASH_RADIUS = 10.0f;
constexpr float LAST_SPLASH_TRIGGER = SPLASH_RADIUS + 1.0f;
static_assert(SPLASH_TRIGGER >= LAST_SPLASH_TRIGGER + PARK, "a parked bot must stay out of its own dodge");
constexpr float SPLASH_SWEEP = 25.0f;
constexpr uint32 SPLASH_RETRY_MS = 1000;
constexpr int32 SPLASH_LAND_MARGIN_MS = 500;
constexpr float SPLASH_OUT_TURNS[] = {0.0f, 30.0f, -30.0f, 60.0f, -60.0f, 90.0f, -90.0f, 120.0f, -120.0f};
constexpr float STAGE_DETOUR_DEG = 270.0f;
constexpr float STAGE_DETOUR_MIN = 12.0f;
constexpr float STAGE_DETOUR_STEP = 3.0f;
constexpr uint8 STAGE_DETOUR_STEPS = 6;
constexpr float BOMB_HIDE_BEHIND = 3.5f;
constexpr float BOMB_TOMB_MIN = 3.0f;
constexpr uint32 MELEE_HIDE_STACKS = 2;
constexpr int32 TICK_LEAD_MS = 500;
constexpr int32 TICK_REACT_MS = 200;
constexpr int32 TICK_HOLD_MS = 1000;
constexpr int32 TICK_OUT_LEAST_MS = 1500;
constexpr int32 HIDE_LEAVE_MS = 3000;
constexpr float SHADOW_NEAR = 16.5f;
constexpr float SHADOW_STEP = 1.0f;
constexpr float SHADOW_INSIDE = 1.0f;
constexpr float BUFFET_SIGHT_REACH = 0.7f;
constexpr float RAID_BAND_MIN = 28.0f;
constexpr float RAID_BAND_MAX = 36.0f;
constexpr float LAST_RAID_OFF_TOMB = SPLASH_TRIGGER + 0.3f;
constexpr float LAST_RAID_TURN_MIN = 24.0f;
constexpr float LAST_RAID_TURN_MAX = 54.0f;
constexpr float LAST_RAID_TURN_STEP = 2.0f;
constexpr float FAR_SHADOW_MAX = 51.0f;
constexpr float FAR_SHADOW_MIN = 47.0f;
constexpr float FAR_SHADOW_STEP = 1.0f;
constexpr float FAR_SHADOW_SIDE = 0.5f;
constexpr float FAR_SHADOW_KEEP = BACKLASH_KEEP + 0.3f;
constexpr float FAR_HIDE_KEEP = CARRIER_CROWD + 0.5f;
constexpr float FAR_HIDE_LEAST = 5.0f;
constexpr float LAST_MELEE_OFF_HER = 20.5f;
constexpr float LAST_MELEE_OFF_TOMB = SPLASH_TRIGGER + 0.2f;
constexpr float LAST_MELEE_REACH = 21.0f;
constexpr float LAST_CLEAVE_KEEP = 21.5f;
constexpr float LAST_CLEAVE_TOMB = 8.6f;
constexpr float LAST_CLEAVE_BODY = 4.0f;
constexpr float FREE_WAIT_OFF = SPLASH_TRIGGER + PARK;
constexpr float FREE_WAIT_TURN_DEG = 20.0f;
constexpr uint8 FREE_WAIT_TURNS = 6;
constexpr float FREE_WAIT_REPICK = 2.0f;
constexpr uint32 FREE_WAIT_LINGER_MS = 1500;
constexpr float ESCAPE_TOMB_KEEP = 8.0f;
constexpr float STAND_TURN_DEG = 10.0f;
constexpr uint8 STAND_TURNS = 6;
constexpr float TOUT_TURNS[] = {0.0f, 15.0f, -15.0f, 30.0f, -30.0f};
constexpr float FREE_OUT_TURNS[] = {0.0f, 15.0f, 30.0f};
constexpr float STEP_TURNS[] = {0.0f, 15.0f, -15.0f, 30.0f, -30.0f};
constexpr float RAID_COLD_TURNS[] = {0.0f, 15.0f, -15.0f, 30.0f, -30.0f, 45.0f, -45.0f, 60.0f, -60.0f};
constexpr float RAID_COLD_WIDE_TURNS[] = {75.0f, -75.0f, 90.0f, -90.0f, 105.0f, -105.0f, 120.0f, -120.0f};
constexpr float LEAP_TURNS[] = {0.0f, 10.0f, -10.0f, 15.0f, -15.0f, 20.0f, -20.0f, 25.0f, -25.0f, 30.0f, -30.0f};
constexpr float LEAP_TOMB_KEEP = 5.0f;
constexpr int32 BOMB_HIDE_MARGIN_MS = 1000;
constexpr uint32 TOMBS_LAND_MS = 250;
constexpr float TOMB_PAIR_NEAR = 6.0f;
constexpr int32 HIDE_WALK_LEAD_MS = 2000;
constexpr float HIDE_REPICK = 0.5f;
constexpr float HIDE_REPICK_MOVING = 2.0f;
constexpr float HIDE_STEP_IN = 1.0f;
constexpr uint8 HIDE_STEPS_IN = 2;
constexpr float BLOCK_KEEP = 2.5f;
constexpr float COLD_CLEAR = 26.0f;
constexpr float COLD_SPOT_LOST = 25.5f;
constexpr float NITRO_MARGIN_MS = 500.0f;
constexpr float TANK_HEAL_PCT = 50.0f;
constexpr float TAIL_WAIT_MARGIN_MS = 1000.0f;
constexpr int32 TAIL_OVERDUE_MS = 6000;
constexpr int32 TAIL_SPLASH_LEAD_MS = 7000;
constexpr uint32 SPELL_SG_DEMONIC_CIRCLE_SUMMON = 48018;
constexpr uint32 SPELL_SG_DEMONIC_CIRCLE_TELEPORT = 48020;
constexpr float CIRCLE_KEEP = 3.0f;
constexpr float CIRCLE_REACH = 40.0f;
constexpr uint32 SPELL_SG_DISENGAGE = 781;
constexpr uint32 SPELL_SG_BLINK = 1953;
constexpr float DISENGAGE_LEAP = 15.5f;
constexpr float BLINK_LEAP = 20.0f;

enum class StandKind : uint8
{
    None,
    Tank,
    Melee,
    Flank,
    Ranged,
    Healer,
    HolderHealer,
    Stage
};

bool CanChase(SgState const& st, Creature* boss)
{
    return boss->IsInCombat() && st.phase != IccSindragosaPhaseId::Air && !boss->IsMovementPreventedByCasting();
}

bool WaitsForHer(SgState const& st, Player* bot, Creature* boss)
{
    // She does not stop at melee range while an ice block hides him, so he must not wait there.
    return st.holder == bot->GetGUID() && CanChase(st, boss) && boss->GetVictim() == bot &&
           boss->IsWithinLOSInMap(bot) &&
           (boss->isMoving() || bot->GetExactDist2d(boss) > boss->GetMeleeRange(bot));
}

Position Behind(Position const& from, Position const& cover, float behind)
{
    float const dx = cover.GetPositionX() - from.GetPositionX();
    float const dy = cover.GetPositionY() - from.GetPositionY();
    float const len = std::max(std::sqrt(dx * dx + dy * dy), 0.001f);
    return Position(cover.GetPositionX() + dx / len * behind, cover.GetPositionY() + dy / len * behind,
                    cover.GetPositionZ());
}

bool FloorSpot(Player* bot, Position const& wanted, Position& out)
{
    Position const floor = ValidateStaticFloorPoint(bot, wanted);
    if (floor.GetExactDist2d(wanted) > FLOOR_TOLERANCE ||
        std::fabs(floor.GetPositionZ() - ICC_SG_LAND.GetPositionZ()) > FLOOR_LEVEL_SLACK)
        return false;

    out = floor;
    return true;
}

bool GroundAt(Player* bot, Position const& from, float x, float y, float& z)
{
    z = bot->GetMapWaterOrGroundLevel(x, y, from.GetPositionZ());
    return z > INVALID_HEIGHT && std::fabs(z - from.GetPositionZ()) <= FLOOR_Z_SLACK;
}

bool EdgeSpot(Player* bot, Position const& from, Position const& wanted, Position& out)
{
    float const length = from.GetExactDist2d(wanted);
    if (length <= EDGE_KEEP)
        return false;

    float const dx = (wanted.GetPositionX() - from.GetPositionX()) / length;
    float const dy = (wanted.GetPositionY() - from.GetPositionY()) / length;
    float z = from.GetPositionZ();
    float solid = 0.0f;
    while (solid < length)
    {
        float const next = std::min(solid + EDGE_STEP, length);
        if (!GroundAt(bot, from, from.GetPositionX() + dx * next, from.GetPositionY() + dy * next, z))
            break;

        solid = next;
    }

    float const reach = solid < length ? std::max(solid - EDGE_KEEP, 0.0f) : length;
    float const x = from.GetPositionX() + dx * reach;
    float const y = from.GetPositionY() + dy * reach;
    if (!GroundAt(bot, from, x, y, z))
        return false;

    out = Position(x, y, z);
    return true;
}

Position FloorOrEdge(Player* bot, Position const& from, Position const& wanted)
{
    Position spot;
    if (FloorSpot(bot, wanted, spot) || EdgeSpot(bot, from, wanted, spot))
        return spot;

    return wanted;
}

bool TombFloorSpot(Player* bot, Position const& tomb, Position const& wanted, Position& out)
{
    return FloorSpotFrom(bot, tomb, wanted, FLOOR_Z_SLACK, out);
}

bool HideSpot(Player* bot, Position const& from, Position const& tomb, float behind, Position& out)
{
    for (uint8 step = 0; step <= HIDE_STEPS_IN && behind - step * HIDE_STEP_IN >= BLOCK_KEEP; ++step)
        if (TombFloorSpot(bot, tomb, Behind(from, tomb, behind - step * HIDE_STEP_IN), out))
            return true;

    return false;
}

bool SeenByHer(Player* bot, Creature* boss, Position const& spot)
{
    float const eye = spot.GetPositionZ() + bot->GetCollisionHeight();
    Position const from = boss->GetHitSpherePointFor(Position(spot.GetPositionX(), spot.GetPositionY(), eye), 0.0f,
                                                     boss->GetCombatReach() * BUFFET_SIGHT_REACH);
    return bot->GetMap()->isInLineOfSight(from.GetPositionX(), from.GetPositionY(), from.GetPositionZ(),
                                          spot.GetPositionX(), spot.GetPositionY(), eye, bot->GetPhaseMask(),
                                          LINEOFSIGHT_CHECK_GOBJECT_M2, VMAP::ModelIgnoreFlags::Nothing);
}

bool ReachesHolder(Player* bot, Player* holder, Position const& spot)
{
    return holder->GetExactDist2d(spot) <= HEAL_REACH &&
           bot->GetMap()->isInLineOfSight(spot.GetPositionX(), spot.GetPositionY(),
                                          spot.GetPositionZ() + bot->GetCollisionHeight(), holder->GetPositionX(),
                                          holder->GetPositionY(), holder->GetPositionZ() + holder->GetCollisionHeight(),
                                          bot->GetPhaseMask(), LINEOFSIGHT_ALL_CHECKS, VMAP::ModelIgnoreFlags::Nothing);
}

TombHide OffFarShadow(SgState const& st, Position const& her, Position const& tomb, TombHide hide)
{
    while (st.stands.farValid && hide.behind > FAR_HIDE_LEAST &&
           HideFrom(her, tomb, hide).GetExactDist2d(st.stands.farShadow) < FAR_HIDE_KEEP)
        hide.behind = std::max(hide.behind - HIDE_STEP_IN, FAR_HIDE_LEAST);

    return hide;
}

bool StepIntoShadow(Player* bot, Creature* boss, Position const& tomb, float behind, Position const& from,
                    Position& out)
{
    Position const to = Behind(boss->GetPosition(), tomb, behind);
    float const length = from.GetExactDist2d(to);
    float const bearing = BearingDeg(from, to);
    for (float at = 0.0f; at < length; at += SHADOW_STEP)
    {
        if (SeenByHer(bot, boss, PolarSpot(from, {bearing, at})))
            continue;

        Position spot;
        if (TombFloorSpot(bot, tomb, PolarSpot(from, {bearing, std::min(at + SHADOW_INSIDE, length)}), spot) &&
            !SeenByHer(bot, boss, spot))
        {
            out = spot;
            return true;
        }
    }

    return false;
}

bool LastHide(SgState const& st, SgBotState const& bs, Player* bot, Creature* boss, TombInfo const& tomb, bool dodge,
              Position& out)
{
    Position const her = boss->GetPosition();
    if (IsTankPlayer(bot))
        return HideSpot(bot, her, tomb.pos, BUFFET_HIDE_BEHIND, out);

    bool const tankSide = IsHealer(bot) && bs.holderSide;
    bool const melee = !dodge && !IsHealer(bot) && !PlayerbotAI::IsRanged(bot);
    Player* holder = tankSide ? PlayerOf(bot, st.holder) : nullptr;
    Position const here = bot->GetPosition();
    bool const offCarrier = !st.stands.farValid || here.GetExactDist2d(st.stands.farShadow) > CARRIER_CROWD;
    if (!melee && offCarrier && here.GetExactDist2d(her) >= COLD_CLEAR &&
        here.GetExactDist2d(tomb.pos) <= SHADOW_NEAR && !SeenByHer(bot, boss, here) &&
        (!holder || ReachesHolder(bot, holder, here)))
    {
        out = here;
        return true;
    }

    TombHide hide = tankSide ? HOLDER_HEALER_HIDE : melee ? MELEE_HIDE : RANGED_HIDE;
    if (!dodge)
        hide = OffFarShadow(st, her, tomb.pos, hide);

    if (!tankSide && (IsHealer(bot) || PlayerbotAI::IsRanged(bot)) &&
        StepIntoShadow(bot, boss, tomb.pos, hide.behind, IsHealer(bot) ? HealerStand(st) : RangedStand(st), out))
        return true;

    for (float turn : {hide.turn, 0.0f})
    {
        Position spot;
        if (TombFloorSpot(bot, tomb.pos, HideFrom(her, tomb.pos, {turn, hide.behind}), spot) &&
            !SeenByHer(bot, boss, spot) && (!holder || ReachesHolder(bot, holder, spot)))
        {
            out = spot;
            return true;
        }
    }

    return HideSpot(bot, her, tomb.pos, BUFFET_HIDE_BEHIND, out);
}

Position FloorStand(Player* bot, Position const& anchor, Polar const& polar)
{
    Position const tail = PolarSpot(anchor, TAIL_SMASH);
    float const toTail = TowardTail(polar.deg) * STAND_TURN_DEG;
    for (uint8 turn = 0; turn <= STAND_TURNS; ++turn)
    {
        Position const wanted = PolarSpot(anchor, {polar.deg + turn * toTail, polar.r});
        if (turn && wanted.GetExactDist2d(tail) < TAIL_KEEP)
            break;

        Position spot;
        if (FloorSpot(bot, wanted, spot))
            return spot;
    }

    return FloorOrEdge(bot, anchor, PolarSpot(anchor, polar));
}

bool LastRaidSpot(Player* bot, SgStands const& stands, Position const* carriers, Position& out)
{
    float const line = BearingDeg(stands.anchor, stands.tomb);
    for (float turn = LAST_RAID_TURN_MIN; turn <= LAST_RAID_TURN_MAX; turn += LAST_RAID_TURN_STEP)
    {
        Position const wanted = PolarSpot(stands.tomb, {line - turn, LAST_RAID_OFF_TOMB});
        if (carriers && wanted.GetExactDist2d(*carriers) < FAR_SHADOW_KEEP)
            continue;

        Position spot;
        if (FloorSpot(bot, wanted, spot) && spot.GetExactDist2d(stands.tomb) >= SPLASH_TRIGGER &&
            (!carriers || spot.GetExactDist2d(*carriers) >= BACKLASH_KEEP))
        {
            out = spot;
            return true;
        }
    }

    return false;
}

bool FindFarShadow(Player* bot, SgStands& stands)
{
    float const line = BearingDeg(stands.anchor, stands.tomb);
    for (float off = FAR_SHADOW_MAX; off >= FAR_SHADOW_MIN; off -= FAR_SHADOW_STEP)
        if (FloorSpotFrom(bot, stands.tomb,
                          PolarSpot(PolarSpot(stands.anchor, {line, off}), {line + 90.0f, FAR_SHADOW_SIDE}),
                          FLOOR_LEVEL_SLACK, stands.farShadow) &&
            LastRaidSpot(bot, stands, &stands.farShadow, stands.lastRaid))
            return true;

    return false;
}

Position LastHolderHealerStand(Player* bot, SgStands const& stands)
{
    Position wanted = PolarSpot(stands.anchor, STAND_HOLDER_HEALER);
    if (stands.farValid && wanted.GetExactDist2d(stands.farShadow) < FAR_SHADOW_KEEP)
        wanted = PolarSpot(stands.farShadow, {BearingDeg(stands.farShadow, wanted), FAR_SHADOW_KEEP});

    Position spot;
    return FloorSpot(bot, wanted, spot) ? spot : FloorStand(bot, stands.anchor, STAND_HOLDER_HEALER);
}

Position LastMeleeStand(Player* bot, Position const& her, Position const& tomb)
{
    float const off = her.GetExactDist2d(tomb);
    float const reach = LAST_MELEE_OFF_HER;
    float const cosine = (off * off + reach * reach - LAST_MELEE_OFF_TOMB * LAST_MELEE_OFF_TOMB) / (2.0f * off * reach);
    float const turn = std::acos(std::clamp(cosine, -1.0f, 1.0f)) * 180.0f / static_cast<float>(M_PI);
    if (Position spot; FloorSpot(bot, PolarSpot(her, {BearingDeg(her, tomb) + turn, reach}), spot))
        return spot;

    return FloorStand(bot, her, STAND_MELEE);
}

bool IsHolderOrSwapper(SgState const& st, Player* bot)
{
    return st.holder == bot->GetGUID() || (st.swapper == bot->GetGUID() && !st.swapMissed);
}

float NearestHazard(std::vector<Position> const& hazards, Position const& pos)
{
    float nearest = 1000.0f;
    for (Position const& hazard : hazards)
        nearest = std::min(nearest, hazard.GetExactDist2d(pos));

    return nearest;
}

ObjectGuid FallingTank(SgState const& st, SgBotState const& bs, Player* bot)
{
    if (!IsHealer(bot) || bs.unchainedHeld || IsBeaconed(bot))
        return ObjectGuid::Empty;

    Player* lowest = nullptr;
    for (Player* member : MembersOnMap(bot))
    {
        float const health = member->GetHealthPct();
        if ((!IsTankPlayer(member) && RoleOf(st, member) == TankRole::None) || !member->IsAlive() ||
            IsTombed(member) || health >= TANK_HEAL_PCT || (lowest && health >= lowest->GetHealthPct()) ||
            bot->GetExactDist2d(member) > HEAL_REACH || !bot->IsWithinLOSInMap(member))
            continue;

        lowest = member;
    }

    return lowest ? lowest->GetGUID() : ObjectGuid::Empty;
}

bool TailWaitDue(SgState const& st, Player* bot, Creature* boss, Position const& to, uint32 now)
{
    float const speed = bot->GetSpeed(MOVE_RUN);
    if (!boss->IsInCombat() || st.phase == IccSindragosaPhaseId::Air || !st.tailHitMs || speed <= 0.0f ||
        IsHolderOrSwapper(st, bot) || IsBeaconed(bot) || bot->HasAura(SPELL_SG_INSTABILITY))
        return false;

    int32 const left = static_cast<int32>(st.tailHitMs - now);
    Position const tail = TailSmashPoint(boss);
    Position const from = bot->GetPosition();
    float const fromTail = from.GetExactDist2d(tail);
    float const dx = to.GetPositionX() - from.GetPositionX();
    float const dy = to.GetPositionY() - from.GetPositionY();
    float const len = std::sqrt(dx * dx + dy * dy);
    if (left < -TAIL_OVERDUE_MS || fromTail < TAIL_KEEP || len < PARK)
        return false;

    float const along =
        ((tail.GetPositionX() - from.GetPositionX()) * dx + (tail.GetPositionY() - from.GetPositionY()) * dy) / len;
    float const offSq = fromTail * fromTail - along * along;
    if (along <= 0.0f || offSq >= TAIL_KEEP * TAIL_KEEP)
        return false;

    float const half = std::sqrt(TAIL_KEEP * TAIL_KEEP - offSq);
    if (along - half >= len)
        return false;

    float const exitMs = std::min(along + half, len) / speed * 1000.0f;
    return static_cast<float>(left) < exitMs + TAIL_WAIT_MARGIN_MS;
}

bool TailDodgeDue(SgState const& st, Player* bot, Creature* boss, std::vector<Position> const& hazards, uint32 now,
                  Position& out)
{
    float const speed = bot->GetSpeed(MOVE_RUN);
    if (!boss->IsInCombat() || st.phase == IccSindragosaPhaseId::Air || !st.tailHitMs || speed <= 0.0f ||
        IsHolderOrSwapper(st, bot) || IsTombed(bot) || IsBeaconed(bot) || bot->HasAura(SPELL_SG_INSTABILITY))
        return false;

    int32 const left = static_cast<int32>(st.tailHitMs - now);
    bool const cold = ColdCast(boss) != nullptr;
    if (left < -TAIL_OVERDUE_MS || bot->GetExactDist2d(TailSmashPoint(boss)) >= TAIL_KEEP ||
        (cold && bot->GetExactDist2d(boss) <= COLD_RANGE))
        return false;

    float const fx = std::cos(boss->GetOrientation());
    float const fy = std::sin(boss->GetOrientation());
    float const rx = bot->GetPositionX() - boss->GetPositionX();
    float const ry = bot->GetPositionY() - boss->GetPositionY();
    float const ahead = rx * fx + ry * fy;
    float const side = ry * fx - rx * fy;
    float const fromTailAhead = ahead + TAIL_SMASH.r;
    float const fromTail = std::sqrt(fromTailAhead * fromTailAhead + side * side);
    float const stepOut = TAIL_KEEP + PARK;
    if (static_cast<float>(left) >= (fromTail + stepOut + FLOOR_TOLERANCE) / speed * 1000.0f + TAIL_WAIT_MARGIN_MS)
        return false;

    float const lateralAhead = std::min(ahead, 0.0f);
    float const lateralBack = lateralAhead + TAIL_SMASH.r;
    float const lateralSide = std::sqrt(std::max(stepOut * stepOut - lateralBack * lateralBack, 0.0f));
    float const sideSign = side > 0.0f ? 1.0f : -1.0f;

    std::vector<std::tuple<float, float, bool>> exits;
    if (fromTail > PARK && fromTailAhead / fromTail * stepOut - TAIL_SMASH.r <= 0.0f)
        exits.emplace_back(fromTailAhead / fromTail * stepOut - TAIL_SMASH.r, side / fromTail * stepOut, false);

    exits.emplace_back(lateralAhead, sideSign * lateralSide, false);
    exits.emplace_back(lateralAhead, -sideSign * lateralSide, true);
    for (auto const& [exitAhead, exitSide, across] : exits)
    {
        Position const wanted(boss->GetPositionX() + exitAhead * fx - exitSide * fy,
                              boss->GetPositionY() + exitAhead * fy + exitSide * fx, boss->GetPositionZ());
        Position spot;
        if (!FloorSpot(bot, wanted, spot) || (cold && spot.GetExactDist2d(boss) <= COLD_RANGE) ||
            NearestHazard(hazards, spot) < SPLASH_TRIGGER)
            continue;

        float const walkMs = bot->GetExactDist2d(spot) / speed * 1000.0f;
        if (across && walkMs > static_cast<float>(left))
            continue;

        if (static_cast<float>(left) >= walkMs + TAIL_WAIT_MARGIN_MS)
            return false;

        out = spot;
        return true;
    }

    return false;
}

bool UnchainedWalkSplashes(SgState const& st, Player* bot, Position const& node, bool waited)
{
    return IsHeroic(bot) && bot->HasAura(SPELL_SG_INSTABILITY) &&
           (waited || NearestHazard(st.nonCarriers, bot->GetPosition()) > BACKLASH_KEEP) &&
           !SegmentClear(st.nonCarriers, bot->GetPosition(), node, BACKLASH_KEEP);
}

bool DetourWalkClear(Player* bot, std::vector<Position> const& hazards, Position const& way)
{
    PathGenerator path(bot);
    if (!path.CalculatePath(way.GetPositionX(), way.GetPositionY(), way.GetPositionZ(), false) ||
        path.GetPathType() != PATHFIND_NORMAL || path.GetPath().empty())
        return false;

    G3D::Vector3 const& end = path.GetPath().back();
    if (way.GetExactDist2d(end.x, end.y) > FLOOR_TOLERANCE)
        return false;

    Position from = bot->GetPosition();
    for (G3D::Vector3 const& point : path.GetPath())
    {
        Position const to(point.x, point.y, point.z);
        if (!SegmentClear(hazards, from, to, SPLASH_TRIGGER))
            return false;

        from = to;
    }

    return true;
}

bool StageDetour(Player* bot, std::vector<Position> const& hazards, Position const& stage, Position& out)
{
    Position const from = bot->GetPosition();
    std::vector<std::pair<float, Position>> ways;
    for (float side : {STAGE_DETOUR_DEG, STAGE_DETOUR_DEG + 180.0f})
        for (uint8 step = 0; step <= STAGE_DETOUR_STEPS; ++step)
        {
            Position const way = PolarSpot(stage, {side, STAGE_DETOUR_MIN + step * STAGE_DETOUR_STEP});
            if (NearestHazard(hazards, way) >= SPLASH_TRIGGER && SegmentClear(hazards, from, way, SPLASH_TRIGGER))
                ways.emplace_back(from.GetExactDist2d(way) + way.GetExactDist2d(stage), way);
        }

    std::sort(ways.begin(), ways.end(),
              [](std::pair<float, Position> const& a, std::pair<float, Position> const& b) { return a.first < b.first; });
    for (auto const& entry : ways)
        if (DetourWalkClear(bot, hazards, entry.second))
        {
            out = entry.second;
            return true;
        }

    return false;
}

bool EscapeFouled(SgState const& st, std::vector<Position> const& hazards, Position const& spot)
{
    return NearestHazard(hazards, spot) < SPLASH_TRIGGER ||
           std::any_of(st.tombs.begin(), st.tombs.end(),
                       [&](TombInfo const& tomb) { return tomb.pos.GetExactDist2d(spot) < ESCAPE_TOMB_KEEP; });
}

template <size_t N>
Position TankColdSpot(Player* bot, Position const& her, Polar const& out, float const (&turns)[N], float sign = 1.0f)
{
    for (float turn : turns)
        if (Position spot; FloorSpot(bot, PolarSpot(her, {out.deg + sign * turn, out.r}), spot))
            return spot;

    return FloorOrEdge(bot, her, PolarSpot(her, out));
}

bool SpellReady(Player* bot, uint32 spellId)
{
    return bot->HasSpell(spellId) && !bot->GetSpellHistory()->HasCooldown(spellId);
}

bool InRaidBand(Position const& spot, Position const& her)
{
    float const off = spot.GetExactDist2d(her);
    return off >= RAID_BAND_MIN && off <= RAID_BAND_MAX;
}

GameObject* UsableCircle(SgState const& st, Player* bot)
{
    GameObject* circle =
        bot->getClass() == CLASS_WARLOCK ? bot->GetGameObject(SPELL_SG_DEMONIC_CIRCLE_SUMMON) : nullptr;
    return circle && circle->GetExactDist2d(RangedStand(st)) <= CIRCLE_KEEP ? circle : nullptr;
}

Position RaidColdSpot(SgState const& st, Player* bot, Creature* boss, Position const& own,
                      std::vector<Position> const& hazards)
{
    Position const her = boss->GetPosition();
    if (own.GetExactDist2d(her) >= COLD_CLEAR)
        return own;

    for (float turn : RAID_COLD_TURNS)
        if (Position spot; FloorSpot(bot, PolarSpot(her, {BearingDeg(her, own) + turn, STAND_RANGED.r}), spot) &&
                           !EscapeFouled(st, hazards, spot))
            return spot;

    Position const tail = TailSmashPoint(boss);
    Position best = own;
    std::pair<uint8, float> bestKey(2, 0.0f);
    for (float turn : RAID_COLD_WIDE_TURNS)
    {
        Position spot;
        if (!FloorSpot(bot, PolarSpot(her, {BearingDeg(her, own) + turn, COLD_STEP}), spot) ||
            EscapeFouled(st, hazards, spot))
            continue;

        std::pair<uint8, float> const key(spot.GetExactDist2d(tail) < TAIL_KEEP ? 1 : 0, bot->GetExactDist2d(spot));
        if (key < bestKey)
        {
            best = spot;
            bestKey = key;
        }
    }

    return best;
}

bool ShadowDodge(SgState const& st, SgBotState const& bs, Player* bot, Creature* boss,
                 std::vector<Position> const& hazards, Position& out)
{
    TombInfo const* tomb = st.phase == IccSindragosaPhaseId::Last ? FindTomb(st, st.newestTomb) : nullptr;
    if (!tomb || IsTankPlayer(bot) || (IsHeroic(bot) && bot->HasAura(SPELL_SG_INSTABILITY)))
        return false;

    bool const hidden = bs.buffetTomb == tomb->guid;
    if (IsHealer(bot) && bs.holderSide && !hidden && !BuffetStacks(bot, boss))
        return false;

    Position spot = bs.buffetSpot;
    if ((!hidden || spot.GetExactDist2d(boss) < COLD_CLEAR) && !LastHide(st, bs, bot, boss, *tomb, true, spot))
        return false;

    if (spot.GetExactDist2d(boss) < COLD_CLEAR || NearestHazard(hazards, spot) < SPLASH_TRIGGER)
        return false;

    out = spot;
    return true;
}

Position StepColdSpot(SgState const& st, Player* bot, Creature* boss, std::vector<Position> const& hazards)
{
    Position const her = boss->GetPosition();
    float const off = bot->GetExactDist2d(her);
    Polar const out{BearingDeg(her, off > BODY_KEEP ? bot->GetPosition() : MeleeStand(st)), std::max(off, COLD_STEP)};
    Position const tail = TailSmashPoint(boss);
    for (float turn : STEP_TURNS)
        if (Position spot; FloorSpot(bot, PolarSpot(her, {out.deg + turn, out.r}), spot) &&
                           !EscapeFouled(st, hazards, spot) && spot.GetExactDist2d(tail) >= TAIL_KEEP)
            return spot;

    return FloorOrEdge(bot, her, PolarSpot(her, out));
}

void UpdateCold(SgState& st, SgBotState& bs, Player* bot, Creature* boss)
{
    Spell* cast = boss->IsInCombat() && st.phase != IccSindragosaPhaseId::Air ? ColdCast(boss) : nullptr;
    if (!cast || IsTombed(bot))
    {
        bs.cold = false;
        bs.coldHold = false;
        bs.coldNote = "none";
        bs.coldLeapFailed = false;
        return;
    }

    Position const her = boss->GetPosition();
    auto const beaconSpot = st.beaconSpots.find(bot->GetGUID());
    if (st.phase == IccSindragosaPhaseId::Last && IsBeaconed(bot) && beaconSpot != st.beaconSpots.end() &&
        beaconSpot->second.GetExactDist2d(her) > COLD_CLEAR)
    {
        bs.cold = true;
        bs.coldHold = false;
        bs.coldSpot = beaconSpot->second;
        bs.coldNote = "beacon";
        return;
    }

    if (bs.cold && ((bs.coldNote == "tomb" && bs.unchainedValid && bot->HasAura(SPELL_SG_INSTABILITY)) ||
                    (!IsTankPlayer(bot) && bs.coldSpot.GetExactDist2d(her) < COLD_SPOT_LOST)))
        bs.cold = false;

    bs.coldHold = !bs.cold && bot->GetExactDist2d(boss) > COLD_RANGE;
    if (bs.cold || bs.coldHold)
        return;

    bs.cold = true;
    if (st.holder == bot->GetGUID())
    {
        bs.coldSpot = TankColdSpot(bot, her, COLD_HOLDER, TOUT_TURNS);
        bs.coldNote = "tout";
        return;
    }

    if (RoleOf(st, bot) == TankRole::Free && bot->GetExactDist2d(her) > BODY_KEEP)
    {
        bs.coldSpot = TankColdSpot(bot, her, COLD_FREE, FREE_OUT_TURNS, TowardTail(COLD_FREE.deg));
        bs.coldNote = "free out";
        return;
    }

    std::vector<Position> const hazards = BeaconHazards(st, bot);
    Position shadow;
    bool const hides = ShadowDodge(st, bs, bot, boss, hazards, shadow);
    if (bs.unchainedValid && !hides)
    {
        bs.coldSpot = RaidColdSpot(st, bot, boss, bs.unchainedSpot, hazards);
        bs.coldNote = "unchained " + CarrierSlotName(bs.unchainedFor);
        return;
    }

    bool const staysHidden = hides && bs.buffetTomb;
    if (GameObject* circle = CarriesUnchained(bot) || staysHidden ? nullptr : UsableCircle(st, bot))
        if (circle->GetExactDist2d(her) > COLD_CLEAR && bot->GetExactDist2d(circle) <= CIRCLE_REACH &&
            SpellReady(bot, SPELL_SG_DEMONIC_CIRCLE_TELEPORT) && !EscapeFouled(st, hazards, circle->GetPosition()))
        {
            bs.coldSpot = circle->GetPosition();
            bs.coldNote = "circle";
            return;
        }

    if (hides)
    {
        bs.coldSpot = shadow;
        bs.coldNote = "tomb";
        bs.coldTomb = st.newestTomb;
        return;
    }

    if (IsHealer(bot))
    {
        bs.coldSpot = RaidColdSpot(st, bot, boss, bs.holderSide ? HolderHealerStand(st) : HealerStand(st), hazards);
        bs.coldNote = bs.holderSide ? "holder side" : "heal";
        return;
    }

    if (!IsTankPlayer(bot))
    {
        bool const ranged = PlayerbotAI::IsRanged(bot);
        bs.coldSpot = ranged ? RaidColdSpot(st, bot, boss, RangedStand(st), hazards)
                             : StepColdSpot(st, bot, boss, hazards);
        bs.coldNote = ranged ? "own" : "step";
        return;
    }

    size_t best = 0;
    bool bestOff = false;
    std::pair<bool, float> bestKey;
    for (size_t i = 0; i < sizeof(COLD_ESCAPES) / sizeof(COLD_ESCAPES[0]); ++i)
    {
        Position spot = PolarSpot(her, COLD_ESCAPES[i]);
        bool const off = !FloorSpot(bot, spot, spot);
        std::pair<bool, float> const key(off || EscapeFouled(st, hazards, spot), bot->GetExactDist2d(spot));
        if (!i || key < bestKey)
        {
            best = i;
            bestOff = off;
            bestKey = key;
            bs.coldSpot = spot;
        }
    }

    if (bestOff)
        bs.coldSpot = FloorOrEdge(bot, her, bs.coldSpot);

    bs.coldNote = "escape " + std::to_string(best + 1);
}

bool TailSplashDue(SgState const& st, Creature* boss, uint32 now)
{
    if (!boss->IsInCombat() || st.phase == IccSindragosaPhaseId::Air || !st.tailHitMs)
        return false;

    int32 const left = static_cast<int32>(st.tailHitMs - now);
    return left >= -TAIL_OVERDUE_MS && left <= TAIL_SPLASH_LEAD_MS;
}

bool SplashOut(Player* bot, std::vector<Position> const& hazards, Position const* destination, Position& out)
{
    Position const at = bot->GetPosition();
    Position const& hazard =
        *std::min_element(hazards.begin(), hazards.end(), [&](Position const& a, Position const& b)
                          { return at.GetExactDist2d(a) < at.GetExactDist2d(b); });
    float const bearing =
        BearingDeg(hazard, destination && at.GetExactDist2d(hazard) < PARK ? *destination : at);
    for (float turn : SPLASH_OUT_TURNS)
        if (Position spot; FloorSpot(bot, PolarSpot(hazard, {bearing + turn, SPLASH_CLEAR + PARK}), spot) &&
                           NearestHazard(hazards, spot) >= SPLASH_CLEAR)
        {
            out = spot;
            return true;
        }

    return false;
}

int32 WalkMs(Player* bot, float yards)
{
    return static_cast<int32>(std::max(yards, 0.0f) / std::max(bot->GetSpeed(MOVE_RUN), 0.1f) * 1000.0f);
}

bool ThereBefore(Player* bot, Position const& spot, int32 landMs)
{
    return WalkMs(bot, bot->GetExactDist2d(spot)) + SPLASH_LAND_MARGIN_MS <= landMs;
}

void UpdateSplash(SgBotState& bs, Player* bot, std::vector<Position> const& hazards, Position const* destination,
                  std::vector<HazardCircle> const& tail, int32 landMs)
{
    bool const last = landMs >= 0;
    float const trigger = last ? LAST_SPLASH_TRIGGER : SPLASH_TRIGGER;
    float const clear = last ? LAST_SPLASH_TRIGGER : SPLASH_CLEAR;
    if (hazards.empty() || IsBeaconed(bot) || IsTombed(bot))
    {
        bs.splash = false;
        NoteDerived(bot, "sg.splash", "none");
        return;
    }

    float const nearest = NearestHazard(hazards, bot->GetPosition());
    if (nearest >= (bs.splash ? clear : trigger))
    {
        bs.splash = false;
        NoteDerived(bot, "sg.splash", "none");
        return;
    }

    auto const inTail = [&](Position const& spot)
    {
        return std::any_of(tail.begin(), tail.end(),
                           [&](HazardCircle const& circle) { return circle.first.GetExactDist2d(spot) < circle.second; });
    };

    if (bs.splash && NearestHazard(hazards, bs.splashSpot) >= clear && !inTail(bs.splashSpot))
        return;

    if (destination && NearestHazard(hazards, *destination) >= clear && !inTail(*destination) &&
        (ThereBefore(bot, *destination, landMs) ||
         SegmentClear(hazards, bot->GetPosition(), *destination, trigger)))
    {
        bs.splash = true;
        bs.splashSpot = *destination;
        NoteDerived(bot, "sg.splash", "dodge");
        return;
    }

    uint32 const now = getMSTime();
    if (bs.splashBlockedMs && getMSTimeDiff(bs.splashBlockedMs, now) < SPLASH_RETRY_MS)
        return;

    std::vector<HazardCircle> circles;
    for (Position const& hazard : hazards)
        circles.emplace_back(hazard, SPLASH_CLEAR + PARK);

    Position const at = bot->GetPosition();
    auto const onFloor = [&](float x, float y)
    {
        float z = 0.0f;
        return GroundAt(bot, at, x, y, z);
    };

    circles.insert(circles.end(), tail.begin(), tail.end());
    Position found = FindNearestPositionClearOfHazards(bot, circles, SPLASH_SWEEP, 2.0f,
                                                       static_cast<float>(M_PI) / 8.0f, destination, onFloor);
    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f && !tail.empty())
    {
        circles.resize(hazards.size());
        found = FindNearestPositionClearOfHazards(bot, circles, SPLASH_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  destination, onFloor);
    }

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f && !SplashOut(bot, hazards, destination, found))
    {
        bs.splash = false;
        bs.splashBlockedMs = now;
        NoteDerived(bot, "sg.splash", "blocked");
        return;
    }

    bs.splashBlockedMs = 0;

    bs.splash = true;
    bs.splashSpot = found;
    NoteDerived(bot, "sg.splash", "dodge");
}

MarkerInfo const* OldestMarker(SgState const& st)
{
    MarkerInfo const* oldest = nullptr;
    for (MarkerInfo const& marker : st.markers)
        if (!oldest || marker.seenMs < oldest->seenMs)
            oldest = &marker;

    return oldest;
}

struct BombHide
{
    ObjectGuid tomb;
    uint8 pair = 0;
    Position spot;
    bool clear = false;
};

uint8 PairOf(SgState const& st, ObjectGuid const& tomb)
{
    auto const itr = st.tombPairs.find(tomb);
    return itr == st.tombPairs.end() ? 0 : itr->second;
}

std::vector<BombHide> BombHides(SgState const& st, Player* bot, Position const& marker)
{
    std::vector<BombHide> hides;
    for (TombInfo const& tomb : st.tombs)
    {
        Position spot;
        if (tomb.pos.GetExactDist2d(marker) < BOMB_TOMB_MIN ||
            !HideSpot(bot, marker, tomb.pos, BOMB_HIDE_BEHIND, spot))
            continue;

        bool const clear = std::none_of(st.tombs.begin(), st.tombs.end(),
                                        [&](TombInfo const& other)
                                        {
                                            return other.guid != tomb.guid &&
                                                   other.pos.GetExactDist2d(spot) < BLOCK_KEEP;
                                        });
        hides.push_back({tomb.guid, PairOf(st, tomb.guid), spot, clear});
    }

    return hides;
}

BombHide const* NearestHide(std::vector<BombHide> const& hides, Player* bot, int32 withinMs, uint8 pair = 0)
{
    BombHide const* nearest = nullptr;
    std::pair<bool, float> best;
    for (BombHide const& hide : hides)
    {
        float const distance = bot->GetExactDist2d(hide.spot);
        if ((pair && hide.pair != pair) || WalkMs(bot, distance) + BOMB_HIDE_MARGIN_MS > withinMs)
            continue;

        std::pair<bool, float> const rank(!hide.clear, distance);
        if (!nearest || rank < best)
        {
            nearest = &hide;
            best = rank;
        }
    }

    return nearest;
}

bool IsMeleeDealer(Player* member) { return IsRaidDpsBot(member) && !PlayerbotAI::IsRanged(member); }

uint8 NextPair(SgState const& st, SgBotState const& bs, Player* bot, std::vector<BombHide> const& hides, int32 left)
{
    if (!IsMeleeDealer(bot))
        return 0;

    std::unordered_map<uint8, float> open;
    for (TombInfo const& tomb : st.tombs)
        if (SgTombOpen(st, tomb))
            open[PairOf(st, tomb.guid)] += SgTombSparePct(st, tomb);

    if (open.count(bs.pair))
        return 0;

    std::unordered_map<uint8, uint32> melee;
    for (auto const& entry : st.bots)
        if (Player* member = entry.second.pair ? PlayerOf(bot, entry.first) : nullptr)
            if (IsMeleeDealer(member))
                ++melee[entry.second.pair];

    uint8 next = 0;
    float most = 0.0f;
    for (auto const& [pair, spare] : open)
    {
        float const share = spare / static_cast<float>(melee[pair] + 1);
        if (pair && share > most && NearestHide(hides, bot, left, pair))
        {
            next = pair;
            most = share;
        }
    }

    return next;
}

uint8 DealRank(Player* member)
{
    if (IsTankPlayer(member))
        return 0;

    if (IsHealer(member))
        return 3;

    return PlayerbotAI::IsRanged(member) ? 2 : 1;
}

void UpdateBombHide(SgState& st, SgBotState& bs, Player* bot, Creature* boss, uint32 now)
{
    MarkerInfo const* marker = OldestMarker(st);
    if (!boss->IsInCombat() || st.phase != IccSindragosaPhaseId::Air || !marker || st.tombs.empty() ||
        IsBeaconed(bot) || IsTombed(bot))
    {
        bs.hideMarker.Clear();
        bs.hideTomb.Clear();
        return;
    }

    if (bs.hideMarker == marker->guid && (!bs.hideTomb || FindTomb(st, bs.hideTomb)))
        return;

    if (st.tombPairs.empty())
        return;

    bs.hideMarker = marker->guid;
    bs.hideTomb.Clear();

    int32 const left = static_cast<int32>(marker->seenMs + BOMB_LANDS_MS - now);
    std::vector<BombHide> const hides = BombHides(st, bot, marker->pos);
    BombHide const* pick = bs.pair ? NearestHide(hides, bot, left, bs.pair) : nullptr;
    if (uint8 const next = pick && !bs.pairMoved ? NextPair(st, bs, bot, hides, left) : 0)
    {
        pick = NearestHide(hides, bot, left, next);
        bs.pair = next;
        bs.pairMoved = true;
    }

    if (!pick)
        pick = NearestHide(hides, bot, left);

    if (!pick && !hides.empty())
        pick = &*std::min_element(hides.begin(), hides.end(), [bot](BombHide const& a, BombHide const& b)
                                  { return bot->GetExactDist2d(a.spot) < bot->GetExactDist2d(b.spot); });

    if (!pick)
        return;

    if (!bs.pair)
        bs.pair = pick->pair;

    bs.hideTomb = pick->tomb;
    bs.coverTomb = pick->tomb;
    bs.hideSpot = pick->spot;
    bs.hidThisAir = true;
}

bool CanHide(SgState const& st, Player* bot, Creature* boss)
{
    return boss->IsInCombat() && st.phase == IccSindragosaPhaseId::Last && !IsHolderOrSwapper(st, bot) &&
           !IsBeaconed(bot) && !IsTombed(bot) && !(IsHeroic(bot) && bot->HasAura(SPELL_SG_INSTABILITY));
}

void UpdateHolderSide(SgState const& st, SgBotState& bs, Player* bot)
{
    if (st.phase != IccSindragosaPhaseId::Last || !IsHealer(bot))
    {
        bs.holderSide = false;
        return;
    }

    auto const duty = st.healer.find(bot->GetGUID());
    if (duty == st.healer.end() ? st.healer.empty() : static_cast<HealDuty>(duty->second) == HealDuty::Tanks)
        bs.holderSide = true;
}

bool HidesEveryTick(SgState const& st, SgBotState const& bs, Player* bot)
{
    return bs.chilled || IsHealer(bot) || PlayerbotAI::IsRanged(bot) || RoleOf(st, bot) == TankRole::Free;
}

bool WantsTick(SgState const& st, SgBotState const& bs, Player* bot, Creature* boss, int32 inMs, uint32 now)
{
    if (HidesEveryTick(st, bs, bot))
        return true;

    uint32 const stacks = StacksAtTick(bot, boss, inMs);
    bool const afterCold = bs.coldTomb && bs.coldTomb == st.newestTomb;
    return stacks >= MELEE_HIDE_STACKS || (stacks && (afterCold || !TickCovered(st, inMs + BUFFET_TICK_MS, now)));
}

Position const& LastHome(SgState const& st, SgBotState const& bs, Player* bot)
{
    if (bs.unchainedValid)
        return bs.unchainedSpot;

    if (IsTankPlayer(bot))
        return st.stands.flank;

    if (IsHealer(bot))
        return bs.holderSide ? HolderHealerStand(st) : HealerStand(st);

    return PlayerbotAI::IsRanged(bot) ? RangedStand(st) : MeleeStand(st);
}

bool MovedFrom(Creature* boss, Position const& her)
{
    return boss->GetExactDist2d(her) > (boss->isMoving() ? HIDE_REPICK_MOVING : HIDE_REPICK);
}

bool FindTickSpot(SgState const& st, SgBotState& bs, Player* bot, Creature* boss, TombInfo const& tomb)
{
    if (bs.tickTomb == tomb.guid && bs.tickSpotFor == st.tick.Get() && !MovedFrom(boss, bs.tickHer))
        return bs.tickSpotValid;

    bs.tickTomb = tomb.guid;
    bs.tickSpotFor = st.tick.Get();
    bs.tickHer = boss->GetPosition();
    bs.tickSpotValid = LastHide(st, bs, bot, boss, tomb, false, bs.tickSpot);
    if (IsHealer(bot) && bs.holderSide)
    {
        Player* holder = PlayerOf(bot, st.holder);
        bs.tickSpotValid = bs.tickSpotValid && holder && holder->GetExactDist2d(bs.tickSpot) <= HEAL_REACH;
    }

    return bs.tickSpotValid;
}

void PlanFirstTick(SgState const& st, SgBotState& bs, Player* bot, uint32 now)
{
    int32 const landing = BeaconMs(st, bot);
    if (landing < 0 || !HidesEveryTick(st, bs, bot))
        return;

    int32 const walk = WalkMs(bot, LastHome(st, bs, bot).GetExactDist2d(st.stands.tomb) - RANGED_HIDE.behind);
    int32 inMs = NextTickMs(st, now);
    while (inMs < landing + walk)
        inMs += BUFFET_TICK_MS;

    bs.hideTickMs = now + inMs;
    bs.stepMs = now + std::max(landing, inMs - TICK_LEAD_MS - TICK_REACT_MS - walk);
}

void UpdateBuffetHide(SgState const& st, SgBotState& bs, Player* bot, Creature* boss, uint32 now)
{
    if (bs.coldTomb && ((!BuffetStacks(bot, boss) && !bs.cold) || !FindTomb(st, bs.coldTomb)))
        bs.coldTomb.Clear();

    bs.stepMs = 0;
    TombInfo const* tomb = FindTomb(st, st.newestTomb);
    bool const can = st.tickMs && CanHide(st, bot, boss) && !HealsFromPlace(st, bot);
    if (!can || bs.buffetTomb != st.newestTomb)
        bs.buffetTomb.Clear();

    if (!can)
        return;

    if (bs.buffetTomb && tomb && MovedFrom(boss, bs.buffetHer))
    {
        bs.buffetHer = boss->GetPosition();
        if (SeenByHer(bot, boss, bs.buffetSpot) && FindTickSpot(st, bs, bot, boss, *tomb))
            bs.buffetSpot = bs.tickSpot;
    }

    bool const passed = bs.buffetTomb && TickPassed(st, bs.hideTickMs);
    if (bs.buffetTomb && !passed)
    {
        int32 const left = static_cast<int32>(bs.hideTickMs - now);
        if (left > TICK_HOLD_MS && !TickCovered(st, left, now))
            bs.buffetTomb.Clear();

        return;
    }

    bs.buffetTomb.Clear();
    if (!tomb || (!passed && !FindTickSpot(st, bs, bot, boss, *tomb)))
    {
        PlanFirstTick(st, bs, bot, now);
        return;
    }

    Position const spot = passed ? bs.buffetSpot : bs.tickSpot;
    int32 const walk = WalkMs(bot, bot->GetExactDist2d(spot));
    int32 inMs = NextTickMs(st, now);
    if (inMs < walk)
        inMs += BUFFET_TICK_MS;

    if (!TickCovered(st, inMs, now) || !WantsTick(st, bs, bot, boss, inMs, now))
    {
        PlanFirstTick(st, bs, bot, now);
        return;
    }

    int32 const wait = inMs - TICK_LEAD_MS - TICK_REACT_MS - walk;
    int32 const home = WalkMs(bot, spot.GetExactDist2d(LastHome(st, bs, bot)));
    bool const stays = bot->GetExactDist2d(spot) <= UNPARK &&
                       (bs.chilled || (IsHealer(bot) && bs.holderSide) || wait < 2 * home + TICK_OUT_LEAST_MS ||
                        (passed && HitByTick(bot, boss, bs.hideTickMs, now)));
    bs.hideTickMs = now + inMs;
    if (wait > 0 && !stays)
    {
        bs.stepMs = now + wait;
        return;
    }

    if (!passed)
        bs.buffetHer = bs.tickHer;

    bs.buffetTomb = tomb->guid;
    bs.buffetSpot = spot;
}

bool FreeWaitSpot(SgState const& st, Player* bot, Creature* boss, Position const& beacon,
                  std::vector<Position> const& hazards, Position& out)
{
    Position const her = boss->GetPosition();
    Position const tail = PolarSpot(st.anchor, TAIL_SMASH);
    float const away =
        std::atan2(beacon.GetPositionY() - her.GetPositionY(), beacon.GetPositionX() - her.GetPositionX()) * 180.0f /
        static_cast<float>(M_PI);
    for (uint8 turn = 0; turn <= FREE_WAIT_TURNS; ++turn)
    {
        Position sides[2] = {PolarSpot(beacon, {away + turn * FREE_WAIT_TURN_DEG, FREE_WAIT_OFF}),
                             PolarSpot(beacon, {away - turn * FREE_WAIT_TURN_DEG, FREE_WAIT_OFF})};
        if (bot->GetExactDist2d(sides[1]) < bot->GetExactDist2d(sides[0]))
            std::swap(sides[0], sides[1]);

        for (Position spot : sides)
            if (FloorSpot(bot, spot, spot) && spot.GetExactDist2d(tail) >= TAIL_KEEP &&
                NearestHazard(hazards, spot) >= SPLASH_TRIGGER &&
                (!st.stands.farValid || spot.GetExactDist2d(st.stands.farShadow) >= BACKLASH_KEEP))
            {
                out = spot;
                return true;
            }
    }

    return false;
}

void UpdateFreeWait(SgState const& st, SgBotState& bs, Player* bot, Creature* boss, uint32 now)
{
    if (RoleOf(st, bot) != TankRole::Free || bs.buffetTomb || !BuffetStacks(bot, boss) || !CanHide(st, bot, boss))
    {
        bs.freeWait = false;
        return;
    }

    Position beacon;
    int32 newest = -1;
    std::vector<Position> landings;
    for (ObjectGuid const& guid : st.beaconed)
    {
        Player* member = PlayerOf(bot, guid);
        if (!member)
            continue;

        auto const spot = st.beaconSpots.find(guid);
        Position const landing = spot != st.beaconSpots.end() ? spot->second : member->GetPosition();
        landings.push_back(landing);
        Aura const* aura = member->GetAura(SPELL_SG_FROST_BEACON);
        if (!aura || aura->GetDuration() <= newest)
            continue;

        beacon = landing;
        newest = aura->GetDuration();
    }

    if (newest < 0)
    {
        if (bs.freeWait && getMSTimeDiff(bs.freeWaitMs, now) > FREE_WAIT_LINGER_MS)
            bs.freeWait = false;

        return;
    }

    if (!bs.freeWait || bs.freeWaitBeacon.GetExactDist2d(beacon) > FREE_WAIT_REPICK)
    {
        Position spot;
        if (!FreeWaitSpot(st, bot, boss, beacon, landings, spot))
        {
            bs.freeWait = false;
            return;
        }

        bs.freeWaitSpot = spot;
        bs.freeWaitBeacon = beacon;
    }

    bs.freeWait = true;
    bs.freeWaitMs = now;
}

StandKind StandFor(SgState const& st, SgBotState const& bs, Player* bot, Creature* boss)
{
    if (IsTombed(bot))
        return StandKind::None;

    bool const live = boss->IsInCombat();
    if (!live && !boss->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
        return StandKind::None;

    if (live && st.phase == IccSindragosaPhaseId::Air)
    {
        if (IsBeaconed(bot))
            return StandKind::None;

        if (st.released && IsTankPlayer(bot))
            return st.holder == bot->GetGUID() ? StandKind::Tank : StandKind::Flank;

        return bs.hidThisAir ? StandKind::None : StandKind::Stage;
    }

    if (st.holder == bot->GetGUID())
        return StandKind::Tank;

    if (st.swapper == bot->GetGUID() && !st.swapMissed)
        return StandKind::Tank;

    if (IsTankPlayer(bot))
        return OnFlank(st, bot) ? StandKind::Flank : StandKind::Melee;

    if (IsSgMeleeTombPick(st, bot) || (!st.stands.cleaveOpen && IsSgLastTombPick(st, bot)))
        return StandKind::None;

    if (IsHealer(bot))
        return bs.holderSide ? StandKind::HolderHealer : StandKind::Healer;

    return PlayerbotAI::IsRanged(bot) ? StandKind::Ranged : StandKind::Melee;
}

Position StandSpot(SgState const& st, StandKind kind)
{
    switch (kind)
    {
        case StandKind::Tank:
            return st.stands.tank;
        case StandKind::Melee:
            return MeleeStand(st);
        case StandKind::Flank:
            return st.stands.flank;
        case StandKind::Ranged:
            return RangedStand(st);
        case StandKind::Healer:
            return HealerStand(st);
        case StandKind::HolderHealer:
            return HolderHealerStand(st);
        case StandKind::Stage:
            return ICC_SG_STAGE;
        default:
            return st.anchor;
    }
}

char const* StandName(SgState const& st, StandKind kind)
{
    bool const last = st.phase == IccSindragosaPhaseId::Last;
    switch (kind)
    {
        case StandKind::Tank:
            return "T";
        case StandKind::Melee:
            return !last ? "M" : st.stands.cleaveOpen ? "MT" : "M2";
        case StandKind::Flank:
            return "F";
        case StandKind::Ranged:
            return last ? "S2" : "S";
        case StandKind::Healer:
            return last ? "S2" : "H";
        case StandKind::HolderHealer:
            return "HT";
        case StandKind::Stage:
            return "stage";
        default:
            return "none";
    }
}

void SetWalk(SgBotState& bs, Player* bot, WalkKind kind, Position const& spot)
{
    if (kind != bs.walk || (kind != WalkKind::None && bs.walkSpot.GetExactDist2d(spot) > 0.5f))
    {
        bs.walk = kind;
        bs.walkSpot = spot;
        bs.walkParked = false;
    }

    if (kind == WalkKind::None)
        return;

    float const distance = bot->GetExactDist2d(bs.walkSpot);
    bs.walkParked = bs.walkParked ? distance <= UNPARK : distance <= PARK;
}

int32 MsLeft(SgState const& st, SgBotState const& bs, Player* bot, Creature* boss, uint32 now)
{
    switch (bs.walk)
    {
        case WalkKind::Cold:
            if (Spell* cold = ColdCast(boss))
                return cold->GetCastTimeRemaining();
            break;
        case WalkKind::Beacon:
            if (Aura const* beacon = bot->GetAura(SPELL_SG_FROST_BEACON))
                return beacon->GetDuration();
            break;
        case WalkKind::BombHide:
            for (MarkerInfo const& marker : st.markers)
                if (marker.guid == bs.hideMarker)
                    return static_cast<int32>(marker.seenMs + BOMB_LANDS_MS - now);
            break;
        default:
            break;
    }

    return -1;
}

bool HideWalkWaits(SgState const& st, SgBotState const& bs, Player* bot, uint32 now)
{
    float const speed = bot->GetSpeed(MOVE_RUN);
    if (bs.walk == WalkKind::BombHide || IsTankPlayer(bot) || !PlayerbotAI::IsRanged(bot) || speed <= 0.0f)
        return false;

    float const distance = bot->GetExactDist2d(bs.hideSpot);
    for (MarkerInfo const& marker : st.markers)
        if (marker.guid == bs.hideMarker)
            return distance > PARK && static_cast<float>(static_cast<int32>(marker.seenMs + BOMB_LANDS_MS - now)) >
                                          distance / speed * 1000.0f + static_cast<float>(HIDE_WALK_LEAD_MS);

    return false;
}

WalkKind NitroDue(SgState const& st, SgBotState const& bs, Player* bot, Creature* boss, uint32 now)
{
    float const speed = bot->GetSpeed(MOVE_RUN);
    int32 const left = bs.walkParked ? -1 : MsLeft(st, bs, bot, boss, now);
    if (left < 0 || speed <= 0.0f)
        return WalkKind::None;

    float const distance = bs.walk == WalkKind::Cold ? COLD_CLEAR - bot->GetExactDist2d(boss)
                                                     : bot->GetExactDist2d(bs.walkSpot);
    bool const late = distance > 0.0f && distance / speed * 1000.0f + NITRO_MARGIN_MS > static_cast<float>(left);
    return late ? bs.walk : WalkKind::None;
}

char const* NitroName(WalkKind kind)
{
    switch (kind)
    {
        case WalkKind::Cold:
            return "cold";
        case WalkKind::Beacon:
            return "beacon";
        case WalkKind::BombHide:
            return "bomb";
        default:
            return "none";
    }
}

void UpdateCircle(SgState const& st, SgBotState& bs, Player* bot, Creature* boss, StandKind stand)
{
    bs.circleDue = false;
    bs.circleTeleport = false;
    if (bot->getClass() != CLASS_WARLOCK)
        return;

    GameObject* circle = UsableCircle(st, bot);
    NoteDerived(bot, "sg.circle", circle ? "1" : "0");
    if (circle)
    {
        bs.circleTeleport = bs.cold && bs.coldNote == "circle" && boss->IsInCombat() &&
                            bot->GetExactDist2d(boss) <= COLD_RANGE && bot->GetExactDist2d(circle) <= CIRCLE_REACH &&
                            SpellReady(bot, SPELL_SG_DEMONIC_CIRCLE_TELEPORT);
        return;
    }

    bs.circleDue = stand == StandKind::Ranged && bs.walk == WalkKind::Stand && bs.walkParked &&
                   InRaidBand(RangedStand(st), st.anchor) && !IsTombed(bot) && !IsBeaconed(bot) &&
                   !CarriesUnchained(bot) && bot->HasSpell(SPELL_SG_DEMONIC_CIRCLE_SUMMON);
}

void UpdateColdLeap(SgState const& st, SgBotState& bs, Player* bot, Creature* boss,
                    std::vector<Position> const& hazards)
{
    bs.coldLeap = 0;
    bool const hunter = bot->getClass() == CLASS_HUNTER;
    if ((!hunter && bot->getClass() != CLASS_MAGE) || bs.walk != WalkKind::Cold || bs.walkParked ||
        !boss->IsInCombat() || bs.coldNote == "beacon" || bs.coldLeapFailed || bot->IsFalling() ||
        bot->HasAura(SPELL_SG_UNCHAINED_MAGIC) || bot->GetExactDist2d(boss) > COLD_RANGE)
        return;

    uint32 const spellId = hunter ? SPELL_SG_DISENGAGE : SPELL_SG_BLINK;
    float const leap = hunter ? DISENGAGE_LEAP : BLINK_LEAP;
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    if (!info || bot->GetSpellHistory()->HasGlobalCooldown(info) || !SpellReady(bot, spellId) ||
        bot->GetExactDist2d(bs.coldSpot) < leap)
        return;

    TombInfo const* tomb = bs.coldNote == "tomb" ? FindTomb(st, bs.coldTomb) : nullptr;
    std::vector<Position> const block = tomb ? std::vector<Position>{tomb->pos} : std::vector<Position>();
    float const direct = bot->GetAbsoluteAngle(bs.coldSpot);
    for (float turn : LEAP_TURNS)
    {
        if (turn != 0.0f && !tomb)
            return;

        float const toward = direct + turn * static_cast<float>(M_PI) / 180.0f;
        Position landing(bot->GetPositionX() + leap * std::cos(toward), bot->GetPositionY() + leap * std::sin(toward),
                         bot->GetPositionZ());
        bool const clear = tomb ? NearestHazard(hazards, landing) >= SPLASH_TRIGGER &&
                                      NearestHazard(block, landing) >= LEAP_TOMB_KEEP &&
                                      SegmentClear(block, bot->GetPosition(), landing, LEAP_TOMB_KEEP)
                                : !EscapeFouled(st, hazards, landing);
        if (!clear || !FloorSpot(bot, landing, landing) ||
            landing.GetExactDist2d(TailSmashPoint(boss)) < TAIL_KEEP)
            continue;

        bs.coldLeap = spellId;
        bs.coldLeapFacing =
            Position::NormalizeOrientation(hunter ? toward + static_cast<float>(M_PI) : toward);
        return;
    }
}

bool CircleOf(PlayerbotAI* botAI, bool teleport)
{
    SgState const* st = StateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && (teleport ? bs->circleTeleport : bs->circleDue);
}

bool WalkOf(PlayerbotAI* botAI, WalkKind kind, Position& spot)
{
    SgState const* st = StateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    if (!bs || bs->walk != kind || bs->walkParked)
        return false;

    spot = bs->walkSpot;
    return true;
}
}

void UpdateStands(SgState& st, Player* bot, Creature* boss)
{
    SgStands& stands = st.stands;
    bool const first = !stands.valid;
    stands.valid = true;
    if (first || stands.anchor.GetExactDist2d(st.anchor) >= 0.1f)
    {
        stands.anchor = st.anchor;
        stands.tank = FloorOrEdge(bot, st.anchor, PolarSpot(st.anchor, STAND_HOLDER));
        stands.melee = FloorStand(bot, st.anchor, STAND_MELEE);
        stands.flank = FloorStand(bot, st.anchor, STAND_FLANK);
        stands.tomb = FloorStand(bot, st.anchor, LAST_TOMB);
        stands.lastMelee = LastMeleeStand(bot, st.anchor, stands.tomb);
        stands.cleaveValid = FloorSpot(bot, PolarSpot(st.anchor, LAST_CLEAVE), stands.lastCleave);
        stands.farValid = IsHeroic(bot) && FindFarShadow(bot, stands);
        if (!stands.farValid && !LastRaidSpot(bot, stands, nullptr, stands.lastRaid))
            stands.lastRaid = FloorStand(bot, st.anchor, STAND_RANGED);

        stands.lastHolderHealer = LastHolderHealerStand(bot, stands);
    }
    else if (st.phase == IccSindragosaPhaseId::Last && !boss->isMoving() &&
             boss->GetExactDist2d(stands.lastMelee) > LAST_MELEE_REACH)
        stands.lastMelee = LastMeleeStand(bot, boss->GetPosition(), stands.tomb);

    stands.farSeen = stands.farValid && st.phase == IccSindragosaPhaseId::Last && FindTomb(st, st.newestTomb) &&
                     SeenByHer(bot, boss, stands.farShadow);

    Position ground = stands.ground;
    if (first || st.phase == IccSindragosaPhaseId::Air)
        ground = ICC_SG_LAND;
    else if (!InRaidBand(stands.ranged, st.anchor))
        ground = st.anchor;

    if (!first && stands.ground.GetExactDist2d(ground) < 0.1f)
        return;

    stands.ground = ground;
    stands.ranged = FloorStand(bot, ground, STAND_RANGED);
    stands.healer = FloorStand(bot, ground, STAND_HEALER);
    stands.holderHealer = FloorStand(bot, ground, STAND_HOLDER_HEALER);
}

void UpdateCleaveStand(SgState& st, Player* bot, Creature* boss)
{
    SgStands& stands = st.stands;
    bool const open = stands.cleaveOpen;
    stands.cleaveOpen = false;
    TombInfo const* tomb = stands.cleaveValid && boss->IsInCombat() && st.phase == IccSindragosaPhaseId::Last
                               ? FindTomb(st, st.newestTomb)
                               : nullptr;
    if (!tomb)
        return;

    int32 const landing = BeaconMs(st, bot);
    float const offTomb = tomb->pos.GetExactDist2d(stands.lastCleave);
    stands.cleaveOpen = (landing < 0 || landing > HIDE_LEAVE_MS) && offTomb >= LAST_CLEAVE_BODY &&
                        offTomb <= LAST_CLEAVE_TOMB &&
                        boss->GetExactDist2d(stands.lastCleave) <= (open ? LAST_CLEAVE_KEEP : LAST_MELEE_REACH);
}

bool AllTombsUp(SgState const& st, std::vector<Player*> const& members)
{
    size_t frozen = 0;
    for (Player* member : members)
    {
        if (IsTombed(member))
            ++frozen;
        else if (member->IsAlive() && IsBeaconed(member))
            return false;
    }

    return frozen && st.tombs.size() >= frozen;
}

void DealTombPairs(SgState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    MarkerInfo const* marker = OldestMarker(st);
    if (st.phase != IccSindragosaPhaseId::Air || !st.tombPairs.empty() || !marker || st.tombs.empty())
        return;

    if (!AllTombsUp(st, members) &&
        std::none_of(st.tombs.begin(), st.tombs.end(),
                     [&](TombInfo const& tomb) { return getMSTimeDiff(tomb.seenMs, now) >= TOMBS_LAND_MS; }))
        return;

    std::vector<uint32> tombs(1);
    for (TombInfo const& tomb : st.tombs)
    {
        uint8 pair = 0;
        for (TombInfo const& other : st.tombs)
            if (!pair && other.pos.GetExactDist2d(tomb.pos) <= TOMB_PAIR_NEAR)
                pair = PairOf(st, other.guid);

        if (!pair)
        {
            pair = static_cast<uint8>(tombs.size());
            tombs.push_back(0);
        }

        st.tombPairs[tomb.guid] = pair;
        ++tombs[pair];
    }

    std::vector<Player*> order;
    for (Player* member : members)
        if (member->IsAlive() && !IsBeaconed(member) && !IsTombed(member) && st.bots.count(member->GetGUID()))
            order.push_back(member);

    std::sort(order.begin(), order.end(),
              [](Player* a, Player* b)
              { return std::make_pair(DealRank(a), a->GetGUID()) < std::make_pair(DealRank(b), b->GetGUID()); });

    std::vector<BombHide> const hides = BombHides(st, bot, marker->pos);
    std::vector<uint32> dealt(tombs.size());
    for (Player* member : order)
    {
        bool const heals = IsHealer(member);
        uint8 pick = 0;
        std::pair<float, float> best;
        for (uint8 pair = 1; pair < tombs.size(); ++pair)
        {
            BombHide const* hide = NearestHide(hides, member, std::numeric_limits<int32>::max(), pair);
            if (!hide)
                continue;

            float const load = heals ? 0.0f : static_cast<float>(dealt[pair]) / static_cast<float>(tombs[pair]);
            std::pair<float, float> const rank(load, member->GetExactDist2d(hide->spot));
            if (!pick || rank < best)
            {
                pick = pair;
                best = rank;
            }
        }

        st.bots[member->GetGUID()].pair = pick;
        if (pick && !heals)
            ++dealt[pick];
    }
}

void UpdateAirHold(SgState& st)
{
    st.lastBlastMs = 0;
    if (st.phase != IccSindragosaPhaseId::Air || st.released || st.airMarkers.size() < BOMBS_PER_AIR_PHASE)
        return;

    for (MarkerInfo const& live : st.markers)
        st.lastBlastMs = std::max(st.lastBlastMs, live.seenMs + BOMB_LANDS_MS);
}

void UpdateWalks(SgState& st, SgBotState& bs, Player* bot, Creature* boss, uint32 now)
{
    if (!bot->IsAlive())
    {
        bs = SgBotState();
        return;
    }

    UpdateHolderSide(st, bs, bot);
    UpdateUnchainedSpot(st, bs, bot);
    UpdateCold(st, bs, bot, boss);
    UpdateBombHide(st, bs, bot, boss, now);
    UpdateBuffetHide(st, bs, bot, boss, now);
    UpdateFreeWait(st, bs, bot, boss, now);

    bool const live = boss->IsInCombat();
    bool const cleaves = st.stands.cleaveOpen && IsRaidDpsBot(bot) && !PlayerbotAI::IsRanged(bot);
    std::vector<Position> const hazards =
        live ? BeaconHazards(st, bot, bs.buffetTomb || cleaves ? HIDE_LEAVE_MS : 0) : std::vector<Position>();
    int32 const landMs = live && st.phase == IccSindragosaPhaseId::Last ? BeaconMs(st, bot) : -1;
    float const trigger = landMs >= 0 ? LAST_SPLASH_TRIGGER : SPLASH_TRIGGER;
    if (NearestHazard(hazards, bs.buffetSpot) < trigger)
        bs.buffetTomb.Clear();

    StandKind const stand = StandFor(st, bs, bot, boss);
    Position const standSpot = StandSpot(st, stand);
    bool const unchainedWalk = live && bs.unchainedValid;

    Position const* destination = nullptr;
    if (bs.hideTomb && bs.hideMarker)
        destination = &bs.hideSpot;
    else if (bs.buffetTomb)
        destination = &bs.buffetSpot;
    else if (bs.freeWait)
        destination = &bs.freeWaitSpot;
    else if (unchainedWalk)
        destination = &bs.unchainedSpot;
    else if (stand != StandKind::None)
        destination = &standSpot;

    std::vector<HazardCircle> tail;
    if (TailSplashDue(st, boss, now))
        tail.emplace_back(TailSmashPoint(boss), TAIL_KEEP);

    UpdateSplash(bs, bot, hazards, destination, tail, landMs);

    auto const beaconSpot = st.beaconSpots.find(bot->GetGUID());
    bool const beaconWalk = live && IsBeaconed(bot) && !IsTombed(bot) && beaconSpot != st.beaconSpots.end();
    bool const keepsOffBacklash = stand == StandKind::Stage || stand == StandKind::HolderHealer;
    std::vector<Position> const unstable =
        live && keepsOffBacklash ? BacklashHazards(st, bot) : std::vector<Position>();
    Position standTarget = standSpot;
    auto const crossesSplash = [&](Position const& spot)
    { return !ThereBefore(bot, spot, landMs) && !SegmentClear(hazards, bot->GetPosition(), spot, trigger); };
    auto const splashYields = [&](Position const& spot)
    { return !hazards.empty() && (NearestHazard(hazards, spot) < SPLASH_TRIGGER || crossesSplash(spot)); };
    bool beaconYields = splashYields(standSpot);
    if (beaconYields && stand == StandKind::Stage && StageDetour(bot, hazards, standSpot, standTarget))
        beaconYields = false;

    bool const standYields = stand != StandKind::None &&
                             (beaconYields || !SegmentClear(unstable, bot->GetPosition(), standTarget, BACKLASH_KEEP));
    bool const waits = stand == StandKind::Tank && WaitsForHer(st, bot, boss);

    Position dodgeSpot;
    bool const dodge = live && TailDodgeDue(st, bot, boss, hazards, now, dodgeSpot);

    bool const waited = bs.unchainedWait;
    bool walkYields = false;
    bs.unchainedWait = false;
    bs.hideWait = false;
    bs.tailWait = false;
    bs.tailDodge = false;
    bs.tankHeal.Clear();
    if (bs.cold && !dodge)
    {
        bs.tailWait = bot->GetExactDist2d(boss) > COLD_RANGE && TailWaitDue(st, bot, boss, bs.coldSpot, now);
        SetWalk(bs, bot, bs.tailWait ? WalkKind::None : WalkKind::Cold, bs.coldSpot);
    }
    else if (bs.coldHold && !dodge)
        SetWalk(bs, bot, WalkKind::None, Position());
    else if (bs.splash)
        SetWalk(bs, bot, WalkKind::Splash, bs.splashSpot);
    else if (bs.hideTomb && bs.hideMarker)
    {
        bs.hideWait = HideWalkWaits(st, bs, bot, now);
        SetWalk(bs, bot, bs.hideWait ? WalkKind::None : WalkKind::BombHide, bs.hideSpot);
    }
    else if (beaconWalk)
        SetWalk(bs, bot, WalkKind::Beacon, beaconSpot->second);
    else if (dodge)
    {
        bs.tailDodge = true;
        SetWalk(bs, bot, WalkKind::Stand, dodgeSpot);
    }
    else if (bs.buffetTomb)
    {
        walkYields = crossesSplash(bs.buffetSpot);
        bs.tailWait = !walkYields && TailWaitDue(st, bot, boss, bs.buffetSpot, now);
        SetWalk(bs, bot, walkYields || bs.tailWait ? WalkKind::None : WalkKind::BuffetHide, bs.buffetSpot);
    }
    else if (bs.freeWait)
    {
        walkYields = splashYields(bs.freeWaitSpot);
        bs.tailWait = !walkYields && TailWaitDue(st, bot, boss, bs.freeWaitSpot, now);
        SetWalk(bs, bot, walkYields || bs.tailWait ? WalkKind::None : WalkKind::BuffetHide, bs.freeWaitSpot);
    }
    else if (unchainedWalk)
    {
        bs.unchainedWait = UnchainedWalkSplashes(st, bot, bs.unchainedSpot, waited);
        walkYields = !bs.unchainedWait && landMs >= 0 && splashYields(bs.unchainedSpot);
        bs.tailWait = !bs.unchainedWait && !walkYields && TailWaitDue(st, bot, boss, bs.unchainedSpot, now);
        SetWalk(bs, bot, bs.unchainedWait || walkYields || bs.tailWait ? WalkKind::None : WalkKind::Unchained,
                bs.unchainedSpot);
    }
    else if (stand != StandKind::None && !standYields && !waits)
    {
        bs.tailWait = TailWaitDue(st, bot, boss, standTarget, now);
        SetWalk(bs, bot, bs.tailWait ? WalkKind::None : WalkKind::Stand, standTarget);
        if (live && !bs.walkParked && !bs.tailWait)
            bs.tankHeal = FallingTank(st, bs, bot);

        if (bs.tankHeal)
            SetWalk(bs, bot, WalkKind::None, Position());
    }
    else
        SetWalk(bs, bot, WalkKind::None, Position());

    bool const breaksInPlace = !IsTankPlayer(bot) && (IsHealer(bot) || PlayerbotAI::IsRanged(bot)) &&
                               std::any_of(st.tombs.begin(), st.tombs.end(),
                                           [](TombInfo const& tomb) { return tomb.air; });
    bool const airHold = live && st.phase == IccSindragosaPhaseId::Air && (!st.released || breaksInPlace) &&
                         bs.hidThisAir && !IsTombed(bot);
    bool const holds = bs.walk == WalkKind::None && waits;
    bool const healStop = bs.walk == WalkKind::None && bs.tankHeal;
    bs.owned = bs.walk != WalkKind::None || bs.coldHold || standYields || walkYields || airHold || holds ||
               bs.unchainedWait || healStop || bs.tailWait || bs.hideWait;
    bs.halt = bs.walk == WalkKind::None &&
              (standYields || walkYields || holds || bs.unchainedWait || healStop || bs.tailWait || bs.hideWait);
    bs.nitro = live ? NitroDue(st, bs, bot, boss, now) : WalkKind::None;
    UpdateCircle(st, bs, bot, boss, stand);
    UpdateColdLeap(st, bs, bot, boss, hazards);

    char const* const standNote = bs.tailDodge                 ? "dodge"
                                  : bs.walk == WalkKind::Stand ? StandName(st, stand)
                                  : holds                      ? "hold"
                                  : healStop                   ? "heal"
                                  : bs.tailWait                ? "tail"
                                  : bs.halt                    ? "wait"
                                                               : "none";
    NoteDerived(bot, "sg.stand", standNote);
    NoteDerived(bot, "sg.cold", bs.coldNote);
    NoteDerived(bot, "sg.boost", NitroName(bs.nitro));
    if (!RaidObs::Active())
        return;

    bool const bombHide = bs.hideTomb && bs.hideMarker;
    NoteDerived(bot, "sg.pair",
                bombHide ? std::to_string(bs.pair) + (PairOf(st, bs.hideTomb) == bs.pair ? "" : " away") : "none");
    if (bombHide)
        NoteDerived(bot, "sg.hide", Tag("bomb", bs.hideTomb) + (bs.hideWait ? " wait" : ""));
    else if (bs.buffetTomb)
        NoteDerived(bot, "sg.hide", Tag("buffet", bs.buffetTomb));
    else if (bs.freeWait)
        NoteDerived(bot, "sg.hide", "wait");
    else
        NoteDerived(bot, "sg.hide", "none");
}

bool GetSgColdWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Cold, spot); }
bool GetSgSplashWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Splash, spot); }
bool GetSgBombHideWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::BombHide, spot); }
bool GetSgBeaconWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Beacon, spot); }
bool GetSgBuffetHideWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::BuffetHide, spot); }
bool GetSgUnchainedWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Unchained, spot); }
bool GetSgStandWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Stand, spot); }
bool IsSgCircleSummonDue(PlayerbotAI* botAI) { return CircleOf(botAI, false); }
bool IsSgCircleTeleportDue(PlayerbotAI* botAI) { return CircleOf(botAI, true); }

uint32 GetSgColdLeap(PlayerbotAI* botAI, float& facing)
{
    SgState const* st = LiveStateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    if (!bs || !bs->coldLeap)
        return 0;

    facing = bs->coldLeapFacing;
    return bs->coldLeap;
}

bool IsSgMovementOwned(PlayerbotAI* botAI)
{
    SgState const* st = StateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->owned;
}

bool IsSgStandHalted(PlayerbotAI* botAI)
{
    SgState const* st = StateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->halt;
}

bool IsSgTailDodge(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->tailDodge;
}

bool IsSgDealerStride(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    SgState const* st = LiveStateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, bot) : nullptr;
    return bs && !bs->tailDodge && IsRaidDpsBot(bot) && !CarriesUnchained(bot) &&
           (bs->walk == WalkKind::Stand || bs->walk == WalkKind::BuffetHide || bs->walk == WalkKind::Unchained);
}

bool IsSgNitroDue(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->nitro != WalkKind::None && bs->nitro == bs->walk;
}

bool IsSgSpreeHeld(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    return st && st->phase == IccSindragosaPhaseId::Last && !st->beaconed.empty();
}
}
