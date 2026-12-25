/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MimironApproach.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "MimironHazards.h"
#include "MimironSpread.h"
#include "MimironWedge.h"
#include "Playerbots.h"
#include "RaidObs.h"

namespace UldMimiron
{
namespace
{
float StandInTurn(uint32 step)
{
    float const turn = static_cast<float>((step + 1) / 2) * ULDUAR_MIMIRON_STAND_IN_BEARING_STEP;
    return step % 2 ? turn : -turn;
}

bool HoldsFireClear(Player* bot, Point at)
{
    MimironFloor const& floor = FloorOf(bot);
    return Standable(bot, floor, at) &&
           BarrageSafe(ViewOf(bot).vx001, BarrageOf(bot), at, TravelSeconds(bot, at));
}

bool CanHold(Player* bot, Point at)
{
    return HoldsFireClear(bot, at) && !InSector(ViewOf(bot).vx001, BurstOf(bot), at);
}

std::optional<Position> TargetApproach(Player* bot, Unit* target, bool roundFire)
{
    float const range = ViewOf(bot).ranged ? AiOf(bot)->GetRange("spell") : sPlayerbotAIConfig.MeleeDistance;
    MimironFloor const& floor = FloorOf(bot);
    if (bot->IsWithinCombatRange(target, range) || (roundFire && floor.flames.empty()))
        return std::nullopt;

    float const radius = std::max(
        1.0f, range + bot->GetCombatReach() + target->GetCombatReach() - ULDUAR_MIMIRON_APPROACH_INSET);
    float const towardBot = Bearing(At(target), At(bot));
    for (uint32 step = 0; step < ULDUAR_MIMIRON_STAND_IN_BEARINGS; ++step)
    {
        Point const spot = Ahead(At(target), towardBot + StandInTurn(step), radius);
        if (!Standable(bot, floor, spot) || InSector(ViewOf(bot).vx001, BurstOf(bot), spot) ||
            (!roundFire && !LegMineSafe(At(bot), floor, spot)))
            continue;

        return roundFire && step == 0 ? std::nullopt : std::optional(Level(bot, spot));
    }

    return std::nullopt;
}

std::optional<Position> Substitute(Player* bot, Position const& slot)
{
    MimironView const& view = ViewOf(bot);
    Unit* const ring = !view.ranged && view.Phase2() ? view.vx001 : nullptr;
    std::optional<MimironSector> const group = ring ? OtherGroupSector(bot) : std::nullopt;
    std::optional<MimironSector> const clump = ring ? OtherClumpSector(bot) : std::nullopt;
    std::vector<Point> others;
    if (!ring)
        for (Player* member : LivingRaiders(bot))
            if (member != bot)
                others.push_back(At(member));

    float const towardBot = Bearing(PointOf(slot), At(bot));
    auto const reachable = [&](Point at)
    {
        float const reach = Distance(At(ring), at);
        return reach >= ULDUAR_MIMIRON_BARRAGE_MELEE_RING_MIN &&
               reach <= ring->GetCombatReach() + ULDUAR_MIMIRON_PHASE2_MELEE_REACH_MARGIN &&
               !InSector(ring, group, at) && !InSector(ring, clump, at);
    };
    for (float radius = ULDUAR_MIMIRON_STAND_IN_RING_STEP;
         radius <= ULDUAR_MIMIRON_SLOT_SUBSTITUTE_RADIUS_WIDE + 0.01f; radius += ULDUAR_MIMIRON_STAND_IN_RING_STEP)
    {
        for (uint32 step = 0; step < ULDUAR_MIMIRON_STAND_IN_BEARINGS; ++step)
        {
            Position const spot = Out(slot, towardBot + StandInTurn(step), radius);
            Point const at = PointOf(spot);
            if (CanHold(bot, at) && (!ring || reachable(at)) && !AnyNear(others, at, ULDUAR_MIMIRON_DISPERSE_DISTANCE))
                return spot;
        }
    }

    return std::nullopt;
}

std::vector<MimironApproach> FindApproaches(Player* bot)
{
    std::optional<MimironSlot> const& slot = SlotOf(bot);
    if (!slot)
        return {};

    MimironView const& view = ViewOf(bot);
    MimironFloor const& floor = FloorOf(bot);
    Point const from = At(bot);
    Position goal = slot->at;
    char const* how = "direct";
    if (!HoldsFireClear(bot, PointOf(goal)))
    {
        if (view.MkIIAlone() ||
            (Distance(from, PointOf(goal)) <= ULDUAR_MIMIRON_SLOT_SUBSTITUTE_RADIUS && Standable(bot, floor, from)))
            return {};

        std::optional<Position> const substitute = Substitute(bot, goal);
        if (!substitute)
        {
            NoteDerived(bot, "mimiron.approach", "none");
            return {};
        }

        goal = *substitute;
        how = "substitute";
    }

    Point const to = PointOf(goal);
    auto const blastSafe = [&](Point start, Point end)
    { return LegBombSafe(start, floor, end) && LegRocketSafe(start, floor, end); };
    bool const fireSafe = LegFireSafe(from, floor, to);
    bool const mineSafe = LegMineSafe(from, floor, to);
    bool const legBlastSafe = blastSafe(from, to);
    if (fireSafe && mineSafe && legBlastSafe)
        return {{goal, how}};

    float const distance = Distance(from, to);
    float const bearing = Bearing(from, to);
    bool const healthy = bot->GetHealthPct() >= ULDUAR_MIMIRON_FLAMES_CROSS_HEALTH_PCT;
    bool const canStrand = healthy && distance > ULDUAR_MIMIRON_SLOT_STRANDED_DISTANCE && !view.Phase1();
    std::vector<MimironApproach> approaches;
    std::vector<MimironApproach> stranded;
    if (healthy && mineSafe && legBlastSafe)
    {
        MimironLegBurn const burn = LegBurn(from, floor, to);
        if (burn.overlap <= 1 && burn.yards <= ULDUAR_MIMIRON_FLAMES_CROSS_MAX)
            approaches.push_back({goal, "cross", 0.0f, burn.yards});

        stranded.push_back({goal, "stranded", 0.0f, burn.yards});
    }

    for (float const degrees : ULDUAR_MIMIRON_DETOUR_TURNS_DEG)
    {
        for (float const sign : {1.0f, -1.0f})
        {
            float const turn = sign * degrees * RAID_PI / 180.0f;
            Point const at = Ahead(from, bearing + turn, 0.5f * distance / std::cos(turn));
            if (!CanHold(bot, at) || !LegMineSafe(from, floor, at) || !LegMineSafe(at, floor, to) ||
                !blastSafe(from, at) || !blastSafe(at, to))
                continue;

            if (LegFireSafe(from, floor, at) && LegFireSafe(at, floor, to))
                approaches.push_back({Level(bot, at), "detour", turn});
            else if (canStrand)
                stranded.push_back({Level(bot, at), "stranded", turn,
                                    LegBurn(from, floor, at).yards + LegBurn(at, floor, to).yards});
        }
    }

    if (fireSafe && legBlastSafe && bot->GetHealthPct() >= ULDUAR_MIMIRON_MINE_CROSS_HEALTH_PCT &&
        LegHits(from, floor.mines, ULDUAR_MIMIRON_MINE_LEG_CLEARANCE, to) <= 1)
        approaches.push_back({goal, how, 0.0f, 0.0f, true});

    if (!approaches.empty())
        return approaches;

    if (fireSafe && legBlastSafe)
        NoteDerived(bot, "mimiron.approach", "none mines");
    else if (!legBlastSafe)
        NoteDerived(bot, "mimiron.approach", LegBombSafe(from, floor, to) ? "none rocket" : "none bomb");

    auto const least = std::ranges::min_element(stranded, {}, &MimironApproach::burn);
    if (canStrand && least != stranded.end())
        approaches.push_back(*least);

    return approaches;
}
}

std::vector<MimironApproach> const& ApproachesOf(Player* bot)
{
    return Once(ViewOf(bot).approaches, [bot] { return FindApproaches(bot); });
}

std::optional<Position> SightApproach(Player* bot, Unit* target) { return TargetApproach(bot, target, false); }

bool ApproachDue(Player* bot)
{
    MimironView const& view = ViewOf(bot);
    Unit* const target = CurrentTargetOf(bot);
    return view.firefighter && view.Engaged() && !BarrageUp(view.vx001) && target && target->IsAlive() &&
           !SlotOf(bot) && TargetApproach(bot, target, true);
}

bool ApproachTarget(MimironMover& mover, Player* bot)
{
    Unit* const target = CurrentTargetOf(bot);
    std::optional<Position> const spot =
        target && target->IsAlive() ? TargetApproach(bot, target, true) : std::nullopt;
    if (!spot || mover.TryLeg(*spot) != MoveOutcome::Issued)
        return false;

    NoteDerived(bot, "mimiron.close", "round");
    return true;
}
}
