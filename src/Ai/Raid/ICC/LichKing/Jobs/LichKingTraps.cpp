/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingTraps.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <vector>

#include "Creature.h"
#include "LichKingRound.h"
#include "LichKingSight.h"
#include "LichKingWalks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Spell.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr float TRAP_TRIGGER = 5.0f;
constexpr float TRAP_SEGMENT = 3.5f;
constexpr float TRAP_GUARD = 12.0f;
constexpr float TRAP_SWEEP = 25.0f;
constexpr float RELATCH_SWEEP_STEP = 1.5f;
constexpr float RELATCH_SWEEP_MAX = 18.0f;
constexpr int RELATCH_SWEEP_ANGLES = 16;
constexpr float HOLDER_PILE_SLACK = 3.0f;
constexpr uint32 TRAP_ARMS_MS = 5000;
constexpr uint32 TRAP_ARMS_SLACK_MS = 700;
constexpr float LEAVE_SPEED = 4.5f;
constexpr float WAY_STEP = 1.0f;
constexpr float WAY_SHORT = 5.0f;
constexpr float DETOUR_STEP = 2.0f;
constexpr float DETOUR_MAX = 20.0f;
constexpr int DETOUR_ANGLES = 16;

TrapInfo const* NearestTrapInfo(LkState const& st, Position const& pos)
{
    TrapInfo const* nearest = nullptr;
    for (TrapInfo const& trap : st.traps)
        if (!nearest || trap.pos.GetExactDist2d(pos) < nearest->pos.GetExactDist2d(pos))
            nearest = &trap;

    return nearest;
}

float LeaveReach(LkState const& st, TrapInfo const& trap)
{
    uint32 const age = getMSTimeDiff(trap.seenMs, getMSTime()) + TRAP_ARMS_SLACK_MS;
    bool const stepped = std::any_of(std::begin(st.ring), std::end(st.ring),
                                     [&](RingPlace const& place) { return place.stepFor == trap.guid; });
    return stepped && age < TRAP_ARMS_MS
               ? static_cast<float>(TRAP_ARMS_MS - age) / 1000.0f * LEAVE_SPEED
               : 0.0f;
}

float ExitAlong(Position const& from, Position const& to, Position const& trap)
{
    float const way = from.GetExactDist2d(to);
    if (trap.GetExactDist2d(to) < TRAP_TRIGGER || way <= 0.0f)
        return 1000.0f;

    float const dx = (to.GetPositionX() - from.GetPositionX()) / way;
    float const dy = (to.GetPositionY() - from.GetPositionY()) / way;
    float const tx = trap.GetPositionX() - from.GetPositionX();
    float const ty = trap.GetPositionY() - from.GetPositionY();
    float const along = tx * dx + ty * dy;
    float const across = tx * dy - ty * dx;
    float const inside = TRAP_TRIGGER * TRAP_TRIGGER - across * across;
    return inside <= 0.0f ? 0.0f : std::max(0.0f, along + std::sqrt(inside));
}

TrapInfo const* StepTrapUnder(LkState const& st, Position const& pos)
{
    for (TrapInfo const& trap : st.traps)
        if (LeaveReach(st, trap) > 0.0f && trap.pos.GetExactDist2d(pos) < TRAP_TRIGGER)
            return &trap;

    return nullptr;
}

float NearestTrapToDodge(LkState const& st, Position const& pos, TrapInfo const* left)
{
    float nearest = 1000.0f;
    for (TrapInfo const& trap : st.traps)
        if ((!left || trap.guid != left->guid) && st.trapSeen.count(trap.guid))
            nearest = std::min(nearest, trap.pos.GetExactDist2d(pos));

    return nearest;
}

bool ClearAlong(LkState const& st, Player* bot, Position const& from, Position const& to, Position& out)
{
    FloorContext const ctx = FloorContextOf(bot);
    float const way = from.GetExactDist2d(to);
    for (float walked = WAY_STEP; walked <= way; walked += WAY_STEP)
    {
        Position const spot = Toward(from, to, walked);
        if (NearestTrap(st, spot) < TRAP_CLEAR + PARK)
            continue;

        out = Position(spot.GetPositionX(), spot.GetPositionY(), FLOOR_Z);
        return FloorAccepts(bot, out.GetPositionX(), out.GetPositionY(), ctx) && SegmentClearOfTraps(st, from, out) &&
               !ShamblingFouls(st, bot, out);
    }

    return false;
}

