/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideStands.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <vector>

#include "Creature.h"
#include "GameObject.h"
#include "ICCData.h"
#include "ICCSharedHelpers.h"
#include "PetDefines.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "PutricideDodge.h"
#include "PutricidePlague.h"
#include "PutricideRound.h"
#include "PutricideStack.h"
#include "PutricideTargets.h"
#include "RaidCombatHelpers.h"
#include "SpellHistory.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccPutricide
{
namespace
{
constexpr uint8 STAND_TANK = 1;
constexpr uint8 STAND_STAY = 2;
constexpr uint8 STAND_REACH = 3;
constexpr uint8 STAND_MELEE = 4;
constexpr uint8 STAND_PLACE = 5;
constexpr uint8 STAND_ROUND = 6;
constexpr uint8 STAND_OPENING = 7;
constexpr uint8 STAND_WALL = 8;
constexpr float REACH_LEAVE = 24.0f;
constexpr float REACH_BACK = 16.0f;
constexpr float REACH_RADIUS = 13.0f;
constexpr uint8 REACH_BEARINGS = 16;

constexpr uint8 SPOT_CENTRE = 1;
constexpr uint8 RING_FIRST = 10;
constexpr float WALL_STEP_DEG = 360.0f / PP_WALL_SPOTS;
constexpr float SPOT_BOSS_CLEAR = 9.0f;
constexpr float SPOT_PUDDLE_MARGIN = 2.0f;
constexpr float SPOT_EATEN_CLEAR = 5.0f;
constexpr float SPOT_BOMB_CLEAR = 9.0f;
constexpr float SPOT_PICK_MARGIN = 1.0f;
constexpr float SPOT_SWITCH_MARGIN = 2.0f;
constexpr float SPOT_TIE = 0.5f;
constexpr float SPOT_LEFT = 10.0f;
constexpr float DRAG_SHORT = 1.5f;
constexpr float STAND_PUDDLE_CLEAR = 0.5f;
constexpr float STAND_BLAST_CLEAR = 0.5f;
constexpr float MELEE_PUDDLE_CLEAR = 1.0f;
constexpr float MELEE_PICK_AHEAD = 2.0f;
constexpr float MELEE_KEEP = 1.0f;
constexpr float MELEE_ON_HIM = 0.5f;
constexpr float MELEE_ARC = 75.0f * PI_F / 180.0f;
constexpr float MELEE_KEEP_ARC = 85.0f * PI_F / 180.0f;
constexpr uint8 MELEE_BEARINGS = 16;
constexpr float MELEE_NEAR_RINGS[] = {2.0f, 4.0f, 6.0f};
constexpr float MELEE_WAIT_NEAR = 5.0f;
constexpr uint32 ADDS_APPEAR_MS = 10000;
constexpr float LAB_RADIUS = 45.0f;
constexpr float LAB_WALL_RADIUS = 8.0f;
constexpr float CIRCLE_SPOT_REACH = 3.0f;
constexpr float CIRCLE_TABLE_REACH = 12.0f;
constexpr char const* CIRCLE_SUMMON = "demonic circle: summon";

constexpr uint32 WALL_MAX_MS = 16000;
constexpr float WALL_PARK = 0.3f;
constexpr float WALL_UNPARK = 1.0f;

constexpr float HOLD_GAP = 3.5f;
constexpr float HOLD_GAP_MIN = 0.5f;
constexpr float HOLD_NEAR = 10.0f;
constexpr float HOLD_BOMB_CLEAR = 9.0f;
constexpr float HOLD_PICK_MARGIN = 2.0f;
constexpr float HOLD_SLACK = 4.0f;
constexpr float HOLD_RING_STEP = 2.0f;
constexpr float HOLD_RING_MAX = 30.0f;
constexpr uint8 HOLD_BEARINGS = 24;
constexpr float HOLD_ARRIVED = 2.0f;
constexpr float HOLD_LEFT = 5.0f;
constexpr float TANK_STEP = PI_F / 8.0f;
constexpr uint8 TANK_STEPS = 8;
constexpr float TANK_DRIFT = 2.0f;
constexpr float LINE_TURNS[] = {0.0f, PI_F / 4.0f, -PI_F / 4.0f, 3.0f * PI_F / 8.0f, -3.0f * PI_F / 8.0f};
constexpr float SPOT_LEAVE_AHEAD = 2.0f;

constexpr float STAY_HEAL_MARGIN = 4.0f;

constexpr float PLACE_KEEP_MARGIN = PP_STAND_PARK;
constexpr float PLACE_PICK_MARGIN = PLACE_KEEP_MARGIN + 1.0f;
constexpr float PLACE_PUDDLE_AHEAD = 2.0f;
constexpr float PLACE_RESERVE_AHEAD = 6.0f;
constexpr float PLACE_REACH_SLACK = 3.0f;
constexpr float BOSS_REACH = 36.0f;
constexpr float HUNTER_BOSS_REACH = 41.0f;
constexpr float PLACE_FLOOR_SLACK = 1.0f;
constexpr float PLACE_ROOM_SLACK = 1.0f;
constexpr float PLACE_SPREAD = PP_CARRIER_CLEAR;
constexpr float PLACE_SPREAD_SLACK = 0.5f;
constexpr float PLACE_CARRIER_NEAR = 10.0f;
constexpr float PLACE_RING_STEP = 1.5f;
constexpr float PLACE_RING_MAX = 50.0f;
constexpr float PLACE_DETOUR = 10.0f;
constexpr uint8 PLACE_BEARINGS = 24;
constexpr uint32 PLACE_RETRY_MS = 1000;
constexpr float HOME_KEEP = 14.0f;
constexpr float HOME_PICK = 9.0f;
constexpr float HOME_FULL_INSIDE = 1.0f;
constexpr float HUNTER_DEAD_ZONE = 5.0f;
constexpr float HUNTER_ADD_FLOOR = 8.0f;

constexpr float ROUND_REACH_INSIDE = 1.0f;
constexpr float ROUND_PUDDLE_CLEAR = 0.8f;
constexpr uint8 ROUND_BEARINGS = 16;

constexpr float OPENING_MARGIN = 5.0f;
constexpr float OPENING_PET_MARGIN = 1.0f;

char const* StandName(Stand const& stand)
{
    if (!stand.held)
        return "none";

    switch (stand.id)
    {
        case STAND_TANK:
            return "tank";
        case STAND_STAY:
            return "stay";
        case STAND_REACH:
            return "reach";
        case STAND_MELEE:
            return "melee";
        case STAND_PLACE:
            return "place";
        case STAND_ROUND:
            return "round";
        case STAND_OPENING:
            return "opening";
        case STAND_WALL:
            return "wall";
        default:
            return "none";
    }
}

Position RingPoint(Position const& centre, float radius, float bearingDeg)
{
    float const angle = bearingDeg * PI_F / 180.0f;
    return Position(centre.GetPositionX() + radius * std::cos(angle), centre.GetPositionY() + radius * std::sin(angle),
                    ICC_PP_CENTER.GetPositionZ());
}

bool IsWallSpot(uint8 id) { return id >= PP_WALL_FIRST && id <= PP_SPOT_COUNT; }

Position SpotPos(uint8 id)
{
    if (id == PP_SPOT_TABLE)
        return ICC_PP_TABLE;

    if (id <= SPOT_CENTRE)
        return ICC_PP_CENTER;

    if (IsWallSpot(id))
        return RingPoint(ICC_PP_CENTER, PP_WALL_RADIUS, WALL_STEP_DEG * (id - PP_WALL_FIRST));

    if (id < RING_FIRST)
        return RingPoint(ICC_PP_CENTER, PP_SPOT_RING_NEAR, 45.0f * (id - 2));

    return RingPoint(ICC_PP_CENTER, PP_SPOT_RING_FAR, 22.5f + 45.0f * (id - RING_FIRST));
}

bool SpotFouled(PpState const& st, Position const& at, float extra)
{
    float const clear = PuddlesEaten(st) ? SPOT_EATEN_CLEAR : SPOT_BOSS_CLEAR + SPOT_PUDDLE_MARGIN;
    if (std::any_of(st.puddles.begin(), st.puddles.end(), [&](Puddle const& puddle)
                    { return puddle.at.GetExactDist2d(at) < puddle.radius + clear + extra; }))
        return true;

    return std::any_of(st.bombs.begin(), st.bombs.end(),
                       [&](Bomb const& bomb) { return bomb.at.GetExactDist2d(at) < SPOT_BOMB_CLEAR + extra; });
}

float SpotClearance(PpState const& st, Position const& at)
{
    float clearance = 1000.0f;
    for (Puddle const& puddle : st.puddles)
        clearance = std::min(clearance, puddle.at.GetExactDist2d(at) - puddle.radius);
    for (Bomb const& bomb : st.bombs)
        clearance = std::min(clearance, bomb.at.GetExactDist2d(at));

    return clearance;
}

Position TankStandFor(Position const& spot, Position const& from, Creature* boss)
{
    float dx = spot.GetPositionX() - from.GetPositionX();
    float dy = spot.GetPositionY() - from.GetPositionY();
    float length = std::sqrt(dx * dx + dy * dy);
    if (length < 1.0f)
    {
        dx = spot.GetPositionX() - ICC_PP_CENTER.GetPositionX();
        dy = spot.GetPositionY() - ICC_PP_CENTER.GetPositionY();
        length = std::sqrt(dx * dx + dy * dy);
    }

    if (length < 1.0f)
    {
        dx = 0.0f;
        dy = -1.0f;
        length = 1.0f;
    }

    float const reach = MeleeRange(boss) - DRAG_SHORT;
    return Position(spot.GetPositionX() + dx / length * reach, spot.GetPositionY() + dy / length * reach,
                    ICC_PP_CENTER.GetPositionZ());
}

Position AtAngle(Position const& from, float radius, float angle)
{
    return Position(from.GetPositionX() + radius * std::cos(angle), from.GetPositionY() + radius * std::sin(angle),
                    ICC_PP_CENTER.GetPositionZ());
}

float AngleTo(Position const& from, Position const& to)
{
    return std::atan2(to.GetPositionY() - from.GetPositionY(), to.GetPositionX() - from.GetPositionX());
}

bool InPuddle(PpState const& st, Position const& at, float clear)
{
    return std::any_of(st.puddles.begin(), st.puddles.end(), [&](Puddle const& puddle)
                       { return puddle.at.GetExactDist2d(at) < puddle.radius + clear; });
}

bool StandFouled(PpState const& st, Position const& at, float clear)
{
    if (!OnPpFloor(at) || InPuddle(st, at, PUDDLE_GROWTH + clear))
        return true;

    return std::any_of(st.bombs.begin(), st.bombs.end(), [&at](Bomb const& bomb)
                       { return bomb.at.GetExactDist2d(at) < PP_BLAST_RADIUS + STAND_BLAST_CLEAR; });
}

bool LineClear(PpState const& st, Position const& him, float reach, float bearing, float ahead = 0.0f)
{
    return !StandFouled(st, AtAngle(him, reach, bearing), STAND_PUDDLE_CLEAR + ahead) &&
           std::any_of(std::begin(LINE_TURNS), std::end(LINE_TURNS),
                       [&](float turn)
                       {
                           Position const at = AtAngle(him, reach, bearing + PI_F + turn);
                           return !StandFouled(st, at, MELEE_PUDDLE_CLEAR + ahead);
                       });
}

bool AnyLineClear(PpState const& st, Position const& him, float reach, float ahead)
{
    for (uint8 step = 0; step < TANK_STEPS * 2; ++step)
        if (LineClear(st, him, reach, step * TANK_STEP, ahead))
            return true;

    return false;
}

Position HolderAt(PpState const& st, Creature* boss)
{
    Unit* victim = boss->GetVictim();
    return victim ? victim->GetPosition() : st.tankStand;
}

Position HoldIdeal(PpState const& st)
{
    Puddle const* reserve = PuddleOf(st, st.reserve.Get());
    if (!reserve)
        return ICC_PP_OOZE_SPAWN;

    Position const at = AtAngle(reserve->at, reserve->radius + HOLD_GAP, AngleTo(reserve->at, ICC_PP_OOZE_SPAWN));
    float const off = std::min(HOLD_NEAR, at.GetExactDist2d(ICC_PP_OOZE_SPAWN));
    return AtAngle(ICC_PP_OOZE_SPAWN, off, AngleTo(ICC_PP_OOZE_SPAWN, at));
}

bool HoldFouled(PpState const& st, Position const& at, float reach, float extra)
{
    PpFloor const floor = PpFloorAt(st, at);
    if (!OnPpFloor(at) || floor == PpFloor::Closing || (extra > 0.0f && floor == PpFloor::Shut) ||
        InPuddle(st, at, HOLD_GAP_MIN + extra))
        return true;

    if (std::any_of(st.bombs.begin(), st.bombs.end(),
                    [&](Bomb const& bomb) { return bomb.at.GetExactDist2d(at) < HOLD_BOMB_CLEAR + extra; }))
        return true;

    return !AnyLineClear(st, at, reach, 0.0f);
}

bool PickHold(PpState const& st, Position const& ideal, float reach, Position& out)
{
    for (float radius = 0.0f; radius <= HOLD_RING_MAX; radius += HOLD_RING_STEP)
    {
        bool found = false;
        float best = 0.0f;
        uint8 const bearings = radius > 0.0f ? HOLD_BEARINGS : 1;
        for (uint8 step = 0; step < bearings; ++step)
        {
            Position const at = AtAngle(ideal, radius, step * 2.0f * PI_F / HOLD_BEARINGS);
            if (HoldFouled(st, at, reach, HOLD_PICK_MARGIN))
                continue;

            float const toSpawn = at.GetExactDist2d(ICC_PP_OOZE_SPAWN);
            if (!found || toSpawn < best)
            {
                out = at;
                best = toSpawn;
                found = true;
            }
        }

        if (found)
            return true;
    }

    return false;
}

void AimTankStand(PpState& st, Position const& him, Position const& holder, float reach)
{
    float const base = holder.GetExactDist2d(him) >= 0.5f ? AngleTo(him, holder) : AngleTo(him, ICC_PP_CENTER);
    for (bool const line : {true, false})
        for (uint8 step = 0; step <= TANK_STEPS; ++step)
            for (float const sign : {1.0f, -1.0f})
            {
                if ((step == 0 || step == TANK_STEPS) && sign < 0.0f)
                    continue;

                float const bearing = base + sign * step * TANK_STEP;
                Position const at = AtAngle(him, reach, bearing);
                if (line ? LineClear(st, him, reach, bearing) : !StandFouled(st, at, STAND_PUDDLE_CLEAR))
                {
                    st.tankStand = at;
                    return;
                }
            }

    st.tankStand = AtAngle(him, reach, base);
}

void UpdateHold(PpState& st, Creature* boss)
{
    float const reach = MeleeRange(boss) - DRAG_SHORT;
    bool const held = st.spot.Get() == PP_SPOT_HOLD;
    Position const ideal = held && !st.passive ? st.spotPos : HoldIdeal(st);
    bool const fouled = held && HoldFouled(st, st.spotPos, reach, 0.0f);
    float const off = held ? st.spotPos.GetExactDist2d(ideal) : 0.0f;
    if (!held || fouled || off > HOLD_SLACK)
    {
        Position next;
        if (!PickHold(st, ideal, reach, next))
            next = held ? st.spotPos : ideal;

        if (!held || fouled || off - next.GetExactDist2d(ideal) > HOLD_SLACK)
        {
            st.spotPos = next;
            st.holdArrived = false;
        }
    }

    st.spot = PP_SPOT_HOLD;
    st.hold = st.spotPos;
    if (st.passive)
    {
        st.holdArrived = false;
        return;
    }

    Position const him = boss->GetPosition();
    Position const holder = HolderAt(st, boss);
    float const distance = him.GetExactDist2d(st.spotPos);
    st.holdArrived = distance <= (st.holdArrived || !boss->isMoving() ? HOLD_LEFT : HOLD_ARRIVED);
    if (!st.holdArrived)
    {
        st.tankStand = TankStandFor(st.spotPos, him, boss);
        if (StandFouled(st, st.tankStand, STAND_PUDDLE_CLEAR))
            AimTankStand(st, st.spotPos, holder, reach);

        return;
    }

    if (std::fabs(st.tankStand.GetExactDist2d(him) - reach) > TANK_DRIFT ||
        !LineClear(st, him, reach, AngleTo(him, st.tankStand)))
        AimTankStand(st, him, holder, reach);
}

bool MeleeRole(Player* bot, Creature* boss)
{
    return !PlayerbotAI::IsHeal(bot) && !PlayerbotAI::IsRanged(bot) && boss->GetVictim() != bot &&
           (IsTankPlayer(bot) || IsRaidDpsBot(bot));
}

bool MeleeWait(PpState const& st, Player* bot, Position& spot)
{
    float const clear = PUDDLE_GROWTH + MELEE_PUDDLE_CLEAR;
    if (!st.heroic)
    {
        if (NoAdd(st) || AtPpTable(st) || InPuddle(st, st.spotPos, clear))
            return false;

        spot = st.spotPos;
        return true;
    }

    uint32 const crossedMs = st.phase == 3 ? st.phase3Ms : st.phase2Ms;
    bool const summoning = crossedMs && getMSTimeDiff(crossedMs, getMSTime()) < ADDS_APPEAR_MS;
    if (AtPpTable(st) || (st.phase == 3 && NoAdd(st) && !summoning))
        return false;

    Position const here(bot->GetPositionX(), bot->GetPositionY(), ICC_PP_CENTER.GetPositionZ());
    if (!NoAdd(st))
    {
        spot = here;
        return true;
    }

    for (Position const& place : {ICC_PP_OOZE_SPAWN, st.spotPos})
        if (!InPuddle(st, place, clear))
        {
            spot = here.GetExactDist2d(place) <= MELEE_WAIT_NEAR && !InPuddle(st, here, clear) ? here : place;
            return true;
        }

    return false;
}

bool MeleeSpot(PpState const& st, Player* bot, Creature* boss, Stand const& stand, Position& spot)
{
    Position const him = boss->GetPosition();
    Position const here(bot->GetPositionX(), bot->GetPositionY(), ICC_PP_CENTER.GetPositionZ());
    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    Position const holderAt = HolderAt(st, boss);
    float const back = holderAt.GetExactDist2d(him) >= 0.5f ? AngleTo(holderAt, him) : AngleTo(him, ICC_PP_CENTER);
    bool const shared = st.phase == 3 && holder && !IsTankPlayer(holder);
    float const pickReach = MeleeRange(boss) - DRAG_SHORT;
    auto const fits = [&](Position const& at, float reach, float arc, float clear)
    {
        float const off = at.GetExactDist2d(him);
        bool const behind = shared || off < MELEE_ON_HIM ||
                            std::fabs(std::remainder(AngleTo(him, at) - back, 2.0f * PI_F)) <= arc;
        return off <= reach && behind && !StandFouled(st, at, clear);
    };

    bool const walks = bot->isMoving();
    if (fits(here, walks ? pickReach : pickReach + MELEE_KEEP, walks ? MELEE_ARC : MELEE_KEEP_ARC, MELEE_PUDDLE_CLEAR))
    {
        spot = here;
        return true;
    }

    if (stand.held && stand.id == STAND_MELEE &&
        fits(stand.spot, pickReach + MELEE_KEEP, MELEE_KEEP_ARC, MELEE_PUDDLE_CLEAR))
    {
        spot = stand.spot;
        return true;
    }

    float const off = here.GetExactDist2d(him);
    float const own = off >= MELEE_ON_HIM ? AngleTo(him, here) : back;
    for (float const clear : {MELEE_PUDDLE_CLEAR + MELEE_PICK_AHEAD, MELEE_PUDDLE_CLEAR})
        for (float const arc : {MELEE_ARC, PI_F / 2.0f})
        {
            bool found = false;
            float best = 0.0f;
            auto const consider = [&](float bearing, float radius)
            {
                Position const at = AtAngle(him, radius, bearing);
                if (!fits(at, pickReach + 0.01f, arc + 0.01f, clear))
                    return;

                float const walk = here.GetExactDist2d(at) + (PpWalkBlocked(st, here, at) ? PLACE_DETOUR : 0.0f);
                if (!found || walk < best)
                {
                    spot = at;
                    best = walk;
                    found = true;
                }
            };
            auto const ring = [&](float radius)
            {
                consider(back + arc, radius);
                consider(back - arc, radius);
                for (uint8 step = 0; step < MELEE_BEARINGS; ++step)
                    consider(own + step * 2.0f * PI_F / MELEE_BEARINGS, radius);
            };

            ring(pickReach);
            ring(std::clamp(off, MELEE_ON_HIM, pickReach));
            for (float const radius : MELEE_NEAR_RINGS)
                ring(radius);

            if (found)
                return true;
        }

    return false;
}

bool MeleeHold(PpState const& st, Player* bot, Creature* boss, Unit* target, Stand const& stand, Position& spot)
{
    if (!MeleeRole(bot, boss) || (target && target != boss))
        return false;

    bool const returning = st.heroic && st.phase == 2 && st.resumedMs && !st.backInMeleeMs;
    if (st.passive || returning)
        return MeleeWait(st, bot, spot);

    return !IsTankPlayer(bot) && MeleeSpot(st, bot, boss, stand, spot);
}

bool RoundHold(PpState const& st, Player* bot, Creature* boss, Unit* target, Stand const& stand, Position& spot)
{
    if (!target || st.puddles.empty() || !MeleeRole(bot, boss))
        return false;

    float const clear = PUDDLE_GROWTH + ROUND_PUDDLE_CLEAR;
    float const reach = std::max(1.0f, bot->GetMeleeRange(target) - ROUND_REACH_INSIDE);
    Position const here(bot->GetPositionX(), bot->GetPositionY(), ICC_PP_CENTER.GetPositionZ());
    Position const at = target->GetPosition();
    if (!InPuddle(st, at, clear + reach) && !PpWalkBlocked(st, here, at))
        return false;

    float const inward = OnPpFloor(at) ? 0.0f : at.GetExactDist2d(ICC_PP_CENTER);
    auto const fits = [&](Position const& from)
    {
        return from.GetExactDist2d(at) <= reach &&
               (OnPpFloor(from) || from.GetExactDist2d(ICC_PP_CENTER) <= inward) && !InPuddle(st, from, clear);
    };

    for (Position const& kept : {stand.held && stand.id == STAND_ROUND ? stand.spot : here, here})
        if (fits(kept))
        {
            spot = kept;
            return true;
        }

    bool found = false;
    float best = 0.0f;
    for (uint8 step = 0; step < ROUND_BEARINGS; ++step)
    {
        Position const from = AtAngle(at, reach - 0.1f, step * 2.0f * PI_F / ROUND_BEARINGS);
        if (!fits(from))
            continue;

        float const walk = here.GetExactDist2d(from) + (PpWalkBlocked(st, here, from) ? PLACE_DETOUR : 0.0f);
        if (!found || walk < best)
        {
            spot = from;
            best = walk;
            found = true;
        }
    }

    for (Puddle const& puddle : st.puddles)
    {
        if (found || puddle.at.GetExactDist2d(at) >= puddle.radius + clear + reach)
            continue;

        for (uint8 step = 0; step < ROUND_BEARINGS; ++step)
        {
            Position const edge = AtAngle(puddle.at, puddle.radius + clear + 0.1f,
                                          AngleTo(puddle.at, at) + step * 2.0f * PI_F / ROUND_BEARINGS);
            float const off = edge.GetExactDist2d(at);
            if (OnPpFloor(edge) && !InPuddle(st, edge, clear) && (!found || off < best))
            {
                spot = edge;
                best = off;
                found = true;
            }
        }
    }

    return found;
}

Position StaySpot(Player* bot, Creature* boss)
{
    Position const here = bot->GetPosition();
    Unit* victim = PlayerbotAI::IsHeal(bot) ? boss->GetVictim() : nullptr;
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    if (!holder || holder == bot)
        return here;

    float const reach = sPlayerbotAIConfig.HealDistance - STAY_HEAL_MARGIN;
    float const distance = holder->GetExactDist2d(here);
    if (distance <= reach)
        return here;

    float const scale = reach / distance;
    return Position(holder->GetPositionX() + (here.GetPositionX() - holder->GetPositionX()) * scale,
                    holder->GetPositionY() + (here.GetPositionY() - holder->GetPositionY()) * scale,
                    ICC_PP_CENTER.GetPositionZ());
}

bool ReachSpot(PpState const& st, Player* bot, Creature* boss, Stand const& stand, Position& spot)
{
    if (st.phase != 3 || st.passive || !IsTankPlayer(bot))
        return false;

    bool const reaching = stand.held && stand.id == STAND_REACH;
    PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
    if (!botAI || bot->GetExactDist2d(boss) <= (reaching ? REACH_BACK : REACH_LEAVE))
        return false;

    std::vector<Hazard> const& hazards = HazardsFor(botAI, st);
    bool found = false;
    float best = 0.0f;
    for (uint8 step = 0; step < REACH_BEARINGS; ++step)
    {
        Position const at = RingPoint(boss->GetPosition(), REACH_RADIUS, step * 360.0f / REACH_BEARINGS);
        if (!OnPpFloor(at) || Covered(hazards, at, DODGE_MARGIN))
            continue;

        float const distance = bot->GetExactDist2d(at);
        if (!found || distance < best)
        {
            spot = at;
            best = distance;
            found = true;
        }
    }

    return found;
}

struct PlaceAim
{
    Position at;
    float reach = 0.0f;
    float inside = PLACE_REACH_SLACK;
    float floor = 0.0f;
    bool settled = true;
    bool home = false;
    bool spaced = true;
};

bool Places(PpState const& st, Player* bot)
{
    return !IsTankPlayer(bot) && (PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsRanged(bot)) &&
           !IsVictimOf(st.oozes, bot->GetGUID());
}

bool AtHome(PpState const& st, Player* bot)
{
    return InHeroicTransition(st) && !(AtPpTable(st) && (NoAdd(st) || PlayerbotAI::IsHeal(bot)));
}

PlaceAim AimOf(PpState const& st, Player* bot, Creature* boss)
{
    PlaceAim aim;
    if (AtHome(st, bot))
    {
        aim.at = ICC_PP_HOME;
        aim.reach = HOME_KEEP;
        aim.inside = HOME_KEEP - HOME_PICK;
        aim.home = true;
        return aim;
    }

    bool const heals = PlayerbotAI::IsHeal(bot);
    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    bool const dragged = !st.passive && holder && IsDutyBot(holder) && IsTankPlayer(holder);
    if (st.passive)
        aim.at = AtPpTable(st) ? ICC_PP_TABLE : st.spotPos;
    else
        aim.at = dragged && boss->isMoving() ? st.spotPos : boss->GetPosition();

    aim.settled = st.passive ? AtPpTable(st) && (heals || NoAdd(st)) : !boss->isMoving();
    if (heals)
    {
        aim.reach = sPlayerbotAIConfig.HealDistance - STAY_HEAL_MARGIN;
        if (!st.passive && holder && holder != bot)
        {
            aim.settled = !holder->isMoving();
            aim.at = dragged && !aim.settled ? st.tankStand : holder->GetPosition();
        }

        return aim;
    }

    bool const gas = bot->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_GAS_VARIABLE, bot));
    Creature* ooze = gas ? nullptr : KillPick(bot, st.oozes);
    bool const hunter = bot->getClass() == CLASS_HUNTER;
    aim.reach = hunter ? HUNTER_BOSS_REACH : BOSS_REACH;
    if (hunter)
        aim.floor = ooze ? HUNTER_ADD_FLOOR : MeleeRange(boss) + HUNTER_DEAD_ZONE;

    if (ooze)
    {
        aim.at = ooze->GetPosition();
        aim.reach = PpRangedReach(bot);
        aim.settled = !ooze->isMoving();
    }

    return aim;
}

