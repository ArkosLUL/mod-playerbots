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
#include "LichKingHealers.h"
#include "LichKingSight.h"
#include "LichKingTraps.h"
#include "LichKingWalks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "RaidCombatHelpers.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr Polar OUTER_STOPS[] = {{139.0f, 33.0f}, {106.0f, 32.0f}, {77.0f, 30.0f},  {47.0f, 31.0f}, {15.0f, 33.0f},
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
constexpr uint32 WALK_STEP_MS = 5500;

constexpr float PLACE_FOUL = TRAP_THROW;
constexpr float PLACE_FOUL_TIGHT = TRAP_CLEAR + PARK;
constexpr float PLACE_APART = 10.0f;
constexpr float PLACE_EDGE = 4.0f;
constexpr float PLACE_SHARD = 7.5f;
constexpr float SLIDE_STEP = 2.0f;
constexpr float SLIDE_MAX = 14.0f;
constexpr int SLIDE_BEARINGS = 16;

constexpr float SETTLE_IN = 2.5f;
constexpr float SETTLE_OUT = 4.5f;
constexpr float HOLD_GAP = 3.0f;
constexpr float HOLD_PULL = 7.0f;
constexpr float BACK_FROM_DEG = 120.0f;
constexpr float BACK_KEEP_DEG = 110.0f;

constexpr uint32 HOLDER_WALK_MS = 8000;
constexpr float HEAL_REACH_SLACK = 3.0f;
constexpr float WAIT_STEP = 1.0f;
constexpr float WAIT_ASIDE = 14.0f;
constexpr int WAIT_BEARINGS = 16;

constexpr float PILE_REACH = 8.0f;
constexpr float PILE_PAST = 14.0f;
constexpr float PILE_TANK = 4.0f;

constexpr float SEAT_TURN_DEG = 137.5f;
constexpr float SEAT_SPACING = 1.1f;
Position const ENGAGE_SPOT(465.073f, -2123.47f, FLOOR_Z);
constexpr float ENGAGE_CLEAR = 12.0f;
constexpr uint32 ENGAGE_HOLD_MS = 10000;

constexpr float CIRCLE_AT = 3.0f;
constexpr float CIRCLE_NEAR = 8.0f;
constexpr float CIRCLE_REACH = 40.0f;
constexpr float CIRCLE_GAIN = 12.0f;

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

bool SeesPlaces(LkState const& st, Player* bot, uint8 line, Position const& spot)
{
    for (uint8 other = 0; other < RING_LINES; ++other)
        if (other != line && !InSight(bot, spot, st.ring[other].at))
            return false;

    return !ShardNear(spot, PLACE_SHARD);
}

bool SlidePlace(LkState& st, Player* bot, uint8 line, float clear)
{
    FloorContext const ctx = FloorContextOf(bot);
    Position const base = StopSpot(static_cast<RingLine>(line), st.ring[line].stop);
    Position const now = st.ring[line].at;
    bool found = false;
    float best = 0.0f;
    for (float r = 0.0f; r <= SLIDE_MAX; r += SLIDE_STEP)
        for (int i = 0; i < (r > 0.0f ? SLIDE_BEARINGS : 1); ++i)
        {
            float const angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / SLIDE_BEARINGS;
            Position const spot(base.GetPositionX() + r * std::cos(angle), base.GetPositionY() + r * std::sin(angle),
                                FLOOR_Z);
            float const moved = spot.GetExactDist2d(now);
            if ((found && moved >= best) || NearestTrap(st, spot) < clear)
                continue;

            Position const edge = AtRadius(spot, spot.GetExactDist2d(LK_CENTER) + PLACE_EDGE);
            float apart = 1000.0f;
            for (uint8 other = 0; other < RING_LINES; ++other)
                if (other != line)
                    apart = std::min(apart, spot.GetExactDist2d(st.ring[other].at));

            if (apart < PLACE_APART || !FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx) ||
                !FloorAccepts(bot, edge.GetPositionX(), edge.GetPositionY(), ctx) || !SeesPlaces(st, bot, line, spot))
                continue;

            found = true;
            best = moved;
            st.ring[line].at = spot;
            st.ring[line].slid = r > 0.0f;
        }

    return found;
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
    return SpiralSpot(centre, itr != st.campSeat.end() ? itr->second : 0, SEAT_SPACING);
}

