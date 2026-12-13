/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MarrowgarStands.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "MarrowgarColdflame.h"
#include "MarrowgarTargets.h"
#include "Playerbots.h"
#include "RaidObs.h"

namespace IccMarrowgar
{
namespace
{
constexpr float BOSS_HOLD_DRIFT = 3.0f;
constexpr float RECENTRE_START = 8.0f;
constexpr float RECENTRE_DONE = 5.0f;
constexpr float RECENTRE_PULL = 18.0f;
constexpr uint32 RECENTRE_MAX_PULLS = 3;
constexpr int32 RECENTRE_LEAD_MS = 5000;
constexpr uint32 ENGAGE_WINDOW = 1;
constexpr float ROUND_CLEAR = 12.0f;
constexpr float ROUND_RADIUS = 13.5f;
constexpr float ROUND_STEP = 30.0f * DEG;
constexpr std::array<float, 3> ROUND_STEPS = {ROUND_STEP, 60.0f * DEG, 90.0f * DEG};
constexpr float ROUND_SIDE = 45.0f * DEG;
constexpr float ROUND_FLOOR_TOLERANCE = LM_STAND_PARK;
constexpr float STAND_RELATCH = 2.0f;
constexpr float STAND_FLOOR_TOLERANCE = 3.0f;
constexpr int32 TOGETHER_LEAD_MS = 2000;
constexpr float TANKS_APART = 4.0f;
constexpr float TANKS_BESIDE = 3.0f;
static_assert(LM_TANK_STACK_OFFSET + LM_STAND_PARK <= TANKS_BESIDE && TANKS_BESIDE < TANKS_APART,
              "an off-tank parked beside the main tank ends its wait");
constexpr float TANK_WALK_STEP = 1.0f;
constexpr int32 TANK_WALK_TURNS = 4;
constexpr float TANK_WALK_TURN = static_cast<float>(M_PI) / 2.0f / TANK_WALK_TURNS;

char const* StandName(StandKind kind)
{
    switch (kind)
    {
        case StandKind::Tank:
            return "tank";
        case StandKind::Pull:
            return "pull";
        case StandKind::Round:
            return "round";
        case StandKind::OffTank:
            return "offtank";
        case StandKind::Inner:
            return "inner";
        case StandKind::Bait:
            return "bait";
        case StandKind::Anchor:
            return "anchor";
        default:
            return "stack";
    }
}

bool IsStormStand(StandKind kind) { return kind == StandKind::Anchor || kind == StandKind::Stack; }

bool IsTankStand(StandKind kind)
{
    return kind == StandKind::Tank || kind == StandKind::Pull || kind == StandKind::Round || kind == StandKind::OffTank;
}

Position const& AnchorSpot(uint8 slot)
{
    switch (slot)
    {
        case 2:
            return ICC_LM_STORM_ANCHOR_60;
        case 3:
            return ICC_LM_STORM_ANCHOR_300;
        default:
            return ICC_LM_STORM_ANCHOR_180;
    }
}

bool IsMainTankStand(StandKind kind)
{
    return kind == StandKind::Tank || kind == StandKind::Pull || kind == StandKind::Round;
}

bool PullFits(LmState const& state, uint32 now)
{
    return state.sliceWindow <= ENGAGE_WINDOW || UntilMs(state.sliceOpenMs, now) >= RECENTRE_LEAD_MS;
}

bool WalkBackTogether(LmState const& state, Creature* boss, uint32 now)
{
    return state.sliceArmed && UntilMs(state.sliceOpenMs, now) <= TOGETHER_LEAD_MS &&
           boss->GetExactDist2d(ICC_LM_BOSS_SPOT) <= RECENTRE_START;
}

enum class TankWalkKind : uint8
{
    Full,
    Short,
    Held
};

char const* TankWalkName(TankWalkKind kind)
{
    switch (kind)
    {
        case TankWalkKind::Full:
            return "full";
        case TankWalkKind::Short:
            return "short";
        default:
            return "held";
    }
}

TankWalkKind FindTankWalk(Player* bot, Position const& target, std::vector<Position> const& circles, Position& spot)
{
    float const clearance = LM_DODGE_TRIGGER + LM_STAND_PARK;
    if (ClearOf(target, circles, clearance))
    {
        spot = target;
        return TankWalkKind::Full;
    }

    Position const from = bot->GetPosition();
    float const back = target.GetAngle(&from);
    float const reach = target.GetExactDist2d(from) - LM_STAND_UNPARK;
    for (float radius = TANK_WALK_STEP; radius <= reach; radius += TANK_WALK_STEP)
    {
        for (int32 turn = 0; turn <= 2 * TANK_WALK_TURNS; ++turn)
        {
            float const side = turn % 2 ? 1.0f : -1.0f;
            float const angle = back + side * static_cast<float>((turn + 1) / 2) * TANK_WALK_TURN;
            Position const point = Offset(target, angle, radius);
            if (!ClearOf(point, circles, clearance))
                continue;

            Position const floor = EncounterHelpers::ValidateFloorPoint(bot, point);
            if (!ClearOf(floor, circles, clearance))
                continue;

            spot = floor;
            return TankWalkKind::Short;
        }
    }

    return TankWalkKind::Held;
}

Player* NearestOffTank(LmState const& state, Player* mainTank)
{
    Player* nearest = nullptr;
    ForEachMember(mainTank,
                  [&](Player* member)
                  {
                      if (member == mainTank || !member->IsAlive() || member->HasAura(SPELL_LM_IMPALED))
                          return;

                      bool const offTank = GET_PLAYERBOT_AI(member)
                                               ? DutyOf(state, member->GetGUID()) ==
                                                     static_cast<uint8>(IccLmDuty::OffTank)
                                               : PlayerbotAI::IsTank(member);
                      if (offTank &&
                          (!nearest || mainTank->GetExactDist2d(member) < mainTank->GetExactDist2d(nearest)))
                          nearest = member;
                  });
    return nearest;
}

bool WaitsForOffTank(LmState const& state, Player* bot, Creature* boss, uint32 now, Stand const& stand)
{
    if (stand.parked || !WalkBackTogether(state, boss, now))
        return false;

    Player* offTank = NearestOffTank(state, bot);
    if (!offTank)
        return false;

    if (bot->GetExactDist2d(offTank) <= (stand.waiting ? TANKS_BESIDE : TANKS_APART))
        return false;

    auto const beside = state.stands.find(offTank->GetGUID());
    bool const standing =
        beside != state.stands.end() && beside->second.held && beside->second.kind == StandKind::OffTank;
    if (standing && beside->second.parked)
        return false;

    Position walk;
    return FindTankWalk(offTank, standing ? beside->second.spot : bot->GetPosition(), state.circles, walk) !=
           TankWalkKind::Held;
}

void StartPull(LmState& state, Player* bot, Position const& from)
{
    float const away = from.GetAngle(&ICC_LM_BOSS_SPOT);
    state.pull = EncounterHelpers::ValidateFloorPoint(bot, Offset(ICC_LM_BOSS_SPOT, away, RECENTRE_PULL));
    state.pulling = true;
    ++state.pulls;
}

void RoundHim(LmState const& state, Player* bot, Creature* boss, StandKind& kind, Position& raw)
{
    Position const him = boss->GetPosition();
    Position const from = bot->GetPosition();
    float const mine = him.GetAngle(&from);
    float const turn = Position::NormalizeOrientation(him.GetAngle(&raw) - mine + static_cast<float>(M_PI)) -
                       static_cast<float>(M_PI);
    if (std::fabs(turn) <= ROUND_SIDE || !EncounterHelpers::SegmentCrossesCircle(from, raw, {him, ROUND_CLEAR}))
        return;

    kind = StandKind::Round;
    Position fallback = from;
    bool onFloor = false;
    for (float const step : ROUND_STEPS)
    {
        float const angle = std::min(std::fabs(turn), step);
        float const radius = ROUND_RADIUS * std::cos(ROUND_STEP / 2.0f) / std::cos(std::max(angle, ROUND_STEP) / 2.0f);
        Position const point = Offset(him, mine + std::copysign(angle, turn), radius);
        Position const floor = EncounterHelpers::ValidateFloorPoint(bot, point);
        if (floor.GetExactDist2d(point) <= ROUND_FLOOR_TOLERANCE &&
            std::fabs(floor.GetPositionZ() - point.GetPositionZ()) <= STAND_FLOOR_TOLERANCE)
        {
            if (ClearOf(floor, state.circles, LM_DODGE_TRIGGER + LM_STAND_PARK))
            {
                raw = point;
                return;
            }

            if (!onFloor)
                fallback = point;
            onFloor = true;
        }

        if (angle < step)
            break;
    }

    raw = fallback;
}

void MainTankSpot(LmState& state, Player* bot, Creature* boss, uint32 now, StandKind& kind, Position& raw)
{
    if (state.recentreDue)
    {
        state.recentreDue = false;
        Position const at = boss->GetPosition();
        if (!state.pulling && at.GetExactDist2d(ICC_LM_BOSS_SPOT) > RECENTRE_START && PullFits(state, now))
            StartPull(state, bot, at);
    }
    else if (BossSettled(state, now) && !boss->HasUnitState(UNIT_STATE_CASTING) && boss->GetVictim() == bot)
    {
        float const off = state.bossLast.GetExactDist2d(ICC_LM_BOSS_SPOT);
        auto const parked = state.stands.find(bot->GetGUID());
        bool const atPull = state.pulling && parked != state.stands.end() && parked->second.kind == StandKind::Pull &&
                            parked->second.parked;
        if (state.pulling && (off <= RECENTRE_START || atPull))
            state.pulling = false;
        if (off <= RECENTRE_DONE)
            state.pulls = 0;

        if (!state.pulling && off > RECENTRE_START && state.pulls < RECENTRE_MAX_PULLS && PullFits(state, now))
            StartPull(state, bot, state.bossLast);
    }

    kind = state.pulling ? StandKind::Pull : StandKind::Tank;
    raw = state.pulling ? state.pull : ICC_LM_TANK_SPOT;
    RoundHim(state, bot, boss, kind, raw);
}

Position OffTankBeside(LmState const& state, Player* mainTank, Creature* boss, uint32 now)
{
    auto const walk = state.stands.find(mainTank->GetGUID());
    if (!state.sliceArmed || UntilMs(state.sliceOpenMs, now) <= 0 || WalkBackTogether(state, boss, now) ||
        walk == state.stands.end() ||
        !walk->second.held || walk->second.parked || !IsTankStand(walk->second.kind) ||
        !ClearOf(walk->second.spot, state.circles, LM_DODGE_TRIGGER + LM_STAND_PARK))
        return mainTank->GetPosition();

    return walk->second.spot;
}

bool StandBoss(LmState const& state, ObjectGuid guid, StandKind kind, Creature* boss, uint32 now, Position& from)
{
    if (BossSettled(state, now))
    {
        from = state.bossLast;
        return true;
    }

    auto const held = state.stands.find(guid);
    if (held == state.stands.end() || !held->second.held || held->second.kind != kind ||
        boss->GetExactDist2d(held->second.boss) > BOSS_HOLD_DRIFT)
        return false;

    from = held->second.boss;
    return true;
}

bool DesiredStand(LmState& state, PlayerbotAI* botAI, Creature* boss, IccLmPhase phase, uint32 now, StandKind& kind,
                  Position& raw, Position& from)
{
    Player* bot = botAI->GetBot();
    if (bot->HasAura(SPELL_LM_IMPALED))
        return false;

    ObjectGuid const guid = bot->GetGUID();
    bool const storm = phase != IccLmPhase::Normal;
    if (uint8 const slot = AnchorOf(state, guid); storm && slot)
    {
        kind = StandKind::Anchor;
        raw = AnchorSpot(slot);
        return true;
    }

    if (Unit* pick = GetLmTarget(botAI); pick && pick != boss)
        return false;

    if (storm)
    {
        int32 const index = IndexOf(state.stack, guid);
        if (index < 0)
            return false;

        float const step = 2.0f * static_cast<float>(M_PI) / std::max<size_t>(state.stack.size(), 1);
        kind = StandKind::Stack;
        raw = Offset(ICC_LM_STORM_STACK, step * index, LM_STACK_SLOT_RADIUS);
        return true;
    }

    switch (static_cast<IccLmDuty>(DutyOf(state, guid)))
    {
        case IccLmDuty::MainTank:
            if (boss->GetVictim() && boss->GetVictim() != bot)
                return false;

            MainTankSpot(state, bot, boss, now, kind, raw);
            return true;
        case IccLmDuty::OffTank:
        {
            Player* mainTank = GetMainTank(bot);
            int32 const index = IndexOf(state.offTanks, guid);
            if (!mainTank || mainTank == bot || index < 0)
                return false;

            Position const beside = OffTankBeside(state, mainTank, boss, now);
            float const across = beside.GetAngle(boss) + static_cast<float>(M_PI) / 2.0f;
            float const side = index % 2 ? -1.0f : 1.0f;
            float const distance = index < 2 ? LM_TANK_STACK_OFFSET : 1.75f * LM_TANK_STACK_OFFSET;
            kind = StandKind::OffTank;
            raw = Offset(beside, across, side * distance);
            return true;
        }
        case IccLmDuty::Inner:
        {
            int32 const index = IndexOf(state.inner, guid);
            if (index < 0 || !StandBoss(state, guid, StandKind::Inner, boss, now, from))
                return false;

            size_t const count = state.inner.size();
            float const share = count > 1 ? static_cast<float>(index) / static_cast<float>(count - 1) - 0.5f : 0.0f;
            kind = StandKind::Inner;
            raw = Offset(from, ICC_LM_TANK_SPOT.GetAngle(&from) + share * LM_INNER_ARC_DEG * DEG, LM_INNER_RADIUS);
            return true;
        }
        case IccLmDuty::Bait:
        {
            int32 const index = IndexOf(state.baits, guid);
            if (index < 0 || !StandBoss(state, guid, StandKind::Bait, boss, now, from))
                return false;

            kind = StandKind::Bait;
            raw = BaitSlot(from, static_cast<size_t>(index));
            return true;
        }
        default:
            return false;
    }
}

void NoteWalk(Player* bot, char const* value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "lm.walk", value);
}

bool TankWalk(Player* bot, Stand const& stand, std::vector<Position> const& circles, Position& spot)
{
    TankWalkKind const kind = FindTankWalk(bot, stand.spot, circles, spot);
    NoteWalk(bot, TankWalkName(kind));
    return kind != TankWalkKind::Held;
}

Stand const* HeldStand(PlayerbotAI* botAI)
{
    LmState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    Player* bot = botAI->GetBot();

    auto const itr = state->stands.find(bot->GetGUID());
    return itr != state->stands.end() && itr->second.held ? &itr->second : nullptr;
}
}