bool CarrierNear(PpState const& st, Player* bot, Position const& at)
{
    return std::any_of(st.carriers.begin(), st.carriers.end(),
                       [&](ObjectGuid guid)
                       {
                           Player* carrier = guid != bot->GetGUID() ? MemberOf(bot, guid) : nullptr;
                           return carrier && carrier->GetExactDist2d(at) < PLACE_CARRIER_NEAR;
                       });
}

char const* PlaceBroken(PpState const& st, Player* bot, Position const& at, PlaceAim const& aim, uint32 now,
                        bool picking)
{
    if (!OnPpFloor(at, picking ? PLACE_ROOM_SLACK : 0.0f))
        return "room";

    if (PpFloorAt(st, at) == PpFloor::Closing)
        return "closing";

    if (aim.settled || picking)
    {
        float const distance = aim.at.GetExactDist2d(at);
        float const floor = aim.floor > 0.0f && picking ? aim.floor + PLACE_FLOOR_SLACK : aim.floor;
        if (distance > aim.reach - (picking ? aim.inside : 0.0f) || distance < floor)
            return aim.home ? "home" : "reach";
    }

    float const margin = picking ? PLACE_PICK_MARGIN : PLACE_KEEP_MARGIN;
    for (Puddle const& puddle : st.puddles)
    {
        float const ahead =
            !picking ? 0.0f : (puddle.guid == st.reserve.Get() ? PLACE_RESERVE_AHEAD : PLACE_PUDDLE_AHEAD);
        if (puddle.at.GetExactDist2d(at) < puddle.radius + PUDDLE_GROWTH + ahead + margin)
            return "puddle";
    }

    for (Bomb const& bomb : st.bombs)
    {
        float const distance = bomb.at.GetExactDist2d(at);
        if (distance < PP_GAS_RADIUS + margin)
            return "gas";

        if ((picking || bomb.ageMs >= BLAST_ARMED_MS) && distance < PP_BLAST_RADIUS + margin)
            return "blast";
    }

    for (Goo const& goo : st.goo)
        if (static_cast<int32>(goo.landsMs - now) > 0 && goo.at.GetExactDist2d(at) < PP_GOO_RADIUS + margin)
            return "goo";

    if (picking ? !aim.spaced : !CarrierNear(st, bot, at))
        return nullptr;

    float const spread = PLACE_SPREAD + (picking ? PLACE_SPREAD_SLACK : -PLACE_SPREAD_SLACK);
    ObjectGuid const guid = bot->GetGUID();
    for (Spacer const& other : st.spacers)
        if (other.guid != guid && (picking || !other.place || other.guid < guid) &&
            other.at.GetExactDist2d(at) < spread)
            return "spread";

    return nullptr;
}

