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
#include <unordered_set>
#include <utility>
#include <vector>

#include "BossAuraTriggers.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "GameObject.h"
#include "SindragosaBeacons.h"
#include "SindragosaTargets.h"
#include "SindragosaUnchained.h"
#include "Map.h"
#include "PathGenerator.h"
#include "Player.h"
#include "PlayerbotAI.h"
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
constexpr float FLOOR_TOLERANCE = 1.5f;
constexpr float FLOOR_Z_SLACK = 10.0f;
constexpr float FLOOR_LEVEL_SLACK = 1.5f;
constexpr float EDGE_KEEP = 2.0f;
constexpr float EDGE_STEP = 0.5f;
constexpr float SPLASH_TRIGGER = 12.0f;
constexpr float SPLASH_CLEAR = 13.5f;
constexpr float SPLASH_SWEEP = 25.0f;
constexpr uint32 SPLASH_RETRY_MS = 1000;
constexpr float STAGE_DETOUR_DEG = 270.0f;
constexpr float STAGE_DETOUR_MIN = 12.0f;
constexpr float STAGE_DETOUR_STEP = 3.0f;
constexpr uint8 STAGE_DETOUR_STEPS = 6;
constexpr float BOMB_HIDE_BEHIND = 3.5f;
constexpr float BOMB_TOMB_MIN = 3.0f;
constexpr uint32 BUFFET_HIDE_STACKS = 3;
constexpr uint32 FREE_TANK_HIDE_STACKS = 1;
constexpr float FREE_WAIT_OFF = SPLASH_TRIGGER + PARK;
constexpr float FREE_WAIT_TURN_DEG = 20.0f;
constexpr uint8 FREE_WAIT_TURNS = 6;
constexpr float FREE_WAIT_REPICK = 2.0f;
constexpr uint32 FREE_WAIT_LINGER_MS = 1500;
constexpr uint32 TOMB_COVER_MS = 8000;
constexpr float ESCAPE_TOMB_KEEP = 8.0f;
constexpr float STAND_TURN_DEG = 10.0f;
constexpr uint8 STAND_TURNS = 6;
constexpr float TOUT_TURNS[] = {0.0f, 15.0f, -15.0f, 30.0f, -30.0f};
constexpr float FREE_OUT_TURNS[] = {0.0f, 15.0f, 30.0f};
constexpr uint32 BOMB_LANDS_MS = 5500;
constexpr int32 BLAST_HOLD_MS = 4000;
constexpr float BOMB_HIDE_MARGIN_MS = 1000.0f;
constexpr float BOMB_HIDE_KEEP = 0.75f;
constexpr size_t SPARE_AFTER_BLASTS = 3;
constexpr size_t KEPT_TOMBS_MIN = 2;
constexpr float PLAYER_HIDE_SLACK = 3.5f;
constexpr float HIDE_STEP_IN = 1.0f;
constexpr uint8 HIDE_STEPS_IN = 2;
constexpr float COLD_CLEAR = 26.0f;
constexpr float NITRO_MARGIN_MS = 500.0f;
constexpr float TANK_HEAL_PCT = 50.0f;
constexpr float COLD_HEAL_OUT = 36.0f;
constexpr float COLD_HEAL_NEAR = 25.0f;
constexpr float COLD_HEAL_FAR = 32.0f;
constexpr int32 COLD_CARRIER_LEAD_MS = 1000;
constexpr float TAIL_WAIT_MARGIN_MS = 1000.0f;
constexpr int32 TAIL_OVERDUE_MS = 6000;
constexpr int32 TAIL_SPLASH_LEAD_MS = 7000;
constexpr float BLOCK_IN = 1.5f;
constexpr float BLOCK_BREATH_KEEP_DEG = 40.0f;
constexpr float BLOCK_BREATH_REACH = 62.0f;
constexpr uint32 SPELL_SG_DEMONIC_CIRCLE_SUMMON = 48018;
constexpr uint32 SPELL_SG_DEMONIC_CIRCLE_TELEPORT = 48020;
constexpr float CIRCLE_KEEP = COLD_RANGE - PARK;
constexpr float CIRCLE_USE = 36.0f;
constexpr float CIRCLE_REACH = 40.0f;