GameObject* EndCircle(Player* bot)
{
    GameObject* circle = bot->getClass() == CLASS_WARLOCK ? bot->GetGameObject(SPELL_DEMONIC_CIRCLE_SUMMON) : nullptr;
    return circle && circle->GetExactDist2d(StopSpot(RingLine::Middle, END_STOP)) <= CIRCLE_NEAR ? circle : nullptr;
}

bool CircleOpen(LkState const& st, Player* bot)
{
    for (AddInfo const& add : st.adds)
        if (add.entry == NPC_LK_SHAMBLING_HORROR && add.victim && add.victim == st.freeTank &&
            !AtPile(st, add.pos, 0.0f))
            return false;

    return !ShamblingFouls(st, bot, SeatAround(st, bot, StopSpot(RingLine::Middle, END_STOP)));
}

Position HealAim(LkState const& st, Player* bot)
{
    auto const own = st.tankHealerOf.find(bot->GetGUID());
    if (own != st.tankHealerOf.end() && own->second == st.freeTank)
        return AwayFrom(st, PlaceOf(st, RingLine::Inner).at, PILE_TANK);

    Position const& place = PlaceOf(st, RingLine::Outer).at;
    return Toward(st.outerFrom, place, st.outerFrom.GetExactDist2d(place) + HOLD_PULL);
}

bool HealWaitSpot(LkState const& st, LkBotState& bs, Player* bot, Position const& from, Position const& to,
                  Position& out)
{
    Position const aim = HealAim(st, bot);
    float const reach = sPlayerbotAIConfig.HealDistance - HEAL_REACH_SLACK;
    FloorContext const ctx = FloorContextOf(bot);
    auto const holds = [&](Position const& spot)
    {
        return spot.GetExactDist2d(aim) <= reach && NearestTrap(st, spot) >= PLACE_FOUL_TIGHT &&
               FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx) && InSight(bot, spot, aim);
    };
    auto const take = [&](Position const& spot)
    {
        bs.healWaitFor = st.stepMs;
        bs.healWaitSpot = spot;
        out = spot;
        return true;
    };

    if (bs.healWaitFor == st.stepMs && holds(bs.healWaitSpot))
        return take(bs.healWaitSpot);

    if (holds(from))
        return take(from);

    bool found = false;
    float best = 0.0f;
    Position pick;
    auto const consider = [&](Position const& spot)
    {
        float const walked = from.GetExactDist2d(spot);
        if ((found && walked >= best) || !holds(spot))
            return;

        found = true;
        best = walked;
        pick = spot;
    };

    float const way = from.GetExactDist2d(to);
    for (float walked = WAIT_STEP; walked < way && !found; walked += WAIT_STEP)
        consider(Toward(from, to, walked));

    for (float r = WAIT_STEP; r <= WAIT_ASIDE && (!found || r < best); r += WAIT_STEP)
        for (int i = 0; i < WAIT_BEARINGS; ++i)
            consider(PointAt(from, i * 360.0f / WAIT_BEARINGS, r));

    return found && take(pick);
}

