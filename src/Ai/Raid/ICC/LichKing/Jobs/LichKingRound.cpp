/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingRound.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "GameObject.h"
#include "LichKingTraps.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr Polar OUTER_STOPS[] = {{139.0f, 33.0f}, {106.0f, 32.0f}, {77.0f, 30.0f},  {47.0f, 34.0f}, {15.0f, 33.0f},
                                 {345.0f, 30.0f}, {313.0f, 32.0f}, {284.0f, 32.0f}, {264.0f, 43.0f}};
constexpr Polar MIDDLE_STOPS[] = {{175.0f, 38.0f}, {150.0f, 27.0f}, {114.0f, 22.0f}, {70.0f, 18.0f}, {22.0f, 20.0f},
                                  {337.0f, 19.0f}, {289.0f, 19.0f}, {250.0f, 24.0f}, {239.0f, 32.0f}};
constexpr Polar INNER_STOPS[] = {{147.0f, 16.0f}, {75.0f, 8.0f},   {26.0f, 14.0f},  {344.0f, 15.0f}, {302.0f, 16.0f},
                                 {272.0f, 19.0f}, {250.0f, 24.0f}, {239.0f, 32.0f}, {234.0f, 42.0f}, {230.0f, 50.0f}};

struct RingRow
{
    uint8 stop[RING_LINES];
};

constexpr RingRow ROWS[] = {{{1, 1, 1}}, {{2, 2, 1}}, {{3, 3, 2}}, {{4, 4, 3}}, {{5, 5, 4}},
                            {{6, 6, 5}}, {{7, 6, 6}}, {{8, 7, 7}}, {{9, 8, 9}}, {{9, 9, 10}}};
constexpr uint8 LAST_ROW = std::size(ROWS) - 1;
constexpr uint8 ENGAGE_STOP = 2;
constexpr uint8 END_STOP = std::size(MIDDLE_STOPS);

constexpr float WALK_FROM_PCT = 85.0f;
constexpr float WALK_TO_PCT = 71.5f;
constexpr uint32 WALK_STEP_MS = 3000;

constexpr float PLACE_FOUL = TRAP_THROW;
constexpr float PLACE_FOUL_TIGHT = TRAP_CLEAR + PARK;
constexpr float PLACE_APART = 10.0f;
constexpr float PLACE_EDGE = 4.0f;
constexpr float SLIDE_STEP = 2.0f;
constexpr float SLIDE_MAX = 14.0f;
constexpr int SLIDE_BEARINGS = 16;

constexpr float SETTLE_IN = 2.5f;
constexpr float SETTLE_OUT = 4.5f;
constexpr float HOLD_GAP = 3.0f;
constexpr float HOLD_PULL = 7.0f;

constexpr float SEAT_TURN_DEG = 137.5f;
constexpr float SEAT_SPACING = 1.1f;
Position const ENGAGE_SPOT(465.073f, -2123.47f, FLOOR_Z);
constexpr float ENGAGE_CLEAR = 12.0f;
constexpr uint32 ENGAGE_HOLD_MS = 10000;

constexpr float CIRCLE_AT = 3.0f;
constexpr float CIRCLE_NEAR = 8.0f;
constexpr float CIRCLE_REACH = 40.0f;
constexpr float CIRCLE_GAIN = 12.0f;

constexpr float WINTER_ONE_DEG = 287.0f;

Position StopSpot(RingLine line, uint8 stop)
{
    size_t const index = stop - 1;
    switch (line)
    {
        case RingLine::Outer:
            return PolarSpot(OUTER_STOPS[index]);
        case RingLine::Middle:
            return PolarSpot(MIDDLE_STOPS[index]);
        default:
            return PolarSpot(INNER_STOPS[index]);
    }
}

uint8 DueRow(float healthPct)
{
    float const crossed = std::clamp((WALK_FROM_PCT - healthPct) / (WALK_FROM_PCT - WALK_TO_PCT), 0.0f, 1.0f);
    return static_cast<uint8>(crossed * LAST_ROW);
}

void TakeRow(LkState& st, uint8 row)
{
    for (uint8 line = 0; line < RING_LINES; ++line)
    {
        uint8 const stop = ROWS[row].stop[line];
        if (st.ring[line].stop != stop)
            st.ring[line] = {stop, StopSpot(static_cast<RingLine>(line), stop), false};
    }
}

ObjectGuid TakeNewTrap(LkState& st)
{
    ObjectGuid landed;
    for (TrapInfo const& trap : st.traps)
        if (st.trapSeen.insert(trap.guid).second &&
            std::any_of(std::begin(st.ring), std::end(st.ring), [&](RingPlace const& place)
                        { return place.at.GetExactDist2d(trap.pos) < TRAP_THROW; }))
            landed = trap.guid;

    return landed;
}

