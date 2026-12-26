/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GothikStands.h"
#include "Creature.h"
#include "GothikTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "Timer.h"

namespace NaxxGothik
{
namespace
{
constexpr Point HOLD = {2691.2f, -3387.0f};
constexpr float HOLD_TOLERANCE = 5.0f;
constexpr float GATE_REACH = 10.0f;

constexpr Point SOUTH_PLACE = {2695.0f, -3377.0f};
constexpr Point NORTH_PLACE = {2692.5f, -3358.0f};
constexpr float GATE_TOLERANCE = 2.0f;
constexpr float STAY_YARDS = 38.0f;
constexpr uint32 GATE_AHEAD_MS = 264000;

constexpr Point MAIN_GATE_PLACE = {2680.5f, -3369.0f};
constexpr Point OFF_GATE_PLACE = {2689.0f, -3367.0f};
constexpr Point MAIN_FIELD_PLACE = {2678.0f, -3400.0f};
constexpr Point OFF_FIELD_PLACE = {2693.0f, -3402.0f};
constexpr float FIELD_TOLERANCE = 3.0f;

constexpr float MARK_YARDS = 8.5f;
constexpr float MARK_AWAY = 11.0f;
constexpr float MARK_CLEAR = 13.0f;

constexpr uint32 TELEPORT_MS = 20000;
constexpr uint32 WAIT_AHEAD_MS = 6000;
constexpr float LAST_TELEPORT_PCT = 30.0f;

Creature* KnightWithin(Player* bot, float yards)
{
    if (PlayerbotAI::IsTank(bot))
        return nullptr;

    Unit* melee = StandsOff(bot) ? nullptr : GothikTarget(bot);
    Creature* knight = NearestTo(bot, ViewOf(bot).livingKnights,
                                 [&](Creature* each) { return IsOnOther(each, bot) && each != melee; });
    return knight && Distance(At(bot), At(knight)) <= yards ? knight : nullptr;
}

std::optional<Stand> RangedPlace(Player* bot)
{
    if (KnightWithin(bot, MARK_CLEAR))
        return std::nullopt;

    GothikState const& state = GothikStateOf(bot);
    if (IsDown(bot))
        return OnFloor(state.north ? NORTH_PLACE : SOUTH_PLACE, GATE_TOLERANCE);

    bool const heComesSoon = state.gateOpen && !state.pile && FightMs(bot) >= GATE_AHEAD_MS;
    return heComesSoon ? OnFloor(SOUTH_PLACE, GATE_TOLERANCE) : OnFloor(HOLD, HOLD_TOLERANCE);
}

std::optional<Stand> LandingWait(Player* bot)
{
    FightView const& view = ViewOf(bot);
    GothikState const& state = GothikStateOf(bot);
    if (!view.gateOpen || view.tanks.size() < 2 || SideTank(view, !state.deadSide) != bot || state.addsFirst ||
        view.boss->GetHealthPct() <= LAST_TELEPORT_PCT ||
        getMSTimeDiff(state.landedMs, getMSTime()) + WAIT_AHEAD_MS < TELEPORT_MS)
        return std::nullopt;

    return OnFloor(state.deadSide ? SOUTH_PLACE : NORTH_PLACE, GATE_TOLERANCE);
}

std::optional<Stand> TankPlace(Player* bot)
{
    if (IsDown(bot))
        return LandingWait(bot);

    bool const isMain = TankAt(ViewOf(bot).tanks, 0) == bot;
    if (GothikStateOf(bot).pile)
        return OnFloor(isMain ? MAIN_GATE_PLACE : OFF_GATE_PLACE);

    Unit* target = GothikTarget(bot);
    if (target && target->GetVictim() != bot)
        return std::nullopt;

    return OnFloor(isMain ? MAIN_FIELD_PLACE : OFF_FIELD_PLACE, FIELD_TOLERANCE);
}

char const* DutyOf(Player* bot)
{
    if (!PlayerbotAI::IsTank(bot))
        return PlayerbotAI::IsHeal(bot) ? "healer" : StandsOff(bot) ? "ranged" : "melee";

    FightView const& view = ViewOf(bot);
    bool const isMain = TankAt(view.tanks, 0) == bot;
    if (view.down)
        return isMain ? "living tank" : "dead tank";

    return isMain ? "riders" : "knights";
}
}

std::optional<Stand> WayBack(Player* bot)
{
    if (!InWaves(bot) || bot->GetPositionY() <= GATE_Y + (ViewOf(bot).gateOpen ? GATE_REACH : 0.0f))
        return std::nullopt;

    return OnFloor(HOLD, HOLD_TOLERANCE);
}

std::optional<Stand> KnightStep(Player* bot)
{
    Creature* knight = Fighting(bot) ? KnightWithin(bot, MARK_YARDS) : nullptr;
    if (!knight)
        return std::nullopt;

    return OnFloor(Ahead(At(knight), Bearing(At(knight), At(bot)), MARK_AWAY), 1.0f);
}

std::optional<Stand> Place(Player* bot)
{
    if (!Fighting(bot) || WayBack(bot) || KnightStep(bot))
        return std::nullopt;

    return Once(ViewOf(bot).place,
                [bot]
                {
                    return PlayerbotAI::IsTank(bot) ? TankPlace(bot)
                           : StandsOff(bot)         ? RangedPlace(bot)
                                                    : std::optional<Stand>();
                });
}

bool HoldsPlace(Player* bot) { return WayBack(bot) || KnightStep(bot) || Place(bot); }

void UpdateGatePlace(GothikState& state, Player* bot)
{
    Point const boss = At(ViewOf(bot).boss);
    float const now = Distance(boss, state.north ? NORTH_PLACE : SOUTH_PLACE);
    float const then = Distance(boss, state.north ? SOUTH_PLACE : NORTH_PLACE);
    if (now > STAY_YARDS && then < now)
        state.north = !state.north;
}

void NoteDuty(Player* bot)
{
    if (!RaidObs::Active())
        return;

    NoteDerived(bot, "gothik.duty", DutyOf(bot));
    NoteDerived(bot, "gothik.side", OnDeadSide(bot) ? "dead" : "living");
}
}