void ReleaseStand(Player* bot, Stand& stand)
{
    stand.held = false;
    stand.waiting = false;
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "lm.stand", "none");
}

void UpdateStand(LmState& state, PlayerbotAI* botAI, Creature* boss, IccLmPhase phase, uint32 now)
{
    Player* bot = botAI->GetBot();
    Stand& stand = state.stands[bot->GetGUID()];

    StandKind kind = StandKind::Tank;
    Position raw;
    Position from;
    if (!DesiredStand(state, botAI, boss, phase, now, kind, raw, from))
    {
        ReleaseStand(bot, stand);
        return;
    }

    if (!stand.held || stand.kind != kind || stand.raw.GetExactDist2d(raw) > STAND_RELATCH)
    {
        Position const floor = EncounterHelpers::ValidateFloorPoint(bot, raw);
        stand.raw = raw;
        stand.boss = from;
        stand.spot = floor.GetExactDist(raw) <= STAND_FLOOR_TOLERANCE ? floor : raw;
        stand.kind = kind;
        stand.held = true;
        stand.parked = false;
    }

    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= LM_STAND_UNPARK : distance <= LM_STAND_PARK;
    stand.waiting = IsMainTankStand(kind) && WaitsForOffTank(state, bot, boss, now, stand);

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "lm.stand", StandName(kind));
}