TrapInfo const* TrapOnApproach(LkState const& st, Position const& from, Position const& to)
{
    for (TrapInfo const& trap : st.traps)
        if (trap.pos.GetExactDist2d(to) < TRAP_TRIGGER ||
            SegmentCrossesCircle(from, to, HazardCircle(trap.pos, TRAP_TRIGGER)))
            return &trap;

    return nullptr;
}

std::vector<float> BlockingRadii(LkState const& st, Position const& from, Position const& to)
{
    std::vector<float> radii;
    for (TrapInfo const& trap : st.traps)
        if (SegmentCrossesCircle(from, to, HazardCircle(trap.pos, TRAP_TRIGGER)))
            radii.push_back(trap.pos.GetExactDist2d(LK_CENTER));

    return radii;
}
}

float NearestTrap(LkState const& st, Position const& pos)
{
    float nearest = 1000.0f;
    for (TrapInfo const& trap : st.traps)
        nearest = std::min(nearest, trap.pos.GetExactDist2d(pos));

    return nearest;
}

bool SegmentClearOfTraps(LkState const& st, Position const& from, Position const& to)
{
    for (TrapInfo const& trap : st.traps)
    {
        float const away = trap.pos.GetExactDist2d(from);
        if (away < TRAP_SEGMENT)
            continue;

        float const radius = away >= TRAP_TRIGGER ? TRAP_TRIGGER : TRAP_SEGMENT;
        if (SegmentCrossesCircle(from, to, HazardCircle(trap.pos, radius)) &&
            ExitAlong(from, to, trap.pos) > LeaveReach(st, trap))
            return false;
    }

    return true;
}

bool DetourTo(LkState const& st, Player* bot, Position const& to, bool rimSide, Position& out)
{
    FloorContext const ctx = FloorContextOf(bot);
    Position const from = bot->GetPosition();
    std::vector<float> const blocking = BlockingRadii(st, from, to);
    for (bool const outward : {true, false})
    {
        if (outward && !rimSide)
            continue;

        bool found = false;
        float best = 0.0f;
        for (float r = DETOUR_STEP; r <= DETOUR_MAX; r += DETOUR_STEP)
            for (int k = 0; k < DETOUR_ANGLES; ++k)
            {
                float const angle = static_cast<float>(k) * 2.0f * static_cast<float>(M_PI) / DETOUR_ANGLES;
                Position const spot(from.GetPositionX() + r * std::cos(angle),
                                    from.GetPositionY() + r * std::sin(angle), FLOOR_Z);
                float const cost = r + spot.GetExactDist2d(to);
                if (found && cost >= best)
                    continue;

                float const spotR = spot.GetExactDist2d(LK_CENTER);
                if ((outward && std::any_of(blocking.begin(), blocking.end(), [&](float trapR) { return spotR < trapR; })) ||
                    NearestTrap(st, spot) < TRAP_CLEAR + PARK ||
                    !FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx) ||
                    !SegmentClearOfTraps(st, from, spot) || !SegmentClearOfTraps(st, spot, to))
                    continue;

                found = true;
                best = cost;
                out = spot;
            }

        if (found)
            return true;
    }

    return false;
}

bool IsLkTrapNear(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && st->phase == IccLichKingPhaseId::One && !st->traps.empty() &&
           NearestTrap(*st, botAI->GetBot()->GetPosition()) < TRAP_GUARD;
}

bool IsLkCastBeforeTrap(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LkState const* st = IsLkHealer(bot) ? LiveStateOf(botAI) : nullptr;
    LkBotState const* bs = st ? BotOf(*st, bot) : nullptr;
    Spell* cast = bot->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    TrapInfo const* trap = bs && bs->trap ? NearestTrapInfo(*st, bot->GetPosition()) : nullptr;
    if (!cast || !trap)
        return false;

    float const out = std::max(0.0f, TRAP_TRIGGER - trap->pos.GetExactDist2d(bot));
    uint32 const needed = static_cast<uint32>(std::max(0, cast->GetCastTimeRemaining())) + TRAP_ARMS_SLACK_MS +
                          static_cast<uint32>(out / LEAVE_SPEED * 1000.0f);
    return getMSTimeDiff(trap->seenMs, getMSTime()) + needed <= TRAP_ARMS_MS;
}

AddInfo const* TankedShambling(LkState const& st, Player* bot)
{
    AddInfo const* tanked = nullptr;
    for (AddInfo const& add : st.adds)
        if (add.entry == NPC_LK_SHAMBLING_HORROR && add.emerged && add.victim == bot->GetGUID() &&
            (!tanked || bot->GetExactDist2d(add.pos) < bot->GetExactDist2d(tanked->pos)))
            tanked = &add;

    return tanked;
}