enum class StandKind : uint8
{
    None,
    Tank,
    Melee,
    Flank,
    Ranged,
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
    float const x = wanted.GetPositionX();
    float const y = wanted.GetPositionY();
    float const level = bot->GetMapWaterOrGroundLevel(x, y, tomb.GetPositionZ());
    Position spot(x, y, level > INVALID_HEIGHT ? level : tomb.GetPositionZ());

    PathGenerator path(bot);
    path.SetUseRaycast(true);
    if (path.CalculatePath(tomb.GetPositionX(), tomb.GetPositionY(), tomb.GetPositionZ(), spot.GetPositionX(),
                           spot.GetPositionY(), spot.GetPositionZ(), false) &&
        !path.GetPath().empty() &&
        !(path.GetPathType() & ~(PATHFIND_NORMAL | PATHFIND_SHORTCUT | PATHFIND_INCOMPLETE | PATHFIND_FARFROMPOLY_END)))
    {
        G3D::Vector3 const& end = path.GetPath().back();
        float const ground = bot->GetMapWaterOrGroundLevel(end.x, end.y, end.z);
        spot = Position(end.x, end.y, ground > INVALID_HEIGHT ? ground : end.z);
    }

    if (spot.GetExactDist2d(wanted) > FLOOR_TOLERANCE ||
        std::fabs(spot.GetPositionZ() - tomb.GetPositionZ()) > FLOOR_Z_SLACK)
        return false;

    out = spot;
    return true;
}

