/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaWalks.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "GameObject.h"
#include "SindragosaBeacons.h"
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
constexpr float SPLASH_SWEEP = 25.0f;
constexpr uint32 SPLASH_RETRY_MS = 1000;
constexpr float SPLASH_OUT_TURNS[] = {0.0f, 30.0f, -30.0f, 60.0f, -60.0f, 90.0f, -90.0f, 120.0f, -120.0f};
constexpr float STAGE_DETOUR_DEG = 270.0f;
constexpr float STAGE_DETOUR_MIN = 12.0f;
constexpr float STAGE_DETOUR_STEP = 3.0f;
constexpr uint8 STAGE_DETOUR_STEPS = 6;
constexpr float BOMB_HIDE_BEHIND = 3.5f;
constexpr float BOMB_TOMB_MIN = 3.0f;
constexpr uint32 BUFFET_HIDE_STACKS = 3;
constexpr uint32 FREE_TANK_HIDE_STACKS = 1;
constexpr int32 HIDE_LEAVE_MS = 4500;
constexpr float SHADOW_OUT = SPLASH_CLEAR + 0.5f;
constexpr uint8 SHADOW_OUT_STEPS = 3;
constexpr float BUFFET_SIGHT_REACH = 0.7f;
constexpr float RAID_BAND_MIN = 28.0f;
constexpr float RAID_BAND_MAX = 36.0f;
constexpr float LAST_RAID_OFF_TOMB = SPLASH_TRIGGER + 0.3f;
constexpr float LAST_RAID_TURNS[] = {24.0f, 34.0f, 44.0f, 54.0f};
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
constexpr float BOMB_HIDE_MARGIN_MS = 1000.0f;
constexpr float BOMB_HIDE_KEEP = 0.75f;
constexpr int32 HIDE_WALK_LEAD_MS = 2000;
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
    return st.holder == bot->GetGUID() && CanChase(st, boss) && boss->GetVictim() == bot &&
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
    if (!melee && here.GetExactDist2d(her) >= COLD_CLEAR && here.GetExactDist2d(tomb.pos) <= SHADOW_OUT + UNPARK &&
        !SeenByHer(bot, boss, here) && (!holder || ReachesHolder(bot, holder, here)))
    {
        out = here;
        return true;
    }

    TombHide const& hide = tankSide ? HOLDER_HEALER_HIDE : melee ? MELEE_HIDE : RANGED_HIDE;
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