bool SweepAround(LkState const& st, Player* bot, Position const& center, Position& out, Position const* anchor,
                 float within, Position const* faced, bool direct)
{
    FloorContext const ctx = FloorContextOf(bot);
    Position const from = bot->GetPosition();
    Creature* boss = BossUnit(bot);
    for (bool const facing : {true, false})
    {
        if (facing && !faced)
            continue;

        for (float r = RELATCH_SWEEP_STEP; r <= RELATCH_SWEEP_MAX; r += RELATCH_SWEEP_STEP)
        {
            bool found = false;
            float best = 0.0f;
            for (int k = 0; k < RELATCH_SWEEP_ANGLES; ++k)
            {
                float const angle = static_cast<float>(k) * 2.0f * static_cast<float>(M_PI) / RELATCH_SWEEP_ANGLES;
                Position const spot(center.GetPositionX() + r * std::cos(angle),
                                    center.GetPositionY() + r * std::sin(angle), center.GetPositionZ());
                if ((anchor && spot.GetExactDist2d(*anchor) > within) ||
                    (facing && !FacesAway(st, *faced, spot, FACE_PICK_DEG)) ||
                    NearestTrap(st, spot) < TRAP_CLEAR + PARK ||
                    !FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx) ||
                    (direct && !SegmentClearOfTraps(st, from, spot)) || !SeesFight(st, bot, spot, boss))
                    continue;

                float const distance = from.GetExactDist2d(spot);
                if (!found || distance < best)
                {
                    found = true;
                    best = distance;
                    out = spot;
                }
            }

            if (found)
                return true;
        }
    }

    return false;
}

void UpdateTrap(LkState const& st, LkBotState& bs, Player* bot, Creature* boss, uint32 now)
{
    if (st.phase != IccLichKingPhaseId::One || st.traps.empty())
    {
        bs.trap = false;
        return;
    }

    Position const from = bot->GetPosition();
    TrapInfo const* left = StepTrapUnder(st, from);
    bool const carries = bs.plague != PlagueMode::None && bs.plagueValid;
    bool const stands = carries || (bs.stand != StandKind::None && !bs.standHeld && !bs.standResting);
    Position const way = carries ? bs.plagueSpot
                         : stands ? bs.standWanted
                                  : Toward(PlaceOf(st, RingLine::Outer).at, from, WAY_SHORT);
    bool const leaves = left && stands && NearestTrap(st, way) >= TRAP_CLEAR &&
                        ExitAlong(from, way, left->pos) <= LeaveReach(st, *left);
    float const nearest = NearestTrapToDodge(st, from, leaves ? left : nullptr);
    if (bs.trap)
    {
        if (nearest >= TRAP_CLEAR)
        {
            bs.trap = false;
            return;
        }

        if (NearestTrap(st, bs.trapSpot) >= TRAP_CLEAR)
            return;
    }
    else if (nearest >= TRAP_TRIGGER)
        return;

    bs.trapStep = left && ClearAlong(st, bot, from, way, bs.trapSpot);
    if (bs.trapStep)
    {
        bs.trap = true;
        bs.trapGuid = left->guid;
        bs.trapBlockedMs = 0;
        return;
    }

    if (bs.trapBlockedMs && getMSTimeDiff(bs.trapBlockedMs, now) < SWEEP_RETRY_MS)
        return;

    std::vector<HazardCircle> circles;
    for (TrapInfo const& trap : st.traps)
        circles.emplace_back(trap.pos, TRAP_CLEAR + PARK);

    FloorContext const ctx = FloorContextOf(bot);
    auto const bare = [&](float x, float y)
    { return FloorAccepts(bot, x, y, ctx) && SegmentClearOfTraps(st, from, Position(x, y, FLOOR_Z)); };
    auto const accept = [&](float x, float y)
    { return bare(x, y) && SeesFight(st, bot, Position(x, y, FLOOR_Z), boss); };

    Position const bossPos = boss->GetPosition();
    Position const* prefer = bs.stand != StandKind::None ? &bs.standWanted : &bossPos;
    AddInfo const* faced = bs.stand == StandKind::AddTank ? TankedShambling(st, bot) : nullptr;
    HazardSweepCache cache;
    Position found;
    if (faced)
    {
        Position const add = faced->pos;
        auto const facing = [&](float x, float y)
        { return accept(x, y) && FacesAway(st, add, Position(x, y, FLOOR_Z), FACE_PICK_DEG); };
        found = FindNearestPositionClearOfHazards(bot, circles, TRAP_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  prefer, facing, &cache);
    }

    auto const clean = [&](float x, float y)
    { return accept(x, y) && !ShamblingFouls(st, bot, Position(x, y, FLOOR_Z)); };
    if (bs.stand == StandKind::Holder)
    {
        Position const& pile = PlaceOf(st, RingLine::Inner).at;
        float const keep = bs.standWanted.GetExactDist2d(pile) - HOLDER_PILE_SLACK;
        auto const away = [&](float x, float y)
        { return clean(x, y) && Position(x, y, FLOOR_Z).GetExactDist2d(pile) >= keep; };
        found = FindNearestPositionClearOfHazards(bot, circles, TRAP_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  prefer, away, &cache);
    }

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
        found = FindNearestPositionClearOfHazards(bot, circles, TRAP_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  prefer, clean, &cache);

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
        found = FindNearestPositionClearOfHazards(bot, circles, TRAP_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  prefer, accept, &cache);

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
        found = FindNearestPositionClearOfHazards(bot, circles, TRAP_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  prefer, bare, &cache);

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
    {
        bs.trap = false;
        bs.trapBlockedMs = now;
        return;
    }

    TrapInfo const* trap = NearestTrapInfo(st, from);
    bs.trap = true;
    bs.trapGuid = trap ? trap->guid : ObjectGuid::Empty;
    bs.trapSpot = found;
    bs.trapBlockedMs = 0;
}

