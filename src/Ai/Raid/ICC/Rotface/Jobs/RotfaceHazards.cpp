/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceHazards.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RotfaceCarriers.h"
#include "RotfaceKite.h"
#include "RotfacePlaces.h"
#include "RotfaceStands.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccRotface
{
namespace
{
constexpr float DODGE_TIGHT = 0.75f;
constexpr float DODGE_SWEEP_RADIUS = 30.0f;
constexpr float DODGE_STEP = 2.0f;
constexpr float DODGE_ANGLE = PI_F / 8.0f;
constexpr float KEEP_IN_STEP = 1.0f;
constexpr float KEEP_IN_ANGLE = PI_F / 16.0f;
constexpr uint32 URGENT_MARK_MS = 2500;
constexpr int32 URGENT_WARNING_MS = 1500;
constexpr float MELEE_KEEP = 9.0f;
constexpr float DODGE_STAY_RADIUS = 12.0f;
constexpr float KITE_KEEP_OUT = RF_PLACE_OUT + RF_RADIATING_RADIUS + 1.0f;
constexpr float BURST_CLEAR = 12.5f;
constexpr float KITE_OOZE_CLEAR = RF_RADIATING_RADIUS + 1.0f;
constexpr float REACH_STEP_DEG = 20.0f;
constexpr int32 REACH_TRIES = 7;
constexpr char const* KIND_BURST = "burst";
constexpr char const* KIND_FLOOD = "flood";
constexpr char const* KIND_MARK = "mark";

struct HazardMemo
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, std::vector<Hazard>> hazards;
};

bool LiveMarks(RfState const& st, uint32 now)
{
    return std::any_of(st.marks.begin(), st.marks.end(),
                       [now](Mark const& mark) { return static_cast<int32>(mark.landsMs - now) > 0; });
}

bool IsMeleeDuty(Player* bot, RfState const& st)
{
    return !IsKiterBot(bot, st) &&
           (bot->GetGUID() == st.holder ||
            (IsRaidDpsBot(bot) && !PlayerbotAI::IsRanged(bot) && !IsCarrierBot(bot, st)));
}

std::vector<Creature*> Chasers(Player* bot, RfState const& st)
{
    Creature* kited = nullptr;
    if (!IsKiterBot(bot, st) || ModeOf(bot, st, kited) != KiteMode::Run)
        return {};

    return TowedOozes(bot, st);
}

bool CarrierWalksOut(PlayerbotAI* botAI, Hazard const& mark)
{
    Player* bot = botAI->GetBot();
    Position to;
    float const speed = bot->GetSpeed(MOVE_RUN);
    if (speed <= 0.0f || !GetRfCarrierWalk(botAI, to))
        return false;

    float const length = bot->GetExactDist2d(to);
    if (length <= 0.0f)
        return false;

    float const ux = (to.GetPositionX() - bot->GetPositionX()) / length;
    float const uy = (to.GetPositionY() - bot->GetPositionY()) / length;
    float const cx = bot->GetPositionX() - mark.at.GetPositionX();
    float const cy = bot->GetPositionY() - mark.at.GetPositionY();
    float const reach = mark.radius + DODGE_TRIGGER;
    float const along = ux * cx + uy * cy;
    float const exit = -along + std::sqrt(std::max(0.0f, along * along - (cx * cx + cy * cy - reach * reach)));
    return exit <= length && exit / speed * IN_MILLISECONDS < mark.leftMs - static_cast<int32>(URGENT_MARK_MS);
}

std::vector<Position> FirstSpotsToClear(Player* bot, RfState const& st, Creature* boss)
{
    std::vector<Position> spots;
    if (IsKiterBot(bot, st))
        return spots;

    std::vector<Player*> const members = MembersOnMap(bot);
    for (Player* carrier : members)
        if (carrier != bot && IsFirstCarrier(st, carrier, boss, members))
        {
            auto const latched = st.firstSpots.find(carrier->GetGUID());
            spots.push_back(latched != st.firstSpots.end() ? latched->second : carrier->GetPosition());
        }

    return spots;
}

bool FindWalkToPlace(PlayerbotAI* botAI, std::vector<Hazard> const& hazards, bool flooded, Position& spot)
{
    Player* bot = botAI->GetBot();
    Stand const* stand = HeldStand(botAI);
    if (!stand || (stand->kind != StandKind::Inner && stand->kind != StandKind::Outer) ||
        !GetRfStandWalk(botAI, spot) || !IsRfDodgeSpotClear(botAI, spot))
        return false;

    return std::none_of(hazards.begin(), hazards.end(),
                        [&](Hazard const& hazard)
                        {
                            return !(flooded && hazard.kind == KIND_FLOOD) &&
                                   hazard.at.GetExactDist2d(bot) >= hazard.radius + DODGE_TRIGGER &&
                                   SegmentCrossesCircle(bot->GetPosition(), spot, {hazard.at, hazard.radius});
                        });
}
}