Position LastRaidStand(Player* bot, SgStands const& stands)
{
    float const line = BearingDeg(stands.anchor, stands.tomb);
    for (float turn : LAST_RAID_TURNS)
        if (Position spot; FloorSpot(bot, PolarSpot(stands.tomb, {line - turn, LAST_RAID_OFF_TOMB}), spot) &&
                           spot.GetExactDist2d(stands.tomb) >= SPLASH_TRIGGER)
            return spot;

    return FloorStand(bot, stands.anchor, STAND_RANGED);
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

bool ShadowOut(Player* bot, Creature* boss, TombInfo const& tomb, std::vector<Position> const& hazards, Position& out)
{
    for (uint8 step = 0; step < SHADOW_OUT_STEPS; ++step)
    {
        Position spot;
        if (TombFloorSpot(bot, tomb.pos, Behind(boss->GetPosition(), tomb.pos, SHADOW_OUT + step), spot) &&
            NearestHazard(hazards, spot) >= SPLASH_CLEAR && !SeenByHer(bot, boss, spot))
        {
            out = spot;
            return true;
        }
    }

    return false;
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
    Polar const out{BearingDeg(her, off > BODY_KEEP ? bot->GetPosition() : st.stands.melee), std::max(off, COLD_STEP)};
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
        bs.coldSpot = RaidColdSpot(st, bot, boss, bs.holderSide ? st.stands.holderHealer : HealerStand(st), hazards);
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

void UpdateSplash(SgBotState& bs, Player* bot, std::vector<Position> const& hazards, Position const* destination,
                  std::vector<HazardCircle> const& tail, bool last)
{
    float const clear = last ? SPLASH_TRIGGER : SPLASH_CLEAR;
    if (hazards.empty() || IsBeaconed(bot) || IsTombed(bot))
    {
        bs.splash = false;
        NoteDerived(bot, "sg.splash", "none");
        return;
    }

    float const nearest = NearestHazard(hazards, bot->GetPosition());
    if (nearest >= (bs.splash ? clear : SPLASH_TRIGGER))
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
        SegmentClear(hazards, bot->GetPosition(), *destination, SPLASH_TRIGGER))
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

    bs.hideMarker = marker->guid;
    bs.hideTomb.Clear();

    struct Hide
    {
        TombInfo const* tomb;
        Position spot;
        float distance;
        bool reached;
    };

    float const speed = bot->GetSpeed(MOVE_RUN);
    float const left = static_cast<float>(static_cast<int32>(marker->seenMs + BOMB_LANDS_MS - now));
    std::vector<Hide> hides;
    for (TombInfo const& tomb : st.tombs)
    {
        Position spot;
        if (tomb.pos.GetExactDist2d(marker->pos) < BOMB_TOMB_MIN ||
            !HideSpot(bot, marker->pos, tomb.pos, BOMB_HIDE_BEHIND, spot))
            continue;

        float const distance = bot->GetExactDist2d(spot);
        bool const reached = speed > 0.0f && distance / speed * 1000.0f + BOMB_HIDE_MARGIN_MS <= left;
        hides.push_back({&tomb, spot, distance, reached});
    }

    if (hides.empty())
        return;

    std::unordered_map<ObjectGuid, uint32> takers;
    for (auto const& entry : st.bots)
        if (entry.first != bot->GetGUID() && entry.second.hideMarker == marker->guid && entry.second.hideTomb)
            if (Player* member = PlayerOf(bot, entry.first))
                if (IsRaidDpsBot(member) || IsTankPlayer(member))
                    ++takers[entry.second.hideTomb];

    auto const share = [&](Hide const& hide)
    {
        auto const itr = takers.find(hide.tomb->guid);
        float const taken = itr == takers.end() ? 0.0f : static_cast<float>(itr->second);
        return (std::max(SgTombSparePct(st, *hide.tomb), 0.0f) + 1.0f) / (taken + 1.0f);
    };

    bool const anyReached = std::any_of(hides.begin(), hides.end(), [](Hide const& hide) { return hide.reached; });
    auto const rank = [&](Hide const& hide)
    { return std::make_pair(anyReached ? -share(hide) : 0.0f, hide.distance); };

    Hide const* pick = nullptr;
    Hide const* kept = nullptr;
    for (Hide const& hide : hides)
    {
        if (anyReached && !hide.reached)
            continue;

        if (!pick || rank(hide) < rank(*pick))
            pick = &hide;

        if (anyReached && hide.tomb->guid == bs.coverTomb)
            kept = &hide;
    }

    if (kept && share(*kept) >= share(*pick) * BOMB_HIDE_KEEP)
        pick = kept;

    bs.hideTomb = pick->tomb->guid;
    bs.coverTomb = pick->tomb->guid;
    bs.hideSpot = pick->spot;
    bs.hidThisAir = true;
}

bool HidesFromBuffet(SgState const& st, Player* bot, uint32 stacks, uint32 hideAt)
{
    return stacks >= hideAt && st.phase == IccSindragosaPhaseId::Last && !IsHolderOrSwapper(st, bot) &&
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

bool HideCutShort(SgState const& st, Player* bot, Creature* boss, TombInfo const& tomb, uint32 now)
{
    float const speed = bot->GetSpeed(MOVE_RUN);
    Aura const* buffet = bot->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_SG_MYSTIC_BUFFET, boss));
    int32 const landing = NextTombMs(st, bot, tomb, now);
    float const walkMs = speed > 0.0f ? bot->GetExactDist2d(tomb.pos) / speed * 1000.0f : 0.0f;
    float const buffetMs = buffet ? static_cast<float>(buffet->GetDuration()) : 0.0f;
    return walkMs + buffetMs > static_cast<float>(landing - HIDE_LEAVE_MS);
}