bool PickPlace(PpState const& st, Player* bot, PlaceAim const& aim, uint32 now, Position& out)
{
    Position const here(bot->GetPositionX(), bot->GetPositionY(), ICC_PP_CENTER.GetPositionZ());
    bool const shut = IsPpShutIn(st, here);
    Position across;
    float acrossRing = -1.0f;
    float acrossBest = 0.0f;
    float detour = 0.0f;
    for (float radius = 0.0f; radius <= PLACE_RING_MAX; radius += PLACE_RING_STEP)
    {
        if (detour > 0.0f && radius > detour)
            return true;

        bool found = false;
        float best = 0.0f;
        Position round;
        bool roundFound = false;
        float roundBest = 0.0f;
        uint8 const bearings = radius > 0.0f ? PLACE_BEARINGS : 1;
        for (uint8 step = 0; step < bearings; ++step)
        {
            Position const at = AtAngle(here, radius, step * 2.0f * PI_F / PLACE_BEARINGS);
            if (PlaceBroken(st, bot, at, aim, now, true))
                continue;

            float const toAim = aim.at.GetExactDist2d(at);
            if (shut != (PpFloorAt(st, at) == PpFloor::Shut))
            {
                if (shut && (acrossRing < 0.0f || (radius == acrossRing && toAim < acrossBest)))
                {
                    across = at;
                    acrossRing = radius;
                    acrossBest = toAim;
                }
            }
            else if (PpWalkBlocked(st, here, at))
            {
                if (!roundFound || toAim < roundBest)
                {
                    round = at;
                    roundBest = toAim;
                    roundFound = true;
                }
            }
            else if (!found || toAim < best)
            {
                out = at;
                best = toAim;
                found = true;
            }
        }

        if (found)
            return true;

        if (roundFound && detour <= 0.0f)
        {
            out = round;
            detour = radius + PLACE_DETOUR;
        }
    }

    if (detour <= 0.0f && acrossRing >= 0.0f)
    {
        out = across;
        return true;
    }

    return detour > 0.0f;
}