bool ClearOfSpray(RfState const& st, Creature* boss, float x, float y, float margin)
{
    if (!st.spray)
        return true;

    float const dx = x - boss->GetPositionX();
    float const dy = y - boss->GetPositionY();
    float const distance = std::sqrt(dx * dx + dy * dy);
    if (distance < RF_SPRAY_BOUNDARY + margin)
        return false;

    float off = std::atan2(dy, dx) - st.sprayAxis;
    off = std::fabs(Position::NormalizeOrientation(off));
    if (off > PI_F)
        off = 2.0f * PI_F - off;

    float const half = RF_SPRAY_ARC_DEG * PI_F / 360.0f;
    return off >= half + std::asin(std::min(1.0f, margin / distance));
}

std::vector<Hazard> HazardsFor(PlayerbotAI* botAI, RfState const& st)
{
    thread_local HazardMemo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (memo.instance != bot->GetInstanceId() || memo.ms != now)
    {
        memo.instance = bot->GetInstanceId();
        memo.ms = now;
        memo.hazards.clear();
    }

    auto const cached = memo.hazards.find(bot->GetGUID());
    if (cached != memo.hazards.end())
        return cached->second;

    std::vector<Hazard>& hazards = memo.hazards[bot->GetGUID()];
    for (Mark const& mark : st.marks)
    {
        int32 const left = static_cast<int32>(mark.landsMs - now);
        if (left > 0)
            hazards.push_back({mark.at, RF_MARK_RADIUS, KIND_MARK, left < static_cast<int32>(URGENT_MARK_MS), left});
    }

    for (Position const& puddle : st.sticky)
        hazards.push_back({puddle, RF_STICKY_RADIUS, "sticky", true});

    bool const kiter = IsKiterBot(bot, st);
    bool const carrier = IsCarrierBot(bot, st);
    Creature* boss = carrier && !kiter ? RotfaceUnit(bot) : nullptr;
    Creature* towed = nullptr;
    if ((!kiter || ModeOf(bot, st, towed) != KiteMode::Run) && !(boss && CarrierWades(bot, st, boss)))
        for (Wet const& wet : st.wet)
        {
            bool const urgent = wet.flooding || wet.warningLeftMs < URGENT_WARNING_MS;
            hazards.push_back({wet.at, RF_FLOOD_RADIUS, KIND_FLOOD, urgent});
        }

    bool const gassed = std::find(st.gasCarriers.begin(), st.gasCarriers.end(), bot->GetGUID()) != st.gasCarriers.end();
    if (!gassed)
        for (ObjectGuid const& guid : st.gasCarriers)
            if (Player* carrier = ObjectAccessor::FindPlayer(guid))
                if (IccSameInstance(bot, carrier))
                    hazards.push_back({carrier->GetPosition(), RF_VILE_GAS_RADIUS, "gas", true});

    bool const wantsOozes = kiter || carrier;
    for (Creature* ooze : Resolve(bot, st.bigOozes))
    {
        if (ooze->FindCurrentSpellBySpellId(SPELL_RF_UNSTABLE_OOZE_EXPLOSION))
            hazards.push_back({ooze->GetPosition(), BURST_CLEAR, KIND_BURST, true});
        else if (!wantsOozes)
            hazards.push_back({ooze->GetPosition(), RF_RADIATING_RADIUS, "ooze", false});
    }

    if (!wantsOozes)
        for (Creature* ooze : Resolve(bot, st.littleOozes))
            hazards.push_back({ooze->GetPosition(), RF_RADIATING_RADIUS, "little", false});

    if (boss && Infected(bot, boss))
        for (Creature* ooze : StrayLittleOozes(bot, st))
            hazards.push_back({ooze->GetPosition(), RF_STRAY_CLEAR, "stray", false});

    return hazards;
}

char const* GetRfHazardKind(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    RfState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive())
        return nullptr;

    if (!ClearOfSpray(*st, boss, bot->GetPositionX(), bot->GetPositionY(), DODGE_TRIGGER))
        return "spray";

    std::vector<Hazard> const hazards = HazardsFor(botAI, *st);
    for (Hazard const& hazard : hazards)
        if (hazard.at.GetExactDist2d(bot) < hazard.radius + DODGE_TRIGGER &&
            !(hazard.kind == KIND_MARK && !hazard.urgent && CarrierWalksOut(botAI, hazard)))
            return hazard.kind;

    return nullptr;
}