bool IccLmHoldsStand(PlayerbotAI* botAI) { return HeldStand(botAI) != nullptr; }

bool IccLmHoldsTankStand(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && IsTankStand(stand->kind);
}

bool IccLmTankWaits(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && stand->waiting;
}

bool IccLmHoldsRaidStand(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && !IsTankStand(stand->kind) && !IsStormStand(stand->kind);
}

bool IccLmHoldsStormStand(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && IsStormStand(stand->kind);
}

bool GetLmStandSpot(PlayerbotAI* botAI, Position& spot)
{
    Stand const* stand = HeldStand(botAI);
    if (!stand)
        return false;

    spot = stand->spot;
    return true;
}

bool GetLmStandWalk(PlayerbotAI* botAI, Position& spot)
{
    Stand const* stand = HeldStand(botAI);
    if (!stand)
        return false;

    Player* bot = botAI->GetBot();
    bool const tank = IsTankStand(stand->kind);
    if (stand->parked)
    {
        if (tank)
            NoteWalk(bot, "none");
        return false;
    }

    if (tank && stand->waiting)
    {
        NoteWalk(bot, "wait");
        spot = bot->GetPosition();
        return bot->isMoving();
    }

    std::vector<Position> circles;
    GetLmColdflame(botAI, circles);
    if (tank)
        return TankWalk(bot, *stand, circles, spot);

    if (!ClearOf(stand->spot, circles, LM_DODGE_TRIGGER + LM_STAND_PARK))
        return false;
    for (Position const& circle : circles)
        if (EncounterHelpers::SegmentCrossesCircle(bot->GetPosition(), stand->spot, {circle, LM_DODGE_TRIGGER}))
            return false;

    spot = stand->spot;
    return true;
}
}