void TakePlace(PpState& st, ObjectGuid guid, Position const& at)
{
    if (!st.heroic)
        return;

    for (Spacer& spacer : st.spacers)
        if (spacer.guid == guid)
        {
            spacer = {guid, at, true};
            return;
        }

    st.spacers.push_back({guid, at, true});
}

void PlaceStand(PpState& st, Player* bot, Creature* boss, Stand& stand, Position& spot)
{
    uint32 const now = getMSTime();
    PlaceAim const aim = AimOf(st, bot, boss);
    Position const here(bot->GetPositionX(), bot->GetPositionY(), ICC_PP_CENTER.GetPositionZ());
    bool const had = stand.held && stand.id == STAND_PLACE;
    if (!had)
        stand.placeTriedMs = 0;

    stand.walks = had && stand.walks && !stand.parked && !bot->IsOnParabolicSpline();
    spot = stand.walks ? stand.spot : here;
    if (!stand.walks && bot->isMoving())
        return;

    char const* broken = PlaceBroken(st, bot, spot, aim, now, false);
    if (!broken || (stand.placeTriedMs && getMSTimeDiff(stand.placeTriedMs, now) < PLACE_RETRY_MS))
        return;

    Position picked;
    PlaceAim wider = aim;
    bool found = PickPlace(st, bot, wider, now, picked);
    if (!found && aim.home)
    {
        wider.inside = HOME_FULL_INSIDE;
        found = PickPlace(st, bot, wider, now, picked);
    }

    if (!found)
    {
        wider.spaced = false;
        found = PickPlace(st, bot, wider, now, picked);
    }

    if (!found || picked.GetExactDist2d(here) < PLACE_RING_STEP)
    {
        stand.walks = false;
        spot = here;
        stand.placeTriedMs = now;
        return;
    }

    stand.placeTriedMs = wider.spaced ? 0 : now;
    stand.walks = true;
    ++stand.placePicks;
    NoteDerived(bot, "pp.place",
                std::string(broken) + " " + std::to_string(std::lround(bot->GetExactDist2d(picked))) + " #" +
                    std::to_string(stand.placePicks));
    TakePlace(st, bot->GetGUID(), picked);
    spot = picked;
}