bool SlidePlace(LkState& st, Player* bot, uint8 line, float clear)
{
    FloorContext const ctx = FloorContextOf(bot);
    Position const base = StopSpot(static_cast<RingLine>(line), st.ring[line].stop);
    for (float r = SLIDE_STEP; r <= SLIDE_MAX; r += SLIDE_STEP)
    {
        bool found = false;
        float best = 0.0f;
        for (int i = 0; i < SLIDE_BEARINGS; ++i)
        {
            float const angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / SLIDE_BEARINGS;
            Position const spot(base.GetPositionX() + r * std::cos(angle), base.GetPositionY() + r * std::sin(angle),
                                FLOOR_Z);
            Position const edge = AtRadius(spot, spot.GetExactDist2d(LK_CENTER) + PLACE_EDGE);
            float apart = 1000.0f;
            for (uint8 other = 0; other < RING_LINES; ++other)
                if (other != line)
                    apart = std::min(apart, spot.GetExactDist2d(st.ring[other].at));

            if (apart < PLACE_APART || NearestTrap(st, spot) < clear ||
                !FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx) ||
                !FloorAccepts(bot, edge.GetPositionX(), edge.GetPositionY(), ctx) || (found && apart <= best))
                continue;

            found = true;
            best = apart;
            st.ring[line].at = spot;
        }

        if (found)
        {
            st.ring[line].slid = true;
            return true;
        }
    }

    return false;
}

void UpdatePlaces(LkState& st, Player* bot)
{
    for (uint8 line = 0; line < RING_LINES; ++line)
    {
        float const clear = NearestTrap(st, st.ring[line].at);
        if (clear < PLACE_FOUL && !SlidePlace(st, bot, line, PLACE_FOUL) && clear < PLACE_FOUL_TIGHT)
            SlidePlace(st, bot, line, PLACE_FOUL_TIGHT);
    }

    st.outerAt = st.ring[static_cast<uint8>(RingLine::Outer)].at;
    st.middleAt = st.ring[static_cast<uint8>(RingLine::Middle)].at;
    st.innerAt = st.ring[static_cast<uint8>(RingLine::Inner)].at;

    Position const& pile = st.innerAt.Get();
    float x = 0.0f;
    float y = 0.0f;
    for (RingLine const line : {RingLine::Outer, RingLine::Middle})
    {
        float const angle = pile.GetAbsoluteAngle(st.ring[static_cast<uint8>(line)].at);
        x -= std::cos(angle);
        y -= std::sin(angle);
    }

    st.away = Position::NormalizeOrientation(std::atan2(y, x));
}

Position SeatAround(LkState const& st, Player* bot, Position const& centre)
{
    auto const itr = st.campSeat.find(bot->GetGUID());
    float const seat = itr != st.campSeat.end() ? static_cast<float>(itr->second) : 0.0f;
    return PointAt(centre, seat * SEAT_TURN_DEG, SEAT_SPACING * std::sqrt(seat + 0.5f));
}

GameObject* EndCircle(Player* bot)
{
    GameObject* circle = bot->getClass() == CLASS_WARLOCK ? bot->GetGameObject(SPELL_DEMONIC_CIRCLE_SUMMON) : nullptr;
    return circle && circle->GetExactDist2d(StopSpot(RingLine::Middle, END_STOP)) <= CIRCLE_NEAR ? circle : nullptr;
}
}

RingPlace const& PlaceOf(LkState const& st, RingLine line) { return st.ring[static_cast<uint8>(line)]; }

Position AwayFrom(LkState const& st, Position const& pos, float distance)
{
    return Position(pos.GetPositionX() + distance * std::cos(st.away), pos.GetPositionY() + distance * std::sin(st.away),
                    FLOOR_Z);
}

bool FacesAway(LkState const& st, Position const& add, Position const& tank, float arcDeg)
{
    return OffDeg(add, tank, AwayFrom(st, add, 1.0f)) <= arcDeg;
}

float WinterDeg(LkState const& st, float deg)
{
    return st.phase == IccLichKingPhaseId::Winter1 ? WINTER_ONE_DEG - deg : deg;
}