void UpdateTrapReach(LkState const& st, LkBotState& bs, Player* bot, Unit* pick, uint32 now)
{
    if (bs.trap || !pick || bs.stand != StandKind::None || st.traps.empty() || bot->IsWithinMeleeRange(pick))
    {
        bs.reach = false;
        bs.reachValid = false;
        bs.reachBlockedMs = 0;
        return;
    }

    float const range = bot->GetMeleeRange(pick);
    float const ring = std::max(range - PARK - 0.5f, 1.0f);
    Position const from = bot->GetPosition();
    Position const at = pick->GetPosition();
    TrapInfo const* fouling = TrapOnApproach(st, from, Toward(at, from, ring));
    if (!fouling)
    {
        bs.reach = false;
        bs.reachValid = false;
        bs.reachBlockedMs = 0;
        return;
    }

    bs.reach = true;
    bs.reachTrap = fouling->guid;
    bool const passed = bs.reachDetour && from.GetExactDist2d(bs.reachSpot) <= UNPARK;
    bool const kept = bs.reachValid && !passed && bs.reachPick == pick->GetGUID() &&
                      at.GetExactDist2d(bs.reachBasis) <= RELATCH &&
                      NearestTrap(st, bs.reachSpot) >= TRAP_CLEAR + PARK;
    if (kept || (!bs.reachValid && bs.reachBlockedMs && getMSTimeDiff(bs.reachBlockedMs, now) < SWEEP_RETRY_MS))
        return;

    FloorContext const ctx = FloorContextOf(bot);
    bs.reachValid = false;
    bs.reachDetour = false;
    bool behind = false;
    Position beyond;
    float best = 0.0f;
    float bestBeyond = 0.0f;
    for (int k = 0; k < RELATCH_SWEEP_ANGLES; ++k)
    {
        float const angle = static_cast<float>(k) * 2.0f * static_cast<float>(M_PI) / RELATCH_SWEEP_ANGLES;
        Position const spot(at.GetPositionX() + ring * std::cos(angle), at.GetPositionY() + ring * std::sin(angle),
                            FLOOR_Z);
        if (NearestTrap(st, spot) < TRAP_CLEAR + PARK ||
            !FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx) || !SeesFight(st, bot, spot, pick))
            continue;

        float const distance = from.GetExactDist2d(spot);
        if (TrapOnApproach(st, from, spot))
        {
            if (!behind || distance < bestBeyond)
            {
                behind = true;
                beyond = spot;
                bestBeyond = distance;
            }

            continue;
        }

        if (!bs.reachValid || distance < best)
        {
            bs.reachValid = true;
            bs.reachSpot = spot;
            best = distance;
        }
    }

    if (!bs.reachValid && behind)
        bs.reachValid = bs.reachDetour = DetourTo(st, bot, beyond, true, bs.reachSpot);

    bs.reachPick = pick->GetGUID();
    bs.reachBasis = at;
    bs.reachBlockedMs = bs.reachValid ? 0 : now;
}
}