bool StaysBehind(LkState const& st, LkBotState& bs, Player* bot, bool forCircle, Position& seat)
{
    if (bs.waitLeftMs == st.stepMs)
        return false;

    bool const heals = st.holderWalks && IsLkHealer(bot);
    if (!heals && !forCircle)
    {
        bs.waitLeftMs = st.stepMs;
        return false;
    }

    Position const from = SeatAround(st, bot, st.middleFrom);
    Position spot = from;
    if (heals ? !HealWaitSpot(st, bs, bot, from, seat, spot) : NearestTrap(st, from) < PLACE_FOUL_TIGHT)
    {
        bs.waitLeftMs = st.stepMs;
        return false;
    }

    seat = spot;
    return true;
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

bool AtPile(LkState const& st, Position const& pos, float slack)
{
    Position const& pile = PlaceOf(st, RingLine::Inner).at;
    float const dx = pos.GetPositionX() - pile.GetPositionX();
    float const dy = pos.GetPositionY() - pile.GetPositionY();
    float const past = dx * std::cos(st.away) + dy * std::sin(st.away);
    if (past <= 0.0f)
        return pile.GetExactDist2d(pos) <= PILE_REACH + slack;

    return past <= PILE_PAST + slack && std::fabs(dy * std::cos(st.away) - dx * std::sin(st.away)) <= PILE_REACH + slack;
}

Position SpiralSpot(Position const& centre, uint8 seat, float spacing)
{
    float const index = static_cast<float>(seat);
    return PointAt(centre, index * SEAT_TURN_DEG, spacing * std::sqrt(index + 0.5f));
}

void UpdateRound(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    if (st.phase != IccLichKingPhaseId::One)
        return;

    uint8 row = st.step;
    TakeRow(st, row);
    ObjectGuid const trap = TakeNewTrap(st);
    uint8 const due = DueRow(boss->GetHealthPct());
    bool const late = boss->IsInCombat() && row < due && getMSTimeDiff(st.stepMs, now) >= WALK_STEP_MS;
    if (row < LAST_ROW && (trap || late))
    {
        RingPlace const outer = PlaceOf(st, RingLine::Outer);
        st.outerFrom = outer.at;
        st.middleFrom = PlaceOf(st, RingLine::Middle).at;
        ++row;
        TakeRow(st, row);
        st.holderWalks = PlaceOf(st, RingLine::Outer).stop != outer.stop;
        st.stepFor = trap;
        st.stepMs = now;
    }

    st.step = row;
    UpdatePlaces(st, bot);

    float const gap = boss->GetExactDist2d(PlaceOf(st, RingLine::Outer).at);
    st.himSettled = boss->IsInCombat() && gap <= (st.himSettled ? SETTLE_OUT : SETTLE_IN);

    Player* holder = PlayerOf(bot, st.holder);
    st.holderWalks = st.holderWalks && !st.himSettled && holder && holder->IsAlive() && st.freeTank != st.holder &&
                     getMSTimeDiff(st.stepMs, now) < HOLDER_WALK_MS;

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

bool CampSpot(LkState const& st, LkBotState& bs, Player* bot, Creature* boss, Position& out, std::string& note)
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

    bool const forCircle = place.stop + 1 == END_STOP && EndCircle(bot);
    if (forCircle && (bs.circleStop == place.stop || CircleOpen(st, bot)))
    {
        bs.circleStop = place.stop;
        out = SeatAround(st, bot, StopSpot(RingLine::Middle, END_STOP));
        note += " circle";
        return true;
    }

    out = SeatAround(st, bot, place.at);
    if (!InSight(bot, out, PlaceOf(st, RingLine::Outer).at) ||
        (IsLkHealer(bot) && !InSight(bot, out, AwayFrom(st, PlaceOf(st, RingLine::Inner).at, PILE_TANK))))
        out = place.at;

    if (StaysBehind(st, bs, bot, forCircle, out))
        note += " wait";
    else if (place.slid)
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

bool IsLkHolderBackward(PlayerbotAI* botAI, Position const& spot, bool backward)
{
    Creature* boss = nullptr;
    LkState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    return st && st->phase == IccLichKingPhaseId::One && st->holder == bot->GetGUID() &&
           st->freeTank != st->holder && boss->GetVictim() == bot &&
           OffDeg(bot->GetPosition(), spot, boss->GetPosition()) > (backward ? BACK_KEEP_DEG : BACK_FROM_DEG);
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
