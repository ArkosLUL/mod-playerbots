/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "VezaxMark.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "VezaxCamp.h"
#include "VezaxCrash.h"

namespace UldVezax
{
std::optional<Position> MarkSpot(Player* bot)
{
    Unit* vezax = ViewOf(bot).vezax;
    if (!vezax)
        return std::nullopt;

    std::vector<Position> spots;
    std::optional<uint8> const slot = SlotOf(bot);
    if (slot)
    {
        float const side = InRightBlock(*slot) ? ULDUAR_VEZAX_MARK_SIDE_OFFSET : -ULDUAR_VEZAX_MARK_SIDE_OFFSET;
        spots.push_back(SpotAt(vezax->GetPosition(), ULDUAR_VEZAX_ARC_ORIENTATION + side / ULDUAR_VEZAX_CAMP_RADIUS,
                               ULDUAR_VEZAX_CAMP_RADIUS));
    }
    else
    {
        for (float const offset : {ULDUAR_VEZAX_MARK_SPOT_ARC_OFFSET, -ULDUAR_VEZAX_MARK_SPOT_ARC_OFFSET,
                                   static_cast<float>(M_PI)})
            spots.push_back(
                SpotAt(vezax->GetPosition(), ULDUAR_VEZAX_ARC_ORIENTATION + offset, ULDUAR_VEZAX_MARK_SPOT_RADIUS));

        std::ranges::stable_sort(spots, {}, [bot](Position const& spot) { return bot->GetExactDist2d(spot); });
    }

    Floor floor = Floor::Off;
    std::optional<Position> found;
    for (Position& spot : spots)
    {
        floor = CheckFloor(bot, vezax->GetPosition(), spot);
        if (floor == Floor::Off)
            continue;

        found = spot;
        break;
    }

    NoteFloor(bot, floor);
    NoteDerived(bot, "vezax.mark", !found ? "none" : slot ? "side" : "south");
    return found;
}

std::optional<Position> OwnMarkSpot(Player* bot)
{
    VezaxView const& view = ViewOf(bot);
    return view.engaged && bot->HasAura(SPELL_MARK_OF_THE_FACELESS) && view.vezax->GetVictim() != bot ? MarkSpot(bot)
                                                                                                    : std::nullopt;
}

bool MarkWalkDue(Player* bot)
{
    std::optional<Position> const spot = OwnMarkSpot(bot);
    return spot && bot->GetExactDist2d(*spot) > ULDUAR_VEZAX_MARK_SPOT_TOLERANCE;
}

bool WalkToMarkSpot(RaidWalkAction& walker, Player* bot)
{
    std::optional<Position> const spot = OwnMarkSpot(bot);
    if (!spot)
        return false;

    walker.ReleaseStalledWalk(ULDUAR_VEZAX_WALK_STALL_MS);
    std::optional<Position> const impact = CrashImpact(bot);
    if (!impact || bot->GetExactDist2d(*impact) > ULDUAR_VEZAX_SHADOW_CRASH_IMPACT_RADIUS)
        ReleaseOtherWalk(walker, *spot);

    return GoTo(walker, bot, *spot);
}

Player* MarkedAllyClose(Player* bot)
{
    VezaxView const& view = ViewOf(bot);
    if (!view.engaged || view.ranged || view.mainTank || bot->HasAura(SPELL_MARK_OF_THE_FACELESS))
        return nullptr;

    return NearestTo(bot, LivingRaiders(bot),
                     [bot](Player* member)
                     {
                         return member->HasAura(SPELL_MARK_OF_THE_FACELESS) &&
                                bot->GetExactDist2d(member) <= ULDUAR_VEZAX_MARK_BREAK_DISTANCE;
                     });
}

bool LeaveMarkedAlly(RaidWalkAction& walker, Player* bot)
{
    Player* marked = MarkedAllyClose(bot);
    if (!marked)
        return false;

    std::optional<Position> const spot = SpotClearOf(bot, marked->GetPosition(), ULDUAR_VEZAX_MARK_BREAK_DISTANCE,
                                                     ULDUAR_VEZAX_HAZARD_LOCAL_SEARCH_RADIUS);
    NoteDerived(bot, "vezax.mark", spot ? "break" : "none");
    if (!spot)
        return false;

    walker.ReleaseStalledWalk(ULDUAR_VEZAX_WALK_STALL_MS);
    return GoTo(walker, bot, *spot);
}
}