void UpdateRound(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    if (st.phase != IccLichKingPhaseId::One)
        return;

    uint8 row = st.step;
    TakeRow(st, row);
    ObjectGuid const trap = TakeNewTrap(st);
    bool const late = boss->IsInCombat() && row < DueRow(boss->GetHealthPct()) &&
                      getMSTimeDiff(st.stepMs, now) >= WALK_STEP_MS;
    if (row < LAST_ROW && (trap || late))
    {
        ++row;
        TakeRow(st, row);
        st.stepFor = trap;
        st.stepMs = now;
    }

    st.step = row;
    UpdatePlaces(st, bot);

    float const gap = boss->GetExactDist2d(PlaceOf(st, RingLine::Outer).at);
    st.himSettled = boss->IsInCombat() && gap <= (st.himSettled ? SETTLE_OUT : SETTLE_IN);

    std::unordered_set<uint8> taken;
    for (auto const& entry : st.campSeat)
        taken.insert(entry.second);

    for (Player* member : members)
    {
        if (!StandsInCamp(member) || st.campSeat.count(member->GetGUID()))
            continue;

        uint8 seat = 0;
        while (taken.count(seat))
            ++seat;

        taken.insert(seat);
        st.campSeat[member->GetGUID()] = seat;
    }
}

bool IsEngaging(LkState const& st, Creature* boss)
{
    if (!boss->IsInCombat())
        return true;

    if (!st.pullMs || getMSTimeDiff(st.pullMs, getMSTime()) > ENGAGE_HOLD_MS)
        return false;

    Unit* victim = boss->GetVictim();
    return !victim || !IsLkTankPlayer(victim->ToPlayer());
}

bool StandsInCamp(Player* member)
{
    return IsLkDutyBot(member) && !IsLkTankPlayer(member) &&
           (IsLkHealer(member) || (IsRaidDpsBot(member) && !PlayerbotAI::IsMelee(member)));
}

bool CampSpot(LkState const& st, Player* bot, Creature* boss, Position& out, std::string& note)
{
    if (!StandsInCamp(bot))
        return false;

    RingPlace const& place = PlaceOf(st, RingLine::Middle);
    note = "middle " + std::to_string(place.stop);
    if (IsEngaging(st, boss) && place.at.GetExactDist2d(ENGAGE_SPOT) < ENGAGE_CLEAR)
    {
        out = SeatAround(st, bot, StopSpot(RingLine::Middle, ENGAGE_STOP));
        note += " engage";
        return true;
    }

    if (place.stop + 1 == END_STOP && EndCircle(bot))
    {
        out = SeatAround(st, bot, StopSpot(RingLine::Middle, END_STOP));
        note += " circle";
        return true;
    }

    out = SeatAround(st, bot, place.at);
    if (place.slid)
        note += " slid";

    return true;
}

Position HolderSpot(LkState const& st, Creature* boss)
{
    Position const at = boss->GetPosition();
    Position const& place = PlaceOf(st, RingLine::Outer).at;
    Position const spot = st.himSettled ? Toward(at, PlaceOf(st, RingLine::Inner).at, HOLD_GAP)
                                        : Toward(at, place, at.GetExactDist2d(place) + HOLD_PULL);
    return Position(spot.GetPositionX(), spot.GetPositionY(), FLOOR_Z);
}

bool CircleSpot(LkState const& st, Player* bot, Position& out)
{
    if (!StandsInCamp(bot) || bot->getClass() != CLASS_WARLOCK || EndCircle(bot) ||
        !KnownReady(bot, SPELL_DEMONIC_CIRCLE_SUMMON))
        return false;

    out = SeatAround(st, bot, StopSpot(RingLine::Middle, END_STOP));
    return true;
}

uint32 GetLkCircleCast(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    LkState const* st = StateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || bot->getClass() != CLASS_WARLOCK || !IsLkDutyBot(bot) || UnableToAct(bot))
        return 0;

    if (IsIntro(boss))
    {
        Position spot;
        return CircleSpot(*st, bot, spot) && bot->GetExactDist2d(spot) <= CIRCLE_AT ? SPELL_DEMONIC_CIRCLE_SUMMON : 0;
    }

    LkBotState const* bs = BotOf(*st, bot);
    if (!boss->IsInCombat() || !bs || bs->walk != WalkKind::Stand || bs->walkParked ||
        (st->phase != IccLichKingPhaseId::One && st->phase != IccLichKingPhaseId::Winter1))
        return 0;

    GameObject* circle = EndCircle(bot);
    if (!circle || bot->GetExactDist2d(circle) > CIRCLE_REACH ||
        circle->GetExactDist2d(bs->standWanted) + CIRCLE_GAIN > bot->GetExactDist2d(bs->standWanted))
        return 0;

    return KnownReady(bot, SPELL_DEMONIC_CIRCLE_TELEPORT) ? SPELL_DEMONIC_CIRCLE_TELEPORT : 0;
}
}