uint8 WidestSpot(PpState const& st, uint8 from)
{
    uint8 best = 0;
    float bestClearance = 0.0f;
    for (uint8 candidate = 1; candidate <= PP_SPOT_TABLE; ++candidate)
    {
        float const clearance = SpotClearance(st, SpotPos(candidate));
        if (!best || clearance > bestClearance)
        {
            best = candidate;
            bestClearance = clearance;
        }
    }

    return from && bestClearance < SpotClearance(st, SpotPos(from)) + SPOT_SWITCH_MARGIN ? from : best;
}

uint8 NearestSpot(PpState const& st, Position const& from, float extra, bool clearerOnTie)
{
    uint8 best = 0;
    float bestDist = 0.0f;
    for (uint8 candidate = 1; candidate <= PP_SPOT_TABLE; ++candidate)
    {
        Position const at = SpotPos(candidate);
        if (SpotFouled(st, at, extra))
            continue;

        float const dist = at.GetExactDist2d(from);
        if (!best || dist < bestDist)
        {
            best = candidate;
            bestDist = dist;
        }
    }

    if (!best || !clearerOnTie)
        return best;

    uint8 pick = best;
    float pickClear = SpotClearance(st, SpotPos(best));
    for (uint8 candidate = 1; candidate <= PP_SPOT_TABLE; ++candidate)
    {
        Position const at = SpotPos(candidate);
        if (candidate == best || at.GetExactDist2d(from) > bestDist + SPOT_TIE || SpotFouled(st, at, extra))
            continue;

        float const clear = SpotClearance(st, at);
        if (clear > pickClear)
        {
            pick = candidate;
            pickClear = clear;
        }
    }

    return pick;
}

