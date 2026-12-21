/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideStands.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <string>
#include <tuple>
#include <unordered_set>
#include <utility>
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
#include "PutricideStack.h"
#include "PutricideTargets.h"
#include "RaidCombatHelpers.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccPutricide
{
namespace
{
constexpr float GROUP_ANCHOR = 6.0f;
constexpr float GROUP_NEAR = 3.0f;
constexpr float GROUP_FAR = 12.0f;
constexpr float GROUP_SPACING = 4.5f;
constexpr float PACK_ANCHOR = 14.0f;
constexpr float PACK_NEAR = 10.0f;
constexpr float PACK_FAR = 17.0f;
constexpr float PACK_SPACING = 2.5f;
constexpr uint8 GROUP_SLOTS = 19;
constexpr uint8 GROUP_BEARINGS = 16;
constexpr uint8 GROUP_SLACK = 2;
constexpr float GROUP_PUDDLE_AHEAD = 2.0f;
constexpr float BACK_RADIUS = 18.0f;
constexpr uint8 BACK_SLOTS = 7;
constexpr float BACK_STEP_DEG = 16.0f;
constexpr uint8 SLOT_COUNT = GROUP_SLOTS + BACK_SLOTS;
constexpr uint8 STAND_TANK = SLOT_COUNT + 1;
constexpr uint8 STAND_STAY = STAND_TANK + 1;
constexpr uint8 STAND_REACH = STAND_STAY + 1;
constexpr uint8 STAND_MELEE = STAND_REACH + 1;
constexpr uint8 STAND_PLACE = STAND_MELEE + 1;
constexpr uint8 STAND_OPENING = STAND_PLACE + 1;
constexpr float REACH_LEAVE = 24.0f;
constexpr float REACH_BACK = 16.0f;
constexpr float REACH_RADIUS = 13.0f;
constexpr uint8 REACH_BEARINGS = 16;

constexpr uint8 SPOT_CENTRE = 1;
constexpr uint8 RING_FIRST = 10;
constexpr float WALL_STEP_DEG = 360.0f / PP_WALL_SPOTS;
constexpr uint32 OPENING_MAX_MS = 16000;
constexpr float SPOT_BOSS_CLEAR = 9.0f;
constexpr float SPOT_PUDDLE_MARGIN = 2.0f;
constexpr float SPOT_EATEN_CLEAR = 5.0f;
constexpr float SPOT_BOMB_CLEAR = 9.0f;
constexpr float SPOT_PICK_MARGIN = 1.0f;
constexpr float SPOT_SWITCH_MARGIN = 2.0f;
constexpr float SPOT_TIE = 0.5f;
constexpr float DRAG_SHORT = 1.5f;
constexpr float MEAL_EDGE = 3.0f;
constexpr float MEAL_GAP_MIN = 1.0f;
constexpr float MEAL_GAP_MAX = 6.0f;
constexpr float MEAL_ARRIVED = 1.5f;
constexpr float MEAL_LEFT = 3.0f;
constexpr float MEAL_OTHER_CLEAR = 3.0f;
constexpr uint8 MEAL_BEARINGS = 32;
constexpr float STAND_PUDDLE_CLEAR = 0.5f;
constexpr float MELEE_PUDDLE_CLEAR = 1.0f;
constexpr float MELEE_STEP = PI_F / 8.0f;
constexpr uint8 MELEE_STEPS = 4;
constexpr float MELEE_REAIM = 1.5f;
constexpr float LAB_RADIUS = 45.0f;
constexpr float CIRCLE_SPOT_REACH = 3.0f;
constexpr float CIRCLE_TABLE_REACH = 12.0f;
constexpr char const* CIRCLE_SUMMON = "demonic circle: summon";
constexpr float RING_RELEASE = 15.0f;
constexpr float RING_REHOLD = 10.0f;

constexpr float SLOT_MARGIN = 1.0f + PP_STAND_PARK;
constexpr float STAY_HEAL_MARGIN = 4.0f;

constexpr float PLACE_KEEP_MARGIN = PP_STAND_PARK;
constexpr float PLACE_PICK_MARGIN = PLACE_KEEP_MARGIN + 1.0f;
constexpr float PLACE_PUDDLE_AHEAD = 2.0f;
constexpr float PLACE_REACH_SLACK = 3.0f;
constexpr float PLACE_FLOOR_SLACK = 1.0f;
constexpr float PLACE_ROOM_SLACK = 1.0f;
constexpr float PLACE_SPREAD = PP_CARRIER_CLEAR;
constexpr float PLACE_SPREAD_SLACK = 0.5f;
constexpr float PLACE_RING_STEP = 1.5f;
constexpr float PLACE_RING_MAX = 50.0f;
constexpr uint8 PLACE_BEARINGS = 24;
constexpr uint32 PLACE_RETRY_MS = 1000;
constexpr float HUNTER_DEAD_ZONE = 5.0f;
constexpr float HUNTER_ADD_FLOOR = 8.0f;

constexpr uint8 OPENING_SPOT = PP_WALL_FIRST + 4;
constexpr float OPENING_MARGIN = 3.0f;
constexpr float OPENING_PET_MARGIN = 1.0f;
constexpr uint8 OPENING_RINGS = 6;
constexpr float OPENING_RING_STEP = 1.5f;
constexpr int32 OPENING_ARC_STEPS = 20;
constexpr float OPENING_ARC_STEP = 2.0f * PI_F / 180.0f;
constexpr float OPENING_SPACING_SLACK = 0.1f;
constexpr float OPENING_PATH_SLACK = PP_STAND_PARK;

struct Offset
{
    float along = 0.0f;
    float across = 0.0f;
};

std::array<Offset, GROUP_SLOTS> Lattice(float anchor, float nearest, float farthest, float spacing)
{
    float const rowStep = spacing * std::sqrt(3.0f) / 2.0f;
    std::vector<Offset> lattice;
    for (int32 row = -8; row <= 8; ++row)
        for (int32 col = -8; col <= 8; ++col)
        {
            Offset const at{anchor + row * rowStep, (col + (row % 2 ? 0.5f : 0.0f)) * spacing};
            float const fromSpot = std::hypot(at.along, at.across);
            if (fromSpot >= nearest && fromSpot <= farthest)
                lattice.push_back(at);
        }

    auto const key = [anchor](Offset const& at)
    {
        return std::make_tuple(std::lround(std::hypot(at.along - anchor, at.across) * 100.0f),
                               std::lround(at.across * 100.0f), std::lround(at.along * 100.0f));
    };
    std::sort(lattice.begin(), lattice.end(),
              [&key](Offset const& left, Offset const& right) { return key(left) < key(right); });

    std::array<Offset, GROUP_SLOTS> slots{};
    std::copy_n(lattice.begin(), std::min<size_t>(lattice.size(), GROUP_SLOTS), slots.begin());
    return slots;
}

std::array<Offset, GROUP_SLOTS> const& GroupOffsets(bool packed)
{
    static std::array<Offset, GROUP_SLOTS> const loose = Lattice(GROUP_ANCHOR, GROUP_NEAR, GROUP_FAR, GROUP_SPACING);
    static std::array<Offset, GROUP_SLOTS> const pack = Lattice(PACK_ANCHOR, PACK_NEAR, PACK_FAR, PACK_SPACING);
    return packed ? pack : loose;
}

float GroupBearing(uint8 group) { return (std::max<uint8>(group, 1) - 1) * 2.0f * PI_F / GROUP_BEARINGS; }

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

bool IsGroupSlot(uint8 id) { return id >= 1 && id <= GROUP_SLOTS; }

Position SlotAt(Position const& spot, bool packed, uint8 group, uint8 id)
{
    float const bearing = GroupBearing(group);
    if (IsGroupSlot(id))
    {
        Offset const& at = GroupOffsets(packed)[id - 1];
        float const c = std::cos(bearing);
        float const s = std::sin(bearing);
        return Position(spot.GetPositionX() + at.along * c - at.across * s,
                        spot.GetPositionY() + at.along * s + at.across * c, ICC_PP_CENTER.GetPositionZ());
    }

    uint8 const back = id - GROUP_SLOTS;
    float const step = (back / 2) * (back % 2 ? 1.0f : -1.0f) * BACK_STEP_DEG;
    return RingPoint(spot, BACK_RADIUS, bearing * 180.0f / PI_F + step);
}

Position SlotPos(PpState const& st, uint8 group, uint8 id) { return SlotAt(st.spotPos, PlagueBounces(st), group, id); }

bool PuddleFouled(PpState const& st, Position const& at, float extra)
{
    float const clear = PuddlesEaten(st) ? SPOT_EATEN_CLEAR : SPOT_BOSS_CLEAR + SPOT_PUDDLE_MARGIN;
    return std::any_of(st.puddles.begin(), st.puddles.end(), [&](Puddle const& puddle)
                       { return puddle.at.GetExactDist2d(at) < puddle.radius + clear + extra; });
}

bool SpotFouled(PpState const& st, Position const& at, float extra)
{
    if (PuddleFouled(st, at, extra))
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

Puddle const* PuddleOf(PpState const& st, ObjectGuid guid)
{
    for (Puddle const& puddle : st.puddles)
        if (puddle.guid == guid)
            return &puddle;

    return nullptr;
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

bool InPuddle(PpState const& st, Position const& at, float clear, ObjectGuid skip = ObjectGuid::Empty)
{
    return std::any_of(st.puddles.begin(), st.puddles.end(), [&](Puddle const& puddle)
                       { return puddle.guid != skip && puddle.at.GetExactDist2d(at) < puddle.radius + clear; });
}

bool StandFouled(PpState const& st, Position const& at)
{
    return at.GetExactDist2d(ICC_PP_CENTER) > ROOM_RADIUS ||
           InPuddle(st, at, PUDDLE_GROWTH + STAND_PUDDLE_CLEAR);
}

bool MealPointClear(PpState const& st, Puddle const& meal, Position const& at)
{
    return at.GetExactDist2d(ICC_PP_CENTER) <= PP_KITE_RADIUS &&
           !InPuddle(st, at, PUDDLE_GROWTH + MEAL_OTHER_CLEAR, meal.guid);
}

bool MealPointKept(PpState const& st, Puddle const& meal, Position const& at)
{
    float const gap = meal.at.GetExactDist2d(at) - meal.radius;
    return gap >= MEAL_GAP_MIN && gap <= MEAL_GAP_MAX && MealPointClear(st, meal, at);
}

bool PickMealPoint(PpState const& st, Puddle const& meal, Position const& him, Position const& holder, Position& out)
{
    float const ring = meal.radius + MEAL_EDGE;
    Position const& toward = meal.at.GetExactDist2d(him) >= 0.5f ? him : holder;
    float const base = meal.at.GetExactDist2d(toward) >= 0.5f ? AngleTo(meal.at, toward) : AngleTo(meal.at, ICC_PP_CENTER);
    float const distance = meal.at.GetExactDist2d(him);
    if (distance > ring + MEAL_ARRIVED)
    {
        float const half = std::acos(ring / distance);
        Position one = AtAngle(meal.at, ring, base + half);
        Position other = AtAngle(meal.at, ring, base - half);
        if (other.GetExactDist2d(holder) < one.GetExactDist2d(holder))
            std::swap(one, other);

        for (Position const& at : {one, other})
            if (MealPointClear(st, meal, at))
            {
                out = at;
                return true;
            }
    }

    for (uint8 step = 0; step <= MEAL_BEARINGS / 2; ++step)
        for (float const sign : {1.0f, -1.0f})
        {
            if ((step == 0 || step == MEAL_BEARINGS / 2) && sign < 0.0f)
                continue;

            Position const at = AtAngle(meal.at, ring, base + sign * step * 2.0f * PI_F / MEAL_BEARINGS);
            if (MealPointClear(st, meal, at))
            {
                out = at;
                return true;
            }
        }

    return false;
}

Position MealStand(PpState const& st, Puddle const& meal, Creature* boss, Position const& holder, bool arrived)
{
    Position const& point = st.mealPoint;
    float const reach = MeleeRange(boss) - DRAG_SHORT;
    std::vector<Position> tries;
    if (!arrived)
        tries.push_back(TankStandFor(point, boss->GetPosition(), boss));

    float const out = AngleTo(meal.at, point);
    Position one = AtAngle(point, reach, out + PI_F / 2.0f);
    Position other = AtAngle(point, reach, out - PI_F / 2.0f);
    if (other.GetExactDist2d(holder) < one.GetExactDist2d(holder))
        std::swap(one, other);

    tries.push_back(one);
    tries.push_back(other);
    tries.push_back(AtAngle(point, reach, out));
    for (Position const& at : tries)
        if (!StandFouled(st, at))
            return at;

    return tries.back();
}

Position HolderAt(PpState const& st, Creature* boss)
{
    Unit* victim = boss->GetVictim();
    return victim ? victim->GetPosition() : st.tankStand;
}

bool MealHold(PpState& st, Creature* boss)
{
    Puddle const* meal = st.passive || !PuddlesEaten(st) ? nullptr : PuddleOf(st, st.eating);
    if (!meal)
    {
        st.meal = ObjectGuid::Empty;
        return false;
    }

    Position const him = boss->GetPosition();
    Position const holder = HolderAt(st, boss);
    bool moved = false;
    if (st.meal.Get() != meal->guid || !MealPointKept(st, *meal, st.mealPoint))
    {
        Position point;
        if (!PickMealPoint(st, *meal, him, holder, point))
        {
            st.meal = ObjectGuid::Empty;
            return false;
        }

        st.meal = meal->guid;
        st.mealPoint = point;
        st.mealArrived = false;
        moved = true;
    }

    st.mealSeen = true;
    float const distance = him.GetExactDist2d(st.mealPoint);
    bool const arrived = st.mealArrived ? distance <= MEAL_LEFT : distance <= MEAL_ARRIVED;
    if (moved || !arrived || arrived != st.mealArrived || StandFouled(st, st.tankStand))
        st.tankStand = MealStand(st, *meal, boss, holder, arrived);

    st.mealArrived = arrived;
    return true;
}

bool MeleeFouled(PpState const& st, Position const& at)
{
    return at.GetExactDist2d(ICC_PP_CENTER) > ROOM_RADIUS || InPuddle(st, at, PUDDLE_GROWTH + MELEE_PUDDLE_CLEAR);
}

void UpdateMeleeStand(PpState& st, Creature* boss)
{
    Puddle const* meal = st.meal.Get().IsEmpty() ? nullptr : PuddleOf(st, st.meal.Get());
    if (!meal)
    {
        st.meleeStandSet = false;
        return;
    }

    Position const him = boss->GetPosition();
    Position const holder = HolderAt(st, boss);
    float const back = holder.GetExactDist2d(him) >= 0.5f ? AngleTo(holder, him) : AngleTo(meal->at, him);
    if (st.meleeStandSet && st.meleeFrom.GetExactDist2d(him) <= MELEE_REAIM && !MeleeFouled(st, st.meleeStand) &&
        std::fabs(std::remainder(AngleTo(him, st.meleeStand) - back, 2.0f * PI_F)) <= MELEE_STEPS * MELEE_STEP + 0.01f)
        return;

    float const reach = MeleeRange(boss) - DRAG_SHORT;
    for (uint8 step = 0; step <= MELEE_STEPS; ++step)
    {
        bool found = false;
        Position best;
        float bestAway = 0.0f;
        for (float const sign : {1.0f, -1.0f})
        {
            if (step == 0 && sign < 0.0f)
                continue;

            Position const at = AtAngle(him, reach, back + sign * step * MELEE_STEP);
            float const away = at.GetExactDist2d(meal->at);
            if (!MeleeFouled(st, at) && (!found || away > bestAway))
            {
                best = at;
                bestAway = away;
                found = true;
            }
        }

        if (found)
        {
            st.meleeStand = best;
            st.meleeFrom = him;
            st.meleeStandSet = true;
            return;
        }
    }

    st.meleeStandSet = false;
}

bool MeleeHold(PpState const& st, Player* bot, Creature* boss)
{
    if (!st.meleeStandSet || st.meal.Get().IsEmpty() || IsTankPlayer(bot) || PlayerbotAI::IsHeal(bot) ||
        PlayerbotAI::IsRanged(bot) || !IsRaidDpsBot(bot) || boss->GetVictim() == bot)
        return false;

    PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
    Unit* target = botAI ? GetPpTarget(botAI) : nullptr;
    return !target || target == boss;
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
        if (at.GetExactDist2d(ICC_PP_CENTER) > ROOM_RADIUS || Covered(hazards, at, DODGE_MARGIN))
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
    Unit* unit = nullptr;
    float reach = 0.0f;
    float floor = 0.0f;
    bool settled = true;
};

bool Places(PpState const& st, Player* bot)
{
    return !PlagueBounces(st) && !IsTankPlayer(bot) && (PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsRanged(bot)) &&
           !IsVictimOf(st.oozes, bot->GetGUID());
}

PlaceAim AimOf(PpState const& st, Player* bot, Creature* boss)
{
    PlaceAim aim;
    bool const himSettled = !st.passive && !boss->isMoving();
    if (PlayerbotAI::IsHeal(bot))
    {
        Unit* victim = boss->GetVictim();
        Player* holder = victim ? victim->ToPlayer() : nullptr;
        if (!holder || holder == bot)
            holder = MemberOf(bot, st.waiter.Get());
        if (holder == bot)
            holder = nullptr;

        aim.unit = holder ? static_cast<Unit*>(holder) : boss;
        aim.reach = sPlayerbotAIConfig.HealDistance - STAY_HEAL_MARGIN;
        aim.settled = holder ? !holder->isMoving() : himSettled;
        return aim;
    }

    bool const gas = bot->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_GAS_VARIABLE, bot));
    Creature* ooze = gas ? nullptr : KillPick(bot, st.oozes);
    aim.unit = ooze ? static_cast<Unit*>(ooze) : boss;
    aim.reach = PpRangedReach(bot);
    if (bot->getClass() == CLASS_HUNTER)
        aim.floor = ooze ? HUNTER_ADD_FLOOR : MeleeRange(boss) + HUNTER_DEAD_ZONE;

    aim.settled = ooze || himSettled;
    return aim;
}

char const* PlaceBroken(PpState const& st, Player* bot, Position const& at, PlaceAim const& aim, uint32 now,
                        bool picking)
{
    if (at.GetExactDist2d(ICC_PP_CENTER) > ROOM_RADIUS - (picking ? PLACE_ROOM_SLACK : 0.0f))
        return "room";

    if (aim.settled || picking)
    {
        float const distance = aim.unit->GetExactDist2d(at);
        float const floor = aim.floor > 0.0f && picking ? aim.floor + PLACE_FLOOR_SLACK : aim.floor;
        if (distance > aim.reach - (picking ? PLACE_REACH_SLACK : 0.0f) || distance < floor)
            return "reach";
    }

    float const margin = picking ? PLACE_PICK_MARGIN : PLACE_KEEP_MARGIN;
    float const ahead = picking ? PLACE_PUDDLE_AHEAD : 0.0f;
    for (Puddle const& puddle : st.puddles)
        if (puddle.at.GetExactDist2d(at) < puddle.radius + PUDDLE_GROWTH + ahead + margin)
            return "puddle";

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
    for (float radius = 0.0f; radius <= PLACE_RING_MAX; radius += PLACE_RING_STEP)
    {
        bool found = false;
        float best = 0.0f;
        uint8 const bearings = radius > 0.0f ? PLACE_BEARINGS : 1;
        for (uint8 step = 0; step < bearings; ++step)
        {
            Position const at = AtAngle(here, radius, step * 2.0f * PI_F / PLACE_BEARINGS);
            if (PlaceBroken(st, bot, at, aim, now, true))
                continue;

            float const toAim = aim.unit->GetExactDist2d(at);
            if (!found || toAim < best)
            {
                out = at;
                best = toAim;
                found = true;
            }
        }

        if (found)
            return true;
    }

    return false;
}

void PlaceStand(PpState const& st, Player* bot, Creature* boss, Stand& stand, Position& spot)
{
    uint32 const now = getMSTime();
    PlaceAim const aim = AimOf(st, bot, boss);
    Position const here(bot->GetPositionX(), bot->GetPositionY(), ICC_PP_CENTER.GetPositionZ());
    bool const had = stand.held && stand.id == STAND_PLACE;
    if (!had)
        stand.placeTriedMs = 0;

    spot = had ? stand.spot : here;
    if (had && stand.parked && bot->GetExactDist2d(spot) > PP_STAND_UNPARK &&
        !PlaceBroken(st, bot, here, aim, now, false))
        spot = here;

    char const* broken = PlaceBroken(st, bot, spot, aim, now, false);
    if (!broken || (stand.placeTriedMs && getMSTimeDiff(stand.placeTriedMs, now) < PLACE_RETRY_MS))
        return;

    Position picked;
    if (!PickPlace(st, bot, aim, now, picked))
    {
        stand.placeTriedMs = now;
        return;
    }

    stand.placeTriedMs = 0;
    ++stand.placePicks;
    NoteDerived(bot, "pp.place",
                std::string(broken) + " " + std::to_string(std::lround(bot->GetExactDist2d(picked))) + " #" +
                    std::to_string(stand.placePicks));
    spot = picked;
}

bool SlotUsable(PpState const& st, uint8 group, uint8 id, uint32 now, bool ahead = false)
{
    Position const spot = SlotPos(st, group, id);
    if (spot.GetExactDist2d(ICC_PP_CENTER) > ROOM_RADIUS)
        return false;

    float const growth = PUDDLE_GROWTH + (ahead ? GROUP_PUDDLE_AHEAD : 0.0f);
    for (Puddle const& puddle : st.puddles)
        if (puddle.at.GetExactDist2d(spot) < puddle.radius + growth + SLOT_MARGIN)
            return false;

    for (Bomb const& bomb : st.bombs)
    {
        float const radius = ahead || bomb.ageMs >= BLAST_ARMED_MS ? PP_BLAST_RADIUS : PP_GAS_RADIUS;
        if (bomb.at.GetExactDist2d(spot) < radius + SLOT_MARGIN)
            return false;
    }

    for (Goo const& goo : st.goo)
        if (static_cast<int32>(goo.landsMs - now) > 0 && goo.at.GetExactDist2d(spot) < PP_GOO_RADIUS + SLOT_MARGIN)
            return false;

    return true;
}

uint8 GroupCost(PpState const& st, uint8 group, uint8 need, uint32 now)
{
    if (!need)
        return 0;

    uint8 usable = 0;
    for (uint8 id = 1; id <= GROUP_SLOTS; ++id)
        if (SlotUsable(st, group, id, now, true) && ++usable == need)
            return id;

    return GROUP_SLOTS + need - usable;
}

float GroupFacing(PpState const& st)
{
    float const dx = st.spotPos.GetPositionX() - ICC_PP_CENTER.GetPositionX();
    float const dy = st.spotPos.GetPositionY() - ICC_PP_CENTER.GetPositionY();
    if (std::hypot(dx, dy) < 1.0f)
        return std::atan2(st.spotPos.GetPositionY() - st.tankStand.GetPositionY(),
                          st.spotPos.GetPositionX() - st.tankStand.GetPositionX());

    return std::atan2(-dy, -dx);
}

void UpdateGroup(PpState& st, uint8 need, uint32 now)
{
    uint8 const current = st.group.Get();
    bool const held = current && st.groupSpot == st.spot.Get() && st.groupPacked == PlagueBounces(st);
    uint8 const tight = need + GROUP_SLACK;
    uint8 const currentCost = held ? GroupCost(st, current, need, now) : 0;
    if (held && currentCost <= tight)
        return;

    float const behind = GroupFacing(st);
    uint8 best = 0;
    uint8 bestCost = 0;
    float bestTurn = 0.0f;
    for (uint8 group = 1; group <= GROUP_BEARINGS; ++group)
    {
        uint8 cost = GroupCost(st, group, need, now);
        if (cost <= tight)
            cost = 0;

        float const turn = std::fabs(std::remainder(GroupBearing(group) - behind, 2.0f * PI_F));
        if (!best || cost < bestCost || (cost == bestCost && turn < bestTurn))
        {
            best = group;
            bestCost = cost;
            bestTurn = turn;
        }
    }

    if (held && bestCost + GROUP_SLACK >= currentCost)
        return;

    st.group = best;
    st.groupSpot = st.spot.Get();
    st.groupPacked = PlagueBounces(st);
}

uint8 LastSpot(PpState const& st) { return st.phase == 3 ? PP_SPOT_TABLE : PP_SPOT_COUNT; }

uint8 WidestSpot(PpState const& st, uint8 from)
{
    uint8 best = 0;
    float bestClearance = 0.0f;
    for (uint8 candidate = 1; candidate <= LastSpot(st); ++candidate)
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
    for (uint8 candidate = 1; candidate <= LastSpot(st); ++candidate)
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
    for (uint8 candidate = 1; candidate <= LastSpot(st); ++candidate)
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

void UpdateOpening(PpState& st, uint32 now)
{
    if (!st.openingEndMs && (st.phase > 1 || getMSTimeDiff(st.engageMs, now) >= OPENING_MAX_MS))
        st.openingEndMs = now;
}
}

void UpdateSpot(PpState& st, Creature* boss, uint32 now)
{
    UpdateOpening(st, now);
    st.tableLost = st.tableLost || (st.phase == 3 && PuddleFouled(st, ICC_PP_TABLE, 0.0f));
    uint8 const id = st.spot;
    uint8 next = id;
    if (!id || SpotFouled(st, SpotPos(id), 0.0f))
    {
        bool const nearFouled = st.tableLost && id;
        next = NearestSpot(st, nearFouled ? SpotPos(id) : ICC_PP_TABLE, SPOT_PICK_MARGIN, nearFouled);
        if (!next)
            next = WidestSpot(st, id);
    }
    else if (!st.tableLost)
    {
        uint8 const back = NearestSpot(st, ICC_PP_TABLE, SPOT_PICK_MARGIN + SPOT_SWITCH_MARGIN, false);
        if (back && SpotPos(back).GetExactDist2d(ICC_PP_TABLE) < SpotPos(id).GetExactDist2d(ICC_PP_TABLE))
            next = back;
    }

    Position const spot = SpotPos(next);
    bool const meals = st.mealSeen && PuddlesEaten(st);
    bool const fouled = meals && StandFouled(st, st.tankStand);
    bool const meal = MealHold(st, boss);
    if (next == PP_SPOT_TABLE)
        st.tankStand = ICC_PP_DRINK_STAND;
    else if (!meal && (!meals || fouled) &&
             (next != id || fouled || (!st.passive && boss->GetExactDist2d(spot) > RING_REHOLD)))
        st.tankStand = TankStandFor(spot, boss->GetPosition(), boss);

    UpdateMeleeStand(st, boss);
    st.spotPos = spot;
    st.spot = next;
}

void AssignSlots(PpState& st, std::vector<Player*> const& members, uint32 now)
{
    std::vector<Player*> healers;
    std::vector<Player*> casters;
    std::vector<Player*> hunters;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || IsTankPlayer(member) || member->GetGUID() == st.driver.Get() ||
            RiddenAbomination(member))
            continue;

        if (PlayerbotAI::IsHeal(member))
            healers.push_back(member);
        else if (PlayerbotAI::IsRanged(member))
            (member->getClass() == CLASS_HUNTER ? hunters : casters).push_back(member);
    }

    std::sort(healers.begin(), healers.end(), IccGuidLess());
    std::sort(casters.begin(), casters.end(), IccGuidLess());
    std::sort(hunters.begin(), hunters.end(), IccGuidLess());

    std::unordered_set<ObjectGuid> roster;
    for (std::vector<Player*> const* group : {&healers, &casters, &hunters})
        for (Player* member : *group)
            roster.insert(member->GetGUID());

    for (auto itr = st.slot.begin(); itr != st.slot.end();)
        itr = roster.count(itr->first) ? std::next(itr) : st.slot.erase(itr);

    uint8 const need = static_cast<uint8>(std::min<size_t>(healers.size() + casters.size(), GROUP_SLOTS));
    UpdateGroup(st, need, now);

    bool used[SLOT_COUNT + 1] = {};
    bool usable[SLOT_COUNT + 1] = {};
    bool core[SLOT_COUNT + 1] = {};
    uint8 cored = 0;
    for (uint8 id = 1; id <= SLOT_COUNT; ++id)
    {
        usable[id] = SlotUsable(st, st.group.Get(), id, now);
        if (usable[id] && IsGroupSlot(id) && cored < need)
        {
            core[id] = true;
            ++cored;
        }
    }

    std::vector<Player*> unplaced;
    auto const keep = [&](Player* member, bool hunter)
    {
        auto const held = st.slot.find(member->GetGUID());
        uint8 const id = held != st.slot.end() ? held->second : 0;
        bool const fits = id >= 1 && id <= SLOT_COUNT && (hunter ? !IsGroupSlot(id) && usable[id] : core[id]);
        if (fits && !used[id])
            used[id] = true;
        else
            unplaced.push_back(member);
    };
    for (Player* member : hunters)
        keep(member, true);
    for (std::vector<Player*> const* group : {&healers, &casters})
        for (Player* member : *group)
            keep(member, false);

    for (Player* member : unplaced)
    {
        bool const hunter = member->getClass() == CLASS_HUNTER;
        uint8 best = 0;
        float bestScore = 0.0f;
        for (uint8 id = 1; id <= SLOT_COUNT; ++id)
        {
            bool const group = IsGroupSlot(id);
            if (used[id] || !usable[id] || (group && (hunter || !core[id])))
                continue;

            float const score = member->GetExactDist2d(SlotPos(st, st.group.Get(), id)) + (group ? 0.0f : 1000.0f);
            if (!best || score < bestScore)
            {
                best = id;
                bestScore = score;
            }
        }

        if (best)
        {
            used[best] = true;
            st.slot[member->GetGUID()] = best;
        }
        else
            st.slot.erase(member->GetGUID());
    }
}

