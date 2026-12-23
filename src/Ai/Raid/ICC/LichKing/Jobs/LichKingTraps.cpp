/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingTraps.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "Creature.h"
#include "LichKingRound.h"
#include "LichKingSight.h"
#include "LichKingWalks.h"
#include "Player.h"
#include "PlayerbotAI.h"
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
        if (SegmentCrossesCircle(from, to, HazardCircle(trap.pos, radius)))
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

    float const nearest = NearestTrap(st, bot->GetPosition());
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

    if (bs.trapBlockedMs && getMSTimeDiff(bs.trapBlockedMs, now) < SWEEP_RETRY_MS)
        return;

    std::vector<HazardCircle> circles;
    for (TrapInfo const& trap : st.traps)
        circles.emplace_back(trap.pos, TRAP_CLEAR + PARK);

    FloorContext const ctx = FloorContextOf(bot);
    Position const from = bot->GetPosition();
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