bool SpotForced(PpState const& st, uint8 id, Position const& at, float reach)
{
    if (InPuddle(st, at, HOLD_GAP_MIN + SPOT_LEAVE_AHEAD) ||
        std::any_of(st.bombs.begin(), st.bombs.end(),
                    [&at](Bomb const& bomb) { return bomb.at.GetExactDist2d(at) < SPOT_BOMB_CLEAR; }))
        return true;

    if (id != PP_SPOT_TABLE)
        return !AnyLineClear(st, at, reach, SPOT_LEAVE_AHEAD);

    float const back = AngleTo(ICC_PP_DRINK_STAND, at);
    return InPuddle(st, ICC_PP_DRINK_STAND, PUDDLE_GROWTH + STAND_PUDDLE_CLEAR + SPOT_LEAVE_AHEAD) ||
           std::all_of(std::begin(LINE_TURNS), std::end(LINE_TURNS),
                       [&](float turn)
                       {
                           return InPuddle(st, AtAngle(at, reach, back + turn),
                                           PUDDLE_GROWTH + MELEE_PUDDLE_CLEAR + SPOT_LEAVE_AHEAD);
                       });
}

void UpdateTableSpot(PpState& st, Creature* boss)
{
    float const reach = MeleeRange(boss) - DRAG_SHORT;
    Position const him = boss->GetPosition();
    uint8 const id = st.spot.Get() <= PP_SPOT_TABLE ? st.spot.Get() : 0;
    uint8 next = id && !st.passive ? id : PP_SPOT_TABLE;
    Position const kept = SpotPos(next);
    bool const there = !st.passive && him.GetExactDist2d(kept) <= HOLD_LEFT;
    if (SpotForced(st, next, there ? him : kept, reach))
    {
        next = NearestSpot(st, kept, SPOT_PICK_MARGIN, true);
        if (!next)
            next = WidestSpot(st, id);
    }

    Position const spot = SpotPos(next);
    if (next == PP_SPOT_TABLE)
        st.tankStand = ICC_PP_DRINK_STAND;
    else if (next != id || (!st.passive && boss->GetExactDist2d(spot) > SPOT_LEFT))
        st.tankStand = TankStandFor(spot, him, boss);
    else if (there && StandFouled(st, st.tankStand, STAND_PUDDLE_CLEAR))
        AimTankStand(st, him, HolderAt(st, boss), reach);

    st.spotPos = spot;
    st.spot = next;
}