void UpdateBuffetHide(SgState& st, SgBotState& bs, Player* bot, Creature* boss, uint32 now)
{
    uint32 const stacks = BuffetStacks(bot, boss);
    bool const healer = IsHealer(bot);
    bool const freeTank = RoleOf(st, bot) == TankRole::Free;
    if (bs.coldTomb && ((!stacks && !bs.cold) || !FindTomb(st, bs.coldTomb)))
        bs.coldTomb.Clear();

    if (HealsFromPlace(st, bot))
    {
        bs.buffetTomb.Clear();
        bs.buffetTried.Clear();
        return;
    }

    if ((!stacks && !freeTank) || IsHolderOrSwapper(st, bot))
        bs.buffetTried.Clear();

    if ((!stacks && !healer) || !boss->IsInCombat() || IsTombed(bot) || IsHolderOrSwapper(st, bot) ||
        st.phase != IccSindragosaPhaseId::Last || (IsHeroic(bot) && bot->HasAura(SPELL_SG_INSTABILITY)) ||
        (bs.buffetTomb && bs.buffetTomb != st.newestTomb))
        bs.buffetTomb.Clear();

    bool const afterCold = bs.coldTomb && bs.coldTomb == st.newestTomb;
    uint32 const hideAt = freeTank || healer || afterCold ? FREE_TANK_HIDE_STACKS : BUFFET_HIDE_STACKS;
    if (bs.buffetTomb || !HidesFromBuffet(st, bot, stacks, hideAt))
        return;

    TombInfo const* tomb = FindTomb(st, st.newestTomb);
    if (!tomb || (bs.buffetTried == tomb->guid && !afterCold))
        return;

    bool const cut = !afterCold && (freeTank ? !st.beaconed.empty() : HideCutShort(st, bot, boss, *tomb, now));
    if (cut && !healer && (IsTankPlayer(bot) || !PlayerbotAI::IsRanged(bot)))
        return;

    bs.buffetTried = tomb->guid;
    Position spot;
    if (cut ? !ShadowOut(bot, boss, *tomb, {st.stands.tomb}, spot) : !LastHide(st, bs, bot, boss, *tomb, false, spot))
    {
        bs.coldTomb.Clear();
        return;
    }

    if (healer && bs.holderSide)
    {
        Player* holder = PlayerOf(bot, st.holder);
        if (!holder || holder->GetExactDist2d(spot) > HEAL_REACH)
            return;
    }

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
                NearestHazard(hazards, spot) >= SPLASH_TRIGGER)
            {
                out = spot;
                return true;
            }
    }

    return false;
}