void UpdateSpacers(PpState& st, std::vector<Player*> const& members)
{
    st.spacers.clear();
    if (!st.heroic || PlagueBounces(st))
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

void UpdateRings(PpState& st, Creature* boss)
{
    if (!st.openingEndMs)
    {
        st.rings = true;
        return;
    }

    float const distance = boss->GetExactDist2d(st.spotPos);
    st.arrived = st.arrived || distance <= RING_REHOLD;
    if (!st.arrived)
    {
        st.rings = false;
        return;
    }

    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    bool const dragged = st.passive || (holder && IsDutyBot(holder) && IsTankPlayer(holder));
    float const limit = st.rings.Get() ? RING_RELEASE : RING_REHOLD;
    st.rings = dragged || distance <= limit;
}

void UpdateStand(PpState& st, Player* bot, Creature* boss)
{
    Stand& stand = st.stands[bot->GetGUID()];
    uint8 id = 0;
    Position spot;
    bool const free = bot->IsAlive() && IsDutyBot(bot) && !RiddenAbomination(bot) && !KiteCloud(st, bot) &&
                      !StackDuty(st, bot) && (!IsCarrier(st, bot) || IsTankHolder(bot, st) || PlagueBounces(st)) &&
                      bot->GetGUID() != st.driver.Get() && !ReceiveFrom(st, bot, boss);
    if (free)
    {
        bool const waiting = st.waiter.Get() == bot->GetGUID();
        if (waiting || IsTankHolder(bot, st))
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
        else if (MeleeHold(st, bot, boss))
        {
            id = STAND_MELEE;
            spot = st.meleeStand;
        }
        else if (st.rings.Get())
        {
            auto const held = st.slot.find(bot->GetGUID());
            if (held != st.slot.end())
            {
                id = held->second;
                spot = SlotPos(st, st.group.Get(), id);
            }
        }
    }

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

    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= PP_STAND_UNPARK : distance <= PP_STAND_PARK;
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

bool InPpLab(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->GetMapId() == ICC_MAP_ID && bot->GetExactDist2d(ICC_PP_CENTER) <= LAB_RADIUS;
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
    if ((circle && circle->GetExactDist2d(ICC_PP_CIRCLE_SPOT) <= CIRCLE_SPOT_REACH) ||
        !botAI->CanCastSpell(CIRCLE_SUMMON, bot))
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
    if (!stand || !stand->parked || ((stand->id < 1 || stand->id > SLOT_COUNT) && stand->id != STAND_PLACE))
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

uint8 GroupToward(Position const& spot, Position const& to)
{
    int32 const step = static_cast<int32>(std::lround(AngleTo(spot, to) / (2.0f * PI_F / GROUP_BEARINGS)));
    return static_cast<uint8>((step % GROUP_BEARINGS + GROUP_BEARINGS) % GROUP_BEARINGS + 1);
}

bool OpeningSpaced(Position const& at, bool melee, std::vector<Position> const& taken)
{
    float const need = (melee ? PACK_SPACING : GROUP_SPACING) - OPENING_SPACING_SLACK;
    return std::none_of(taken.begin(), taken.end(),
                        [&](Position const& other) { return other.GetExactDist2d(at) < need; });
}

bool OpeningPoint(Creature* boss, float clearance, Position const& want, bool melee,
                  std::vector<Position> const& taken, Position& out)
{
    float const distance = boss->GetExactDist2d(want);
    if (distance >= clearance && want.GetExactDist2d(ICC_PP_CENTER) <= ROOM_RADIUS &&
        OpeningSpaced(want, melee, taken))
    {
        out = want;
        return true;
    }

    Position const him = boss->GetPosition();
    float const base = distance > 0.1f ? AngleTo(him, want) : AngleTo(him, ICC_PP_CENTER);
    float const nearest = std::max(clearance, distance);
    bool found = false;
    float best = 0.0f;
    for (uint8 ring = 0; ring <= OPENING_RINGS; ++ring)
        for (int32 step = -OPENING_ARC_STEPS; step <= OPENING_ARC_STEPS; ++step)
        {
            Position const at = AtAngle(him, nearest + ring * OPENING_RING_STEP, base + step * OPENING_ARC_STEP);
            if (at.GetExactDist2d(ICC_PP_CENTER) > ROOM_RADIUS || !OpeningSpaced(at, melee, taken))
                continue;

            float const off = at.GetExactDist2d(want);
            if (!found || off < best)
            {
                out = at;
                best = off;
                found = true;
            }
        }

    return found;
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

bool PpLeaderInLab(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Player* leader = botAI->GetGroupLeader();
    return leader && IccSameInstance(bot, leader) && leader->GetExactDist2d(ICC_PP_CENTER) <= LAB_RADIUS;
}

void UpdateOpeningPlaces(PpOpening& op, Creature* boss, std::vector<Player*> const& members)
{
    std::vector<Player*> healers;
    std::vector<Player*> casters;
    std::vector<Player*> hunters;
    std::vector<Player*> melee;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || IsTankPlayer(member))
            continue;

        if (PlayerbotAI::IsHeal(member))
            healers.push_back(member);
        else if (PlayerbotAI::IsRanged(member))
            (member->getClass() == CLASS_HUNTER ? hunters : casters).push_back(member);
        else
            melee.push_back(member);
    }

    for (std::vector<Player*>* role : {&healers, &casters, &hunters, &melee})
        std::sort(role->begin(), role->end(), IccGuidLess());

    Position const spot = SpotPos(OPENING_SPOT);
    uint8 const group = GroupToward(spot, ICC_PP_CENTER);
    uint8 nextGroup = 1;
    uint8 nextBack = GROUP_SLOTS + 1;
    op.places.clear();
    std::vector<Position> taken;
    auto const place = [&](Player* member, Position const& want, bool melee)
    {
        Position out;
        if (!OpeningPoint(boss, OpeningClearance(boss, member), want, melee, taken, out))
            return;

        taken.push_back(out);
        op.places[member->GetGUID()] = out;
    };

    for (Player* member : hunters)
        if (nextBack <= SLOT_COUNT)
            place(member, SlotAt(spot, false, group, nextBack++), false);

    for (std::vector<Player*> const* role : {&healers, &casters})
        for (Player* member : *role)
        {
            if (nextGroup <= GROUP_SLOTS)
                place(member, SlotAt(spot, false, group, nextGroup++), false);
            else if (nextBack <= SLOT_COUNT)
                place(member, SlotAt(spot, false, group, nextBack++), false);
        }

    Position const him = boss->GetPosition();
    for (Player* member : melee)
        place(member, AtAngle(him, OpeningClearance(boss, member), AngleTo(him, spot)), true);
}

void UpdateOpeningStand(PpOpening& op, PlayerbotAI* botAI, Creature* boss)
{
    Player* bot = botAI->GetBot();
    Stand& stand = op.stands[bot->GetGUID()];
    auto const place = op.places.find(bot->GetGUID());
    bool const wanted =
        op.ready && IsDutyBot(bot) && place != op.places.end() && PpLeaderInLab(botAI) &&
        PathClear(boss, bot->GetPosition(), place->second, OpeningClearance(boss, bot) - OPENING_PATH_SLACK);
    if (!wanted)
    {
        stand.held = false;
        return;
    }

    if (!stand.held || stand.id != STAND_OPENING || stand.spot.GetExactDist2d(place->second) > 0.5f)
    {
        stand.id = STAND_OPENING;
        stand.spot = place->second;
        stand.held = true;
        stand.parked = false;
    }

    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= PP_STAND_UNPARK : distance <= PP_STAND_PARK;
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