void SettleStand(Stand& stand, Player* bot, uint8 id, Position const& spot)
{
    if (!id)
    {
        stand.held = false;
        return;
    }

    if (!stand.held || stand.id != id || stand.spot.GetExactDist2d(spot) > 0.5f)
    {
        stand.id = id;
        stand.spot = spot;
        stand.held = true;
        stand.parked = false;
    }

    bool const tight = id == STAND_OPENING || id == STAND_WALL;
    float const park = tight ? WALL_PARK : PP_STAND_PARK;
    float const unpark = tight ? WALL_UNPARK : PP_STAND_UNPARK;
    stand.parked = bot->GetExactDist2d(stand.spot) <= (stand.parked ? unpark : park);
}
}

void UpdateSpot(PpState& st, Creature* boss, uint32 now)
{
    st.wallLeft = st.wallLeft || st.phase > 1 || !st.puddles.empty() || getMSTimeDiff(st.engageMs, now) >= WALL_MAX_MS;
    st.wall = !st.wallLeft;
    if (st.wall.Get())
    {
        st.spot = PP_SPOT_WALL;
        st.spotPos = ICC_PP_WALL_STACK;
        st.tankStand = ICC_PP_WALL_STACK;
    }
    else if (AtPpTable(st))
        UpdateTableSpot(st, boss);
    else
        UpdateHold(st, boss);
}

void UpdateSpacers(PpState& st, std::vector<Player*> const& members)
{
    st.spacers.clear();
    if (!st.heroic)
        return;

    for (Player* member : members)
    {
        auto const held = st.stands.find(member->GetGUID());
        if (held != st.stands.end() && held->second.held && held->second.id == STAND_PLACE)
            st.spacers.push_back({member->GetGUID(), held->second.spot, true});
        else if (!member->isMoving())
            st.spacers.push_back({member->GetGUID(), member->GetPosition(), false});
    }
}

void UpdateStand(PpState& st, Player* bot, Creature* boss)
{
    Stand& stand = st.stands[bot->GetGUID()];
    uint8 id = 0;
    Position spot;
    bool const stacks = StackDuty(st, bot);
    if (stand.stacked && !stacks && bot->isMoving() && !bot->IsOnParabolicSpline())
        bot->StopMoving();

    stand.stacked = stacks;
    bool const free = bot->IsAlive() && IsDutyBot(bot) && !RiddenAbomination(bot) && !KiteCloud(st, bot) && !stacks &&
                      (!IsCarrier(st, bot) || IsTankHolder(bot, st)) && bot->GetGUID() != st.driver.Get() &&
                      !ReceiveFrom(st, bot, boss);
    if (free)
    {
        PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
        Unit* target = botAI ? GetPpTarget(botAI) : nullptr;
        bool const waiting = st.waiter.Get() == bot->GetGUID();
        if (st.wall.Get())
        {
            id = STAND_WALL;
            spot = ICC_PP_WALL_STACK;
        }
        else if (waiting || IsTankHolder(bot, st))
        {
            if (waiting || !st.passive)
            {
                id = STAND_TANK;
                spot = st.tankStand;
            }
        }
        else if (ReachSpot(st, bot, boss, stand, spot))
            id = STAND_REACH;
        else if (Places(st, bot))
        {
            id = STAND_PLACE;
            PlaceStand(st, bot, boss, stand, spot);
        }
        else if (IsStaying(st, bot))
        {
            id = STAND_STAY;
            spot = StaySpot(bot, boss);
        }
        else if (MeleeHold(st, bot, boss, target, stand, spot))
            id = STAND_MELEE;
        else if (RoundHold(st, bot, boss, target, stand, spot))
            id = STAND_ROUND;
    }

    SettleStand(stand, bot, id, spot);
    if (RaidObs::Active())
        NoteDerived(bot, "pp.stand", StandName(stand));
}

Stand const* HeldStand(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    if (!st)
        return nullptr;

    auto const itr = st->stands.find(botAI->GetBot()->GetGUID());
    return itr != st->stands.end() && itr->second.held ? &itr->second : nullptr;
}

bool IsPpHoldingStand(PlayerbotAI* botAI) { return HeldStand(botAI) != nullptr; }

bool IsPpReachingTank(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && stand->id == STAND_REACH && !stand->parked;
}

bool IsPpDealerStride(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && IsRaidDpsBot(botAI->GetBot()) &&
           (stand->id == STAND_MELEE || stand->id == STAND_ROUND || stand->id == STAND_PLACE);
}

bool GetPpStandWalk(PlayerbotAI* botAI, Position& spot)
{
    PpState const* st = LiveState(botAI);
    Stand const* stand = st ? HeldStand(botAI) : nullptr;
    if (!stand || stand->parked)
        return false;

    if (stand->id != STAND_TANK && Covered(HazardsFor(botAI, *st), stand->spot, DODGE_TRIGGER))
        return false;

    spot = stand->spot;
    return true;
}