void UpdateFreeWait(SgState const& st, SgBotState& bs, Player* bot, Creature* boss, uint32 now)
{
    if (!boss->IsInCombat() || RoleOf(st, bot) != TankRole::Free || bs.buffetTomb ||
        !HidesFromBuffet(st, bot, BuffetStacks(bot, boss), FREE_TANK_HIDE_STACKS))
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

    if (IsSgMeleeTombPick(st, bot) || IsSgLastTombPick(st, bot))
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
            return st.stands.melee;
        case StandKind::Flank:
            return st.stands.flank;
        case StandKind::Ranged:
            return RangedStand(st);
        case StandKind::Healer:
            return HealerStand(st);
        case StandKind::HolderHealer:
            return st.stands.holderHealer;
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
            return "M";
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

void UpdateStands(SgState& st, Player* bot)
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
        stands.lastRaid = LastRaidStand(bot, stands);
    }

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

    StandKind const stand = StandFor(st, bs, bot, boss);
    Position const standSpot = StandSpot(st, stand);
    bool const live = boss->IsInCombat();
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

    std::vector<Position> const hazards =
        live ? BeaconHazards(st, bot, bs.buffetTomb ? HIDE_LEAVE_MS : 0) : std::vector<Position>();
    bool const hideFouled = bs.buffetTomb && NearestHazard(hazards, bs.buffetSpot) < SPLASH_TRIGGER;
    Position shadow;
    if (hideFouled && !bs.splash && NearestHazard(hazards, bot->GetPosition()) < SPLASH_TRIGGER)
        if (TombInfo const* tomb = FindTomb(st, bs.buffetTomb))
            if (ShadowOut(bot, boss, *tomb, hazards, shadow))
                destination = &shadow;

    std::vector<HazardCircle> tail;
    if (TailSplashDue(st, boss, now))
        tail.emplace_back(TailSmashPoint(boss), TAIL_KEEP);

    UpdateSplash(bs, bot, hazards, destination, tail, st.phase == IccSindragosaPhaseId::Last);

    auto const beaconSpot = st.beaconSpots.find(bot->GetGUID());
    bool const beaconWalk = live && IsBeaconed(bot) && !IsTombed(bot) && beaconSpot != st.beaconSpots.end();
    bool const keepsOffBacklash = stand == StandKind::Stage || stand == StandKind::HolderHealer;
    std::vector<Position> const unstable =
        live && keepsOffBacklash ? BacklashHazards(st, bot) : std::vector<Position>();
    Position standTarget = standSpot;
    bool beaconYields = !hazards.empty() &&
                        (NearestHazard(hazards, standSpot) < SPLASH_TRIGGER ||
                         !SegmentClear(hazards, bot->GetPosition(), standSpot, SPLASH_TRIGGER));
    if (beaconYields && stand == StandKind::Stage && StageDetour(bot, hazards, standSpot, standTarget))
        beaconYields = false;

    bool const standYields = stand != StandKind::None &&
                             (beaconYields || !SegmentClear(unstable, bot->GetPosition(), standTarget, BACKLASH_KEEP));
    bool const waits = stand == StandKind::Tank && WaitsForHer(st, bot, boss);

    Position dodgeSpot;
    bool const dodge = live && TailDodgeDue(st, bot, boss, hazards, now, dodgeSpot);

    bool const waited = bs.unchainedWait;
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
    else if (hideFouled)
        SetWalk(bs, bot, WalkKind::None, Position());
    else if (bs.buffetTomb)
    {
        bs.tailWait = TailWaitDue(st, bot, boss, bs.buffetSpot, now);
        SetWalk(bs, bot, bs.tailWait ? WalkKind::None : WalkKind::BuffetHide, bs.buffetSpot);
    }
    else if (bs.freeWait)
    {
        bs.tailWait = TailWaitDue(st, bot, boss, bs.freeWaitSpot, now);
        SetWalk(bs, bot, bs.tailWait ? WalkKind::None : WalkKind::BuffetHide, bs.freeWaitSpot);
    }
    else if (unchainedWalk)
    {
        bs.unchainedWait = UnchainedWalkSplashes(st, bot, bs.unchainedSpot, waited);
        bs.tailWait = !bs.unchainedWait && TailWaitDue(st, bot, boss, bs.unchainedSpot, now);
        SetWalk(bs, bot, bs.unchainedWait || bs.tailWait ? WalkKind::None : WalkKind::Unchained, bs.unchainedSpot);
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

    bool const airHold = live && st.phase == IccSindragosaPhaseId::Air && !st.released && bs.hidThisAir &&
                         !IsTombed(bot);
    bool const holds = bs.walk == WalkKind::None && waits;
    bool const healStop = bs.walk == WalkKind::None && bs.tankHeal;
    bool const yields = standYields || hideFouled;
    bs.owned = bs.walk != WalkKind::None || bs.coldHold || yields || airHold || holds || bs.unchainedWait ||
               healStop || bs.tailWait || bs.hideWait;
    bs.halt = bs.walk == WalkKind::None &&
              (yields || holds || bs.unchainedWait || healStop || bs.tailWait || bs.hideWait);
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

    if (bs.hideTomb && bs.hideMarker)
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

bool IsSgNitroDue(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->nitro != WalkKind::None && bs->nitro == bs->walk;
}
}
