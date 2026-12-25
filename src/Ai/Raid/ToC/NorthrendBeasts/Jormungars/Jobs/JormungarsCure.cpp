/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JormungarsCure.h"

#include <utility>

#include "NorthrendBeastsTanks.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr float SWEEP_CURE_GAP = WORM_SWEEP_TRIGGER - WORM_CURE_REACH + 1.0f;
}

bool RunsFar(WormMember const& carrier) { return carrier.toxin && carrier.snare <= WORM_TOXIN_STUCK_SLOW; }

bool CureReachable(JormungarsState const& state, WormMember const& walker, WormMember const& partner)
{
    return walker.stationaryHolder ||
           std::ranges::none_of(
               state.worms, [&partner](WormRead const& worm)
               { return worm.UpStationary() && worm.pos.GetExactDist2d(partner.pos) < SWEEP_CURE_GAP; });
}

void PairRunners(JormungarsState& state)
{
    std::unordered_map<ObjectGuid, ObjectGuid> const previous = std::exchange(state.runnerOf, {});
    state.carrierOf.clear();

    auto const stuck = state.Members([](WormMember const& member) { return member.stuck; });
    auto const runners = state.Members([](WormMember const& member) { return member.runner; });
    auto const deal = [&](auto const& suits)
    {
        for (WormMember const* carrier : stuck)
        {
            if (state.runnerOf.contains(carrier->guid))
                continue;

            auto const reach = [carrier](WormMember const* runner) { return carrier->pos.GetExactDist(runner->pos); };
            auto const free = [&](WormMember const* runner)
            {
                return !state.carrierOf.contains(runner->guid) && CureReachable(state, *runner, *carrier) &&
                       suits(*carrier, *runner, reach(runner));
            };
            if (WormMember const* runner = Lowest(runners, free, reach))
            {
                state.runnerOf[carrier->guid] = runner->guid;
                state.carrierOf[runner->guid] = carrier->guid;
            }
        }
    };

    deal([](WormMember const& carrier, WormMember const&, float dist)
         { return dist <= (RunsFar(carrier) ? WORM_RUN_TRIGGER : WORM_CURE_TRIGGER); });
    deal(
        [&previous](WormMember const& carrier, WormMember const& runner, float)
        {
            auto const kept = previous.find(carrier.guid);
            return kept != previous.end() && kept->second == runner.guid;
        });
    deal([](WormMember const&, WormMember const&, float) { return true; });
}

WormPairing PairingOf(JormungarsState const& state, Player* bot, WormMember const& me)
{
    if (auto const assigned = state.carrierOf.find(me.guid); assigned != state.carrierOf.end())
        return {state.Member(assigned->second), true};

    bool const walks = !me.stuck || (DutyOf(bot) == NO_DUTY && !state.runnerOf.contains(me.guid));
    if (!me.toxin || me.bile || !walks)
        return {};

    auto const reach = [bot](WormMember const* member) { return bot->GetExactDist(member->pos); };
    auto const cures = [&](WormMember const* member) { return CureReachable(state, me, *member); };
    WormMember const* nearest =
        Lowest(state.Members([](WormMember const& member) { return member.bile; }), cures, reach);
    JormungarsMine const* mine = state.MineOf(me.guid);
    WormMember const* kept = nearest && mine && mine->hold && mine->hold->reason == WormReason::Cure
                                 ? state.Member(mine->hold->partner)
                                 : nullptr;
    bool const keeps = kept && kept->bile && cures(kept) &&
                       (reach(nearest) > WORM_CURE_TRIGGER || reach(kept) <= WORM_CURE_TRIGGER);
    return {keeps ? kept : nearest, false};
}
}