bool IsPpDragBackwards(PlayerbotAI* botAI, Position const& spot)
{
    Creature* boss = nullptr;
    PpState const* st = LiveState(botAI, &boss);
    Stand const* stand = st ? HeldStand(botAI) : nullptr;
    Player* bot = botAI->GetBot();
    if (!stand || stand->id != STAND_TANK || st->phase != 3 || boss->GetVictim() != bot)
        return false;

    float const turn = std::remainder(bot->GetAngle(&spot) - bot->GetAngle(boss), 2.0f * PI_F);
    return std::fabs(turn) > PI_F / 2.0f;
}

bool IsPpMovementOwned(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return st && (HeldStand(botAI) || KiteCloud(*st, bot) || StackDuty(*st, bot) || IsPpPlagueCarrier(botAI) ||
                  IsPpPlagueReceiving(botAI) || RiddenAbomination(bot) || bot->GetGUID() == st->driver.Get());
}

bool HasPpCircle(Player* bot) { return bot->GetGameObject(SPELL_PP_DEMONIC_CIRCLE) != nullptr; }

namespace
{
bool OnLabFloor(Player* player)
{
    return player->GetExactDist2d(ICC_PP_CENTER) <= LAB_RADIUS ||
           player->GetExactDist2d(ICC_PP_WALL_STACK) <= LAB_WALL_RADIUS;
}
}

bool InPpLab(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->GetMapId() == ICC_MAP_ID && OnLabFloor(bot);
}

bool PpLeaderInLab(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Player* leader = botAI->GetGroupLeader();
    return leader && IccSameInstance(bot, leader) && OnLabFloor(leader);
}

bool GetPpCirclePrepull(PlayerbotAI* botAI, Position& spot)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_WARLOCK || !IsDutyBot(bot) || !bot->IsAlive() || bot->IsInCombat() ||
        !InPpLab(botAI))
        return false;

    Creature* boss = PutricideUnit(bot);
    if (!boss || !boss->IsAlive() || boss->IsInCombat())
        return false;

    GameObject* circle = bot->GetGameObject(SPELL_PP_DEMONIC_CIRCLE);
    if (circle && circle->GetExactDist2d(ICC_PP_CIRCLE_SPOT) <= CIRCLE_SPOT_REACH)
        return false;

    uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", CIRCLE_SUMMON)->Get();
    if (!spellId || !bot->HasSpell(spellId) || bot->GetSpellHistory()->HasCooldown(spellId) ||
        (bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL) && !IsPpOpeningReady(botAI)))
        return false;

    spot = ICC_PP_CIRCLE_SPOT;
    return true;
}

bool IsPpCircleDue(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || bot->getClass() != CLASS_WARLOCK || !IsDutyBot(bot) || !bot->IsAlive())
        return false;

    Stand const* stand = HeldStand(botAI);
    if (!stand || !stand->parked || stand->id != STAND_PLACE)
        return false;

    GameObject* circle = bot->GetGameObject(SPELL_PP_DEMONIC_CIRCLE);
    bool const left = circle && st->phase == 3 && st->spot.Get() == PP_SPOT_TABLE &&
                      circle->GetExactDist2d(stand->spot) > CIRCLE_TABLE_REACH;
    return (!circle || left) && botAI->CanCastSpell(CIRCLE_SUMMON, bot);
}

namespace
{
float OpeningClearance(Creature* boss, Player* bot)
{
    float clearance = boss->GetAggroRange(bot) + boss->m_CombatDistance + OPENING_MARGIN;
    for (Unit* minion : bot->m_Controlled)
    {
        if (!minion || !minion->IsAlive() || !minion->IsCreature() || minion->IsTotem() ||
            minion->GetCreatureType() == CREATURE_TYPE_NON_COMBAT_PET)
            continue;

        clearance = std::max(clearance, boss->GetAggroRange(minion) + boss->m_CombatDistance +
                                            minion->GetCombatReach() + PET_FOLLOW_DIST + OPENING_PET_MARGIN);
    }

    return clearance;
}

bool PathClear(Creature* boss, Position const& from, Position const& to, float clearance)
{
    float const dx = to.GetPositionX() - from.GetPositionX();
    float const dy = to.GetPositionY() - from.GetPositionY();
    float const lengthSq = dx * dx + dy * dy;
    float const along =
        lengthSq > 0.0f ? std::clamp(((boss->GetPositionX() - from.GetPositionX()) * dx +
                                      (boss->GetPositionY() - from.GetPositionY()) * dy) / lengthSq,
                                     0.0f, 1.0f)
                        : 0.0f;
    Position const nearest(from.GetPositionX() + dx * along, from.GetPositionY() + dy * along, from.GetPositionZ());
    return boss->GetExactDist2d(nearest) >= clearance;
}

Stand const* OpeningHeld(PlayerbotAI* botAI)
{
    PpOpening const* op = OpeningState(botAI);
    if (!op)
        return nullptr;

    auto const itr = op->stands.find(botAI->GetBot()->GetGUID());
    return itr != op->stands.end() && itr->second.held ? &itr->second : nullptr;
}
}

void UpdateOpeningStand(PpOpening& op, PlayerbotAI* botAI, Creature* boss)
{
    Player* bot = botAI->GetBot();
    bool const pulls =
        IsTankPlayer(bot) && botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get() == boss;
    bool const wanted = op.ready && IsDutyBot(bot) && !pulls && PpLeaderInLab(botAI) &&
                        PathClear(boss, bot->GetPosition(), ICC_PP_WALL_STACK, OpeningClearance(boss, bot));
    SettleStand(op.stands[bot->GetGUID()], bot, wanted ? STAND_OPENING : 0, ICC_PP_WALL_STACK);
}

bool IsPpOpeningHeld(PlayerbotAI* botAI) { return OpeningHeld(botAI) != nullptr; }

bool IsPpOpeningReady(PlayerbotAI* botAI)
{
    PpOpening const* op = OpeningState(botAI);
    return op && op->ready;
}

bool GetPpOpeningWalk(PlayerbotAI* botAI, Position& spot)
{
    Stand const* stand = OpeningHeld(botAI);
    if (!stand || stand->parked)
        return false;

    spot = stand->spot;
    return true;
}
}