bool HideSpot(Player* bot, Position const& from, Position const& tomb, float behind, Position& out)
{
    for (uint8 step = 0; step <= HIDE_STEPS_IN; ++step)
        if (TombFloorSpot(bot, tomb, Behind(from, tomb, behind - step * HIDE_STEP_IN), out))
            return true;

    return false;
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

bool HealsHolderInCold(SgState const& st, Player* bot)
{
    return st.holder != bot->GetGUID() &&
           (IsHealer(bot) || bot->GetAuraOfRankedSpell(SPELL_FROST_RESISTANCE_AURA_RANK_1, bot->GetGUID()));
}

bool UnchainedEndsInCold(SgState const& st, Player* bot, Spell* cold)
{
    Aura const* magic = bot->GetAura(SPELL_SG_UNCHAINED_MAGIC);
    return magic && HealsHolderInCold(st, bot) && !bot->HasAura(SPELL_SG_INSTABILITY) &&
           magic->GetDuration() <= cold->GetCastTimeRemaining() + COLD_CARRIER_LEAD_MS;
}

template <size_t N>
Position TankColdSpot(Player* bot, Position const& her, float deg, float const (&turns)[N], float sign = 1.0f)
{
    for (float turn : turns)
        if (Position spot; FloorSpot(bot, PolarSpot(her, {deg + sign * turn, COLD_HOLDER.r}), spot))
            return spot;

    return FloorOrEdge(bot, her, PolarSpot(her, {deg, COLD_HOLDER.r}));
}

bool SpellReady(Player* bot, uint32 spellId)
{
    return bot->HasSpell(spellId) && !bot->GetSpellHistory()->HasCooldown(spellId);
}

bool InCircleBand(SgState const& st, Position const& spot)
{
    float const off = spot.GetExactDist2d(st.anchor);
    return off >= CIRCLE_KEEP && off <= CIRCLE_USE;
}

GameObject* UsableCircle(SgState const& st, Player* bot)
{
    GameObject* circle =
        bot->getClass() == CLASS_WARLOCK ? bot->GetGameObject(SPELL_SG_DEMONIC_CIRCLE_SUMMON) : nullptr;
    return circle && InCircleBand(st, circle->GetPosition()) ? circle : nullptr;
}

Position HolderColdSpot(SgState const& st, Position const& her)
{
    auto const itr = st.bots.find(st.holder);
    return itr != st.bots.end() && itr->second.cold ? itr->second.coldSpot : PolarSpot(her, COLD_HOLDER);
}

bool HolderSideEscape(SgState const& st, Player* bot, Position const& her, std::vector<Position> const& hazards,
                      Position& out)
{
    Position const holder = HolderColdSpot(st, her);
    std::vector<Position> const backlash = IsHeroic(bot) ? BacklashHazards(st, bot) : std::vector<Position>();
    std::vector<Position> const cold =
        bot->GetExactDist2d(her) > COLD_RANGE ? std::vector<Position>{her} : std::vector<Position>();
    bool found = false;
    float best = 0.0f;
    for (Position const& node : ProbedNodesWithin(her, COLD_HEAL_OUT))
    {
        float const toHolder = node.GetExactDist2d(holder);
        float const distance = bot->GetExactDist2d(node);
        if (node.GetExactDist2d(her) <= COLD_RANGE || toHolder < COLD_HEAL_NEAR || toHolder > COLD_HEAL_FAR ||
            !OnRangedSide(her, node) || EscapeFouled(st, hazards, node) || NearestHazard(backlash, node) < BACKLASH_KEEP ||
            !SegmentClear(cold, bot->GetPosition(), node, COLD_CLEAR) || (found && distance >= best))
            continue;

        out = node;
        best = distance;
        found = true;
    }

    return found;
}

void UpdateCold(SgState& st, SgBotState& bs, Player* bot, Creature* boss)
{
    Spell* cast = boss->IsInCombat() && st.phase != IccSindragosaPhaseId::Air ? ColdCast(boss) : nullptr;
    if (!cast || IsTombed(bot))
    {
        bs.cold = false;
        bs.coldHold = false;
        bs.coldNote = "none";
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

    bool const healsHolder = HealsHolderInCold(st, bot);
    bool const carrier = CarriesUnchained(bot) && !UnchainedEndsInCold(st, bot, cast);
    bool const out = bot->GetExactDist2d(boss) > COLD_RANGE;
    if (bs.cold && healsHolder && out && !carrier && bs.coldNote.rfind("unchained", 0) == 0)
        bs.cold = false;

    bool const nearHolder = !healsHolder || bot->GetExactDist2d(HolderColdSpot(st, her)) <= COLD_HEAL_FAR;
    bs.coldHold = !bs.cold && out && nearHolder;
    if (bs.cold || bs.coldHold)
        return;

    if (out)
    {
        bs.cold = !(bs.unchainedValid && carrier) && HolderSideEscape(st, bot, her, BeaconHazards(st, bot), bs.coldSpot);
        bs.coldHold = !bs.cold;
        if (bs.cold)
            bs.coldNote = "heal range";

        return;
    }

    bs.cold = true;
    if (st.holder == bot->GetGUID())
    {
        bs.coldSpot = TankColdSpot(bot, her, COLD_HOLDER.deg, TOUT_TURNS);
        bs.coldNote = "tout";
        return;
    }

    if (RoleOf(st, bot) == TankRole::Free && bot->GetExactDist2d(her) > BODY_KEEP)
    {
        bs.coldSpot = TankColdSpot(bot, her, STAND_FLANK.deg, FREE_OUT_TURNS, TowardTail(STAND_FLANK.deg));
        bs.coldNote = "free out";
        return;
    }

    if (bs.unchainedValid && carrier)
    {
        bs.coldSpot = bs.unchainedSpot;
        bs.coldNote = "unchained " + std::to_string(bs.unchainedFor);
        return;
    }

    std::vector<Position> const hazards = BeaconHazards(st, bot);
    if (GameObject* circle = carrier ? nullptr : UsableCircle(st, bot))
        if (circle->GetExactDist2d(her) > COLD_CLEAR && bot->GetExactDist2d(circle) <= CIRCLE_REACH &&
            SpellReady(bot, SPELL_SG_DEMONIC_CIRCLE_TELEPORT) && !EscapeFouled(st, hazards, circle->GetPosition()))
        {
            bs.coldSpot = circle->GetPosition();
            bs.coldNote = "circle";
            return;
        }

    if (healsHolder && HolderSideEscape(st, bot, her, hazards, bs.coldSpot))
    {
        bs.coldNote = "heal range";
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

void UpdateSplash(SgBotState& bs, Player* bot, std::vector<Position> const& hazards, Position const* destination,
                  std::vector<HazardCircle> const& tail)
{
    if (hazards.empty() || IsBeaconed(bot) || IsTombed(bot))
    {
        bs.splash = false;
        NoteDerived(bot, "sg.splash", "none");
        return;
    }

    float const nearest = NearestHazard(hazards, bot->GetPosition());
    if (nearest >= (bs.splash ? SPLASH_CLEAR : SPLASH_TRIGGER))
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

    if (bs.splash && NearestHazard(hazards, bs.splashSpot) >= SPLASH_CLEAR && !inTail(bs.splashSpot))
        return;

    if (destination && NearestHazard(hazards, *destination) >= SPLASH_CLEAR && !inTail(*destination) &&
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

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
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

    bool const keptHide = st.keptTombs.empty() || !bs.hideTomb || st.keptTombs.count(bs.hideTomb);
    if (bs.hideMarker == marker->guid && (!bs.hideTomb || FindTomb(st, bs.hideTomb)) && keptHide)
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
    std::vector<Hide> spare;
    for (TombInfo const& tomb : st.tombs)
    {
        Position spot;
        if (tomb.pos.GetExactDist2d(marker->pos) < BOMB_TOMB_MIN ||
            !HideSpot(bot, marker->pos, tomb.pos, BOMB_HIDE_BEHIND, spot))
            continue;

        float const distance = bot->GetExactDist2d(spot);
        bool const reached = speed > 0.0f && distance / speed * 1000.0f + BOMB_HIDE_MARGIN_MS <= left;
        bool const keeps = st.keptTombs.empty() || st.keptTombs.count(tomb.guid);
        (keeps ? hides : spare).push_back({&tomb, spot, distance, reached});
    }

    if (hides.empty())
        hides.swap(spare);

    if (hides.empty())
        return;

    std::unordered_map<ObjectGuid, uint32> takers;
    for (auto const& entry : st.bots)
        if (entry.first != bot->GetGUID() && entry.second.hideMarker == marker->guid && entry.second.hideTomb)
            ++takers[entry.second.hideTomb];

    Map const* map = bot->GetMap();
    auto const share = [&](Hide const& hide)
    {
        auto const itr = takers.find(hide.tomb->guid);
        float const taken = itr == takers.end() ? 0.0f : static_cast<float>(itr->second);
        float const floorPct = HeldTombFloorPct(st, map, *hide.tomb);
        return (std::max(hide.tomb->healthPct - floorPct, 0.0f) + 1.0f) / (taken + 1.0f);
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

bool BlockHealer(SgState const& st, SgBotState const& bs, Player* bot, Creature* boss)
{
    auto const duty = st.healer.find(bot->GetGUID());
    return boss->IsInCombat() && duty != st.healer.end() && static_cast<HealDuty>(duty->second) == HealDuty::Raid &&
           !IsTombed(bot) && !IsBeaconed(bot) && !CarriesUnchained(bot) && !bs.unchainedHeld;
}

bool BlockOpen(SgState const& st, Player* bot, Creature* boss, TombInfo const& tomb)
{
    if (!tomb.asphyxiating || !tomb.prisoner || tomb.prisoner == bot->GetGUID())
        return false;

    if (st.phase == IccSindragosaPhaseId::Air || boss->GetExactDist2d(tomb.pos) > BLOCK_BREATH_REACH)
        return true;

    if (boss->GetExactDist2d(tomb.pos) <= BODY_KEEP)
        return false;

    Unit* victim = boss->GetVictim();
    float const line = victim ? boss->GetAbsoluteAngle(victim) : boss->GetOrientation();
    float const off = std::remainder(boss->GetAbsoluteAngle(tomb.pos) - line, 2.0f * static_cast<float>(M_PI));
    return std::fabs(off) * 180.0f / static_cast<float>(M_PI) >= BLOCK_BREATH_KEEP_DEG;
}

void UpdateBlockHeal(SgState& st, SgBotState& bs, Player* bot, Creature* boss)
{
    if (!BlockHealer(st, bs, bot, boss))
    {
        bs.blockTomb.Clear();
        return;
    }

    if (TombInfo const* held = bs.blockTomb ? FindTomb(st, bs.blockTomb) : nullptr)
        if (BlockOpen(st, bot, boss, *held))
            return;

    bs.blockTomb.Clear();
    std::unordered_set<ObjectGuid> taken;
    for (auto const& entry : st.bots)
        if (entry.first != bot->GetGUID() && entry.second.blockTomb)
            taken.insert(entry.second.blockTomb);

    MarkerInfo const* marker = st.phase == IccSindragosaPhaseId::Air ? OldestMarker(st) : nullptr;
    Position const from = marker ? marker->pos : boss->GetPosition();
    auto const key = [bot](TombInfo const& tomb)
    { return std::make_tuple(-static_cast<int32>(tomb.tier), -tomb.healthPct, bot->GetExactDist2d(tomb.pos)); };

    TombInfo const* best = nullptr;
    Position bestSpot;
    for (TombInfo const& tomb : st.tombs)
    {
        Position spot;
        if (taken.count(tomb.guid) || !BlockOpen(st, bot, boss, tomb) || (best && key(tomb) >= key(*best)) ||
            !HideSpot(bot, from, tomb.pos, BLOCK_IN, spot))
            continue;

        best = &tomb;
        bestSpot = spot;
    }

    if (!best)
        return;

    bs.blockTomb = best->guid;
    bs.blockSpot = bestSpot;
}

bool BlockReady(SgBotState const& bs)
{
    return bs.blockTomb && (!bs.hideMarker || !bs.hideTomb || bs.hideTomb == bs.blockTomb);
}

bool HidesFromBuffet(SgState const& st, Player* bot, uint32 stacks, uint32 hideAt)
{
    return stacks >= hideAt && st.phase == IccSindragosaPhaseId::Last && !IsHolderOrSwapper(st, bot) &&
           !IsBeaconed(bot) && !IsTombed(bot) && !(IsHeroic(bot) && bot->HasAura(SPELL_SG_INSTABILITY));
}

void UpdateBuffetHide(SgState& st, SgBotState& bs, Player* bot, Creature* boss, uint32 now)
{
    uint32 const stacks = BuffetStacks(bot, boss);
    bool const healer = IsHealer(bot);
    bool const freeTank = RoleOf(st, bot) == TankRole::Free;
    if ((!stacks && !freeTank) || IsHolderOrSwapper(st, bot))
        bs.buffetTried.Clear();

    if ((!stacks && !healer) || !boss->IsInCombat() || IsTombed(bot) || IsHolderOrSwapper(st, bot) ||
        st.phase != IccSindragosaPhaseId::Last || (bs.buffetTomb && !FindTomb(st, bs.buffetTomb)))
        bs.buffetTomb.Clear();

    uint32 const hideAt = freeTank || healer ? FREE_TANK_HIDE_STACKS : BUFFET_HIDE_STACKS;
    if (bs.buffetTomb || !HidesFromBuffet(st, bot, stacks, hideAt))
        return;

    TombInfo const* tomb = FindTomb(st, st.newestTomb);
    if (!tomb || bs.buffetTried == tomb->guid)
        return;

    bs.buffetTried = tomb->guid;
    Position spot;
    if (!HideSpot(bot, boss->GetPosition(), tomb->pos, BUFFET_HIDE_BEHIND, spot))
        return;

    auto const duty = st.healer.find(bot->GetGUID());
    bool const raidHealer = duty != st.healer.end() && static_cast<HealDuty>(duty->second) == HealDuty::Raid;
    if (healer && !raidHealer)
    {
        Player* holder = PlayerOf(bot, st.holder);
        if (!holder || holder->GetExactDist2d(spot) > HEAL_REACH)
            return;
    }

    bs.buffetTomb = tomb->guid;
    bs.buffetSpot = spot;
    bs.buffetSinceMs = now;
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

StandKind StandFor(SgState const& st, Player* bot, Creature* boss, uint32 now)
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

        auto const itr = st.bots.find(bot->GetGUID());
        bool const hid = itr != st.bots.end() && itr->second.hidThisAir;
        return hid ? StandKind::None : StandKind::Stage;
    }

    if (st.holder == bot->GetGUID())
        return StandKind::Tank;

    bool const swapWalk = st.swapper == bot->GetGUID() && !st.swapMissed && st.lastBreathMs &&
                          getMSTimeDiff(st.lastBreathMs, now) >= SWAP_WALK_MS;
    if (swapWalk)
        return StandKind::Tank;

    if (IsTankPlayer(bot))
        return OnFlank(st, bot) ? StandKind::Flank : StandKind::Melee;

    if (IsSgRearTombPick(st, bot) || IsSgLastTombPick(st, bot))
        return StandKind::None;

    return PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsRanged(bot) ? StandKind::Ranged : StandKind::Melee;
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
            return st.stands.ranged;
        case StandKind::Stage:
            return ICC_SG_STAGE;
        default:
            return st.anchor;
    }
}

char const* StandName(StandKind kind)
{
    switch (kind)
    {
        case StandKind::Tank:
            return "T";
        case StandKind::Melee:
            return "M";
        case StandKind::Flank:
            return "F";
        case StandKind::Ranged:
            return "S";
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
                   InCircleBand(st, bot->GetPosition()) && !IsTombed(bot) && !IsBeaconed(bot) &&
                   !CarriesUnchained(bot) && bot->HasSpell(SPELL_SG_DEMONIC_CIRCLE_SUMMON);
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
    if (stands.valid && stands.anchor.GetExactDist2d(st.anchor) < 0.1f)
        return;

    stands.valid = true;
    stands.anchor = st.anchor;
    stands.tank = FloorOrEdge(bot, st.anchor, PolarSpot(st.anchor, STAND_HOLDER));
    stands.melee = FloorStand(bot, st.anchor, STAND_MELEE);
    stands.flank = FloorStand(bot, st.anchor, STAND_FLANK);
    stands.ranged = FloorStand(bot, st.anchor, STAND_RANGED);
    for (size_t i = 0; i < sizeof(TOMB_SPOTS) / sizeof(TOMB_SPOTS[0]); ++i)
        stands.tombs[i] = FloorStand(bot, st.anchor, TOMB_SPOTS[i]);
}

void UpdateKeptTombs(SgState& st, Player* bot, uint32 now)
{
    if (st.phase != IccSindragosaPhaseId::Air || st.released)
    {
        st.tombKeep = 0;
        st.blastHold = false;
        return;
    }

    size_t blasted = 0;
    for (ObjectGuid const& guid : st.airMarkers)
        blasted += std::none_of(st.markers.begin(), st.markers.end(),
                                [&](MarkerInfo const& marker) { return marker.guid == guid; });

    MarkerInfo const* marker = OldestMarker(st);
    st.blastHold = IsHeroic(bot) && marker &&
                   static_cast<int32>(marker->seenMs + BOMB_LANDS_MS - now) <= BLAST_HOLD_MS;
    if (st.keptTombs.empty() && marker && blasted >= SPARE_AFTER_BLASTS)
    {
        size_t air = 0;
        std::vector<TombInfo const*> hides;
        for (TombInfo const& tomb : st.tombs)
        {
            if (!tomb.air)
                continue;

            ++air;
            Position spot;
            if (!tomb.skulled && tomb.pos.GetExactDist2d(marker->pos) >= BOMB_TOMB_MIN &&
                HideSpot(bot, marker->pos, tomb.pos, BOMB_HIDE_BEHIND, spot))
                hides.push_back(&tomb);
        }

        float const keptFloor = KeptTombFloorPct(bot->GetMap());
        auto const key = [keptFloor](TombInfo const* tomb)
        {
            return std::make_tuple(tomb->danger, tomb->healthPct <= keptFloor, -static_cast<int32>(tomb->tier),
                                   -tomb->healthPct);
        };
        std::sort(hides.begin(), hides.end(), [&](TombInfo const* a, TombInfo const* b) { return key(a) < key(b); });
        size_t const keep = std::max(KEPT_TOMBS_MIN, air / 2);
        for (size_t i = 0; i < hides.size() && i < keep; ++i)
            st.keptTombs.insert(hides[i]->guid);
    }

    st.tombKeep = static_cast<uint32>(st.keptTombs.size());
}

void AddPlayerCovers(SgState& st, std::vector<Player*> const& members)
{
    if (st.phase != IccSindragosaPhaseId::Air)
        return;

    for (Player* member : members)
    {
        if (IsDutyBot(member) || !member->IsAlive() || IsTombed(member))
            continue;

        for (MarkerInfo const& marker : st.markers)
            for (TombInfo const& tomb : st.tombs)
                if (tomb.pos.GetExactDist2d(marker.pos) >= BOMB_TOMB_MIN &&
                    member->GetExactDist2d(Behind(marker.pos, tomb.pos, BOMB_HIDE_BEHIND)) <= PLAYER_HIDE_SLACK)
                    st.coverTombs.insert(tomb.guid);
    }
}

void UpdateWalks(SgState& st, SgBotState& bs, Player* bot, Creature* boss, uint32 now)
{
    if (!bot->IsAlive())
    {
        bs = SgBotState();
        return;
    }

    UpdateUnchainedSpot(st, bs, bot);
    UpdateCold(st, bs, bot, boss);
    UpdateBombHide(st, bs, bot, boss, now);
    UpdateBuffetHide(st, bs, bot, boss, now);
    UpdateFreeWait(st, bs, bot, boss, now);
    UpdateBlockHeal(st, bs, bot, boss);

    StandKind const stand = StandFor(st, bot, boss, now);
    Position const standSpot = StandSpot(st, stand);
    bool const live = boss->IsInCombat();
    bool const unchainedWalk = live && bs.unchainedValid && CarriesUnchained(bot);
    bool const block = BlockReady(bs);

    Position const* destination = nullptr;
    if (block)
        destination = &bs.blockSpot;
    else if (bs.hideTomb && bs.hideMarker)
        destination = &bs.hideSpot;
    else if (bs.buffetTomb)
        destination = &bs.buffetSpot;
    else if (bs.freeWait)
        destination = &bs.freeWaitSpot;
    else if (unchainedWalk)
        destination = &bs.unchainedSpot;
    else if (stand != StandKind::None)
        destination = &standSpot;

    std::vector<Position> const hazards = live ? BeaconHazards(st, bot) : std::vector<Position>();
    std::vector<HazardCircle> tail;
    if (TailSplashDue(st, boss, now))
        tail.emplace_back(TailSmashPoint(boss), TAIL_KEEP);

    UpdateSplash(bs, bot, hazards, destination, tail);

    auto const beaconSpot = st.beaconSpots.find(bot->GetGUID());
    bool const beaconWalk = live && IsBeaconed(bot) && !IsTombed(bot) && beaconSpot != st.beaconSpots.end();
    std::vector<Position> const unstable =
        live && stand == StandKind::Stage ? BacklashHazards(st, bot) : std::vector<Position>();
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
    else if (block && !dodge)
    {
        bs.tailWait = TailWaitDue(st, bot, boss, bs.blockSpot, now);
        SetWalk(bs, bot, bs.tailWait ? WalkKind::None : WalkKind::Block, bs.blockSpot);
    }
    else if (bs.hideTomb && bs.hideMarker)
        SetWalk(bs, bot, WalkKind::BombHide, bs.hideSpot);
    else if (beaconWalk)
        SetWalk(bs, bot, WalkKind::Beacon, beaconSpot->second);
    else if (dodge)
    {
        bs.tailDodge = true;
        SetWalk(bs, bot, WalkKind::Stand, dodgeSpot);
    }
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
    bs.owned = bs.walk != WalkKind::None || bs.coldHold || standYields || airHold || holds || bs.unchainedWait ||
               healStop || bs.tailWait;
    bs.halt = bs.walk == WalkKind::None && (standYields || holds || bs.unchainedWait || healStop || bs.tailWait);
    bs.nitro = live ? NitroDue(st, bs, bot, boss, now) : WalkKind::None;
    UpdateCircle(st, bs, bot, boss, stand);

    char const* const standNote = bs.tailDodge                 ? "dodge"
                                  : bs.walk == WalkKind::Stand ? StandName(stand)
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

    if (bs.walk == WalkKind::Block)
        NoteDerived(bot, "sg.hide", Tag("block", bs.blockTomb));
    else if (bs.hideTomb && bs.hideMarker)
        NoteDerived(bot, "sg.hide", Tag("bomb", bs.hideTomb));
    else if (bs.buffetTomb)
        NoteDerived(bot, "sg.hide", Tag("buffet", bs.buffetTomb));
    else if (bs.freeWait)
        NoteDerived(bot, "sg.hide", "wait");
    else
        NoteDerived(bot, "sg.hide", "none");
}

void UpdateTombCovers(SgState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    std::unordered_set<ObjectGuid> covers;
    std::unordered_map<ObjectGuid, std::pair<ObjectGuid, uint32>> playerHides;
    if (st.phase == IccSindragosaPhaseId::Last && boss->IsInCombat())
    {
        for (auto const& entry : st.bots)
        {
            SgBotState const& bs = entry.second;
            if (!bs.buffetTomb || getMSTimeDiff(bs.buffetSinceMs, now) > TOMB_COVER_MS || !FindTomb(st, bs.buffetTomb))
                continue;

            Player* member = PlayerOf(bot, entry.first);
            if (member && member->IsAlive() && BuffetStacks(member, boss))
                covers.insert(bs.buffetTomb);
        }

        Position const her = boss->GetPosition();
        for (Player* member : members)
        {
            if (IsDutyBot(member) || !member->IsAlive() || IsTombed(member) || !BuffetStacks(member, boss))
                continue;

            for (TombInfo const& tomb : st.tombs)
            {
                if (tomb.air || member->GetExactDist2d(Behind(her, tomb.pos, BUFFET_HIDE_BEHIND)) > PLAYER_HIDE_SLACK)
                    continue;

                auto const seen = st.playerHides.find(member->GetGUID());
                uint32 const since =
                    seen != st.playerHides.end() && seen->second.first == tomb.guid ? seen->second.second : now;
                playerHides.emplace(member->GetGUID(), std::make_pair(tomb.guid, since));
                if (getMSTimeDiff(since, now) <= TOMB_COVER_MS)
                    covers.insert(tomb.guid);

                break;
            }
        }
    }

    st.playerHides = std::move(playerHides);
    std::vector<ObjectGuid> lifted;
    for (ObjectGuid const& guid : st.tombCover)
        if (!covers.count(guid))
            lifted.push_back(guid);

    for (ObjectGuid const& guid : lifted)
        st.tombCover.erase(guid);

    for (ObjectGuid const& guid : covers)
        st.tombCover.insert(guid);
}

bool GetSgColdWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Cold, spot); }
bool GetSgSplashWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Splash, spot); }
bool GetSgBombHideWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::BombHide, spot); }
bool GetSgBeaconWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Beacon, spot); }
bool GetSgBuffetHideWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::BuffetHide, spot); }
bool GetSgUnchainedWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Unchained, spot); }
bool GetSgStandWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Stand, spot); }
bool GetSgBlockWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Block, spot); }
bool IsSgCircleSummonDue(PlayerbotAI* botAI) { return CircleOf(botAI, false); }
bool IsSgCircleTeleportDue(PlayerbotAI* botAI) { return CircleOf(botAI, true); }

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