bool FindRfDodgeSpot(PlayerbotAI* botAI, Dodge& dodge)
{
    Creature* boss = nullptr;
    RfState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st)
        return false;

    std::vector<Hazard> const& hazards = HazardsFor(botAI, *st);
    Position const from = bot->GetPosition();
    bool const sprayed = !ClearOfSpray(*st, boss, from.GetPositionX(), from.GetPositionY(), DODGE_TRIGGER);

    dodge.interrupt = sprayed;
    bool burst = false;
    bool flooding = false;
    bool flooded = false;
    std::vector<HazardCircle> crossing;
    std::vector<HazardCircle> crossingLanded;
    for (Hazard const& hazard : hazards)
    {
        bool const inside = hazard.at.GetExactDist2d(from) < hazard.radius + DODGE_TRIGGER;
        dodge.interrupt = dodge.interrupt || (inside && hazard.urgent);
        burst = burst || (inside && hazard.kind == KIND_BURST);
        flooded = flooded || (inside && hazard.kind == KIND_FLOOD);
        flooding = flooding || (inside && hazard.urgent && hazard.kind == KIND_FLOOD);
        if (inside)
            continue;

        crossing.emplace_back(hazard.at, hazard.radius);
        if (hazard.kind != KIND_MARK || hazard.urgent)
            crossingLanded.emplace_back(hazard.at, hazard.radius);
    }

    if (FindWalkToPlace(botAI, hazards, flooded, dodge.spot))
    {
        dodge.branch = "place";
        return true;
    }

    std::vector<Creature*> const chasers = Chasers(bot, *st);
    for (Creature* ooze : chasers)
        if (ooze->GetExactDist2d(from) >= KITE_OOZE_CLEAR)
        {
            crossing.emplace_back(ooze->GetPosition(), KITE_OOZE_CLEAR);
            crossingLanded.emplace_back(ooze->GetPosition(), KITE_OOZE_CLEAR);
        }

    bool const melee = IsMeleeDuty(bot, *st);
    bool const kiter = IsKiterBot(bot, *st);
    bool const gasOut = !flooding && KeepsOutOfVileGasPick(botAI, boss);
    bool const gasIn = melee && IcecrownHelpers::IsHeroic(bot);
    HazardCircle const gasPick = VileGasPickCircle(bot, boss);
    float const keepIn = VileGasKeepIn(bot, boss);
    Creature* towed = kiter ? DutyOoze(bot, *st) : nullptr;
    bool const keepOut = kiter && (burst || !chasers.empty() || (towed && towed->GetVictim() == bot));
    Position anchor;
    Position const* preferNear = nullptr;
    if (melee)
    {
        anchor = boss->GetPosition();
        preferNear = &anchor;
    }
    else if (Stand const* stand = HeldStand(botAI))
    {
        anchor = stand->spot;
        preferNear = &anchor;
    }

    std::vector<Position> const firstSpots = FirstSpotsToClear(bot, *st, boss);
    bool const mayStay = !flooded && st->places.count(bot->GetGUID());
    RfPlacing const placing(*st, bot, boss, mayStay ? MembersOnMap(bot) : std::vector<Player*>());
    HazardSweepCache sweep;
    HazardSweepCache fineSweep;
    auto const findSpot = [&](float margin, bool keepMelee, bool checkWalk, bool keepGas, bool keepGasIn,
                              bool keepFirst, bool stays)
    {
        std::vector<HazardCircle> circles;
        circles.reserve(hazards.size() + chasers.size() + firstSpots.size() + 1);
        for (Hazard const& hazard : hazards)
            circles.emplace_back(hazard.at, hazard.radius + margin);
        for (Creature* ooze : chasers)
            circles.emplace_back(ooze->GetPosition(), KITE_OOZE_CLEAR + margin);
        if (keepFirst)
            for (Position const& at : firstSpots)
                circles.emplace_back(at, RF_FIRST_CURE_CLEAR + margin);

        if (circles.empty())
            circles.emplace_back(from, 1.0f);

        auto const accept = [&](float x, float y)
        {
            Position const to(x, y, from.GetPositionZ());
            float const out = to.GetExactDist2d(ICC_RF_CENTER);
            if (out > RF_ROOM_RADIUS || (keepOut && out < KITE_KEEP_OUT) ||
                !ClearOfSpray(*st, boss, x, y, SPRAY_MARGIN))
                return false;

            if (keepMelee && boss->GetExactDist2d(x, y) > MELEE_KEEP)
                return false;

            if (keepGas && SegmentCrossesCircle(from, to, gasPick))
                return false;

            if (keepGasIn && boss->GetExactDist2d(x, y) > keepIn)
                return false;

            std::vector<HazardCircle> const& walked = keepGasIn ? crossingLanded : crossing;
            return (!checkWalk || std::none_of(walked.begin(), walked.end(), [&](HazardCircle const& circle)
                                               { return SegmentCrossesCircle(from, to, circle); })) &&
                   (!stays || placing.Stays(bot, to));
        };

        if (keepGasIn)
            return FindNearestPositionClearOfHazards(
                bot, circles, std::min(DODGE_SWEEP_RADIUS, boss->GetExactDist2d(from) + keepIn), KEEP_IN_STEP,
                KEEP_IN_ANGLE, preferNear, accept, &fineSweep);

        return FindNearestPositionClearOfHazards(bot, circles, stays ? DODGE_STAY_RADIUS : DODGE_SWEEP_RADIUS,
                                                 DODGE_STEP, DODGE_ANGLE, preferNear, accept, &sweep);
    };

    struct Attempt
    {
        float margin;
        bool keepMelee;
        bool checkWalk;
        bool keepGas;
        bool keepGasIn;
        bool stays;
        char const* branch;
    };
    Attempt const attempts[] = {
        {DODGE_MARGIN, false, true, false, false, true, "stay"},
        {DODGE_MARGIN, true, true, false, false, false, "move"},
        {DODGE_MARGIN, false, true, true, false, false, "out"},
        {DODGE_MARGIN, false, true, false, true, false, "in"},
        {DODGE_TIGHT, false, true, false, true, false, "in"},
        {DODGE_MARGIN, false, true, false, false, false, "move"},
        {DODGE_TIGHT, false, true, false, false, false, "tight"},
        {DODGE_TIGHT, false, false, false, false, false, "cross"},
    };

    for (bool const keepFirst : {true, false})
    {
        if (keepFirst && firstSpots.empty())
            continue;

        for (Attempt const& attempt : attempts)
        {
            if ((attempt.keepMelee && !melee) || (attempt.keepGas && !gasOut) || (attempt.keepGasIn && !gasIn) ||
                (attempt.stays && !mayStay) || (keepFirst && !attempt.checkWalk))
                continue;

            dodge.spot = findSpot(attempt.margin, attempt.keepMelee, attempt.checkWalk, attempt.keepGas,
                                  attempt.keepGasIn, keepFirst, attempt.stays);
            if (dodge.spot != Position())
            {
                dodge.branch = attempt.branch;
                dodge.stays = attempt.stays;
                return true;
            }
        }
    }

    return false;
}

bool FindReachSpot(PlayerbotAI* botAI, RfState const& st, Creature* boss, Player* target, float reach, Position& spot)
{
    std::vector<Hazard> const& hazards = HazardsFor(botAI, st);
    float const base = target->GetAngle(botAI->GetBot());
    for (int32 tried = 0; tried < REACH_TRIES; ++tried)
    {
        float const swing =
            static_cast<float>((tried + 1) / 2) * (tried % 2 ? 1.0f : -1.0f) * REACH_STEP_DEG * PI_F / 180.0f;
        Position const at(target->GetPositionX() + reach * std::cos(base + swing),
                          target->GetPositionY() + reach * std::sin(base + swing), ICC_RF_CENTER.GetPositionZ());
        if (at.GetExactDist2d(ICC_RF_CENTER) > RF_ROOM_RADIUS ||
            !ClearOfSpray(st, boss, at.GetPositionX(), at.GetPositionY(), SPRAY_MARGIN) ||
            std::any_of(hazards.begin(), hazards.end(), [&at](Hazard const& hazard)
                        { return hazard.at.GetExactDist2d(at) < hazard.radius + DODGE_MARGIN; }))
            continue;

        spot = at;
        return true;
    }

    return false;
}

bool IsRfDodgeSpotClear(PlayerbotAI* botAI, Position const& spot)
{
    Creature* boss = nullptr;
    RfState const* st = LiveState(botAI, &boss);
    if (!st || !ClearOfSpray(*st, boss, spot.GetPositionX(), spot.GetPositionY(), DODGE_TRIGGER))
        return false;

    std::vector<Hazard> const& hazards = HazardsFor(botAI, *st);
    std::vector<Creature*> const chasers = Chasers(botAI->GetBot(), *st);
    return std::none_of(hazards.begin(), hazards.end(), [&spot](Hazard const& hazard)
                        { return hazard.at.GetExactDist2d(spot) < hazard.radius + DODGE_TIGHT; }) &&
           std::none_of(chasers.begin(), chasers.end(),
                        [&spot](Creature* ooze) { return ooze->GetExactDist2d(spot) < KITE_OOZE_CLEAR; });
}

bool IsRfHazardHeld(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    return st && (st->spray || LiveMarks(*st, getMSTime()));
}
}
