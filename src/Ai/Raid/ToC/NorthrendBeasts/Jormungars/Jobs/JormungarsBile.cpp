/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JormungarsBile.h"

#include <iterator>

#include "JormungarsPools.h"
#include "ObjectAccessor.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr uint32 BILE_SCATTER_FRESH_MS = 2000;
constexpr uint32 BILE_SCATTER_HOLD_MS = 6000;
constexpr float BILE_HEALER_REACH_PAD = 3.0f;

bool Scatters(JormungarsState const& state, WormMember const& member)
{
    return member.bot && member.bile && !member.holder && member.role != WormRole::Tank &&
           !state.carrierOf.contains(member.guid);
}

bool StaysSafe(JormungarsState const& state, Position const& spot, float halfArc)
{
    return ARENA_CENTER.GetExactDist2d(spot) <= WORM_SPOT_FLOOR_RADIUS &&
           ClearOf(PoolCircles(state.pools, 0, WORM_POOL_TRIGGER_PAD), spot) &&
           std::ranges::none_of(state.worms, [&](WormRead const& worm)
                                {
                                    return (worm.UpMobile() && worm.spewArmed &&
                                            InSpewDanger(worm.pos, spot, halfArc)) ||
                                           (worm.UpStationary() &&
                                            worm.pos.GetExactDist2d(spot) < WORM_SWEEP_TRIGGER);
                                });
}

std::optional<Position> ScatterSpot(JormungarsState const& state, WormMember const& member, Player* player,
                                    Circles dirty, float halfArc)
{
    WormGround ground = GroundFrom(player, state.pools);
    ground.coneArc = halfArc + WORM_SPEW_CLEAR_PAD;
    for (WormRead const& worm : state.worms)
        if (worm.UpStationary())
            ground.sweeps.push_back(worm.pos);
        else if (worm.UpMobile() && worm.spewArmed)
            ground.cones.push_back(worm.pos);
    ground.pathCones = ground.cones;

    Circles const pools = PoolCircles(state.pools, WORM_POOL_SOON_TICKS, WORM_POOL_CLEARANCE_PAD);
    dirty.insert(dirty.end(), pools.begin(), pools.end());
    AddCircles(dirty, ground.sweeps, WORM_SWEEP_CLEARANCE);
    Circles clean = dirty;
    for (WormMember const& other : state.roster)
        if (other.guid != member.guid && other.Clean())
            clean.emplace_back(state.SpotOf(other), WORM_BILE_CLEARANCE);

    auto const safe = [&ground](float x, float y) { return !SpotFailure(ground, ground.from, {x, y}, true); };
    if (ClearOf(clean, member.pos) && safe(member.pos.GetPositionX(), member.pos.GetPositionY()))
        return member.pos;

    WormReach reach;
    if (member.role != WormRole::Heal)
        reach.any = HealerCircles(state, player);
    Unit* target = CurrentTargetOf(player);
    if (member.role == WormRole::Ranged && target && target->IsAlive())
        reach.all.emplace_back(target->GetPosition(), AiOf(player)->GetRange("spell") + player->GetCombatReach() +
                                                          target->GetCombatReach() - 1.0f);

    std::vector<SpotTest> accepts = {[&](float x, float y) { return safe(x, y) && Reaches(reach, {x, y}); }};
    if (!reach.any.empty() || !reach.all.empty())
        accepts.emplace_back(safe);

    HazardSweepCache sweep;
    Position const prefer = Jittered(player);
    for (Circles const* circles : {&clean, &dirty})
        for (SpotTest const& accept : accepts)
            if (std::optional<Position> spot = ClearSpot(player, *circles, WORM_SEARCH_RADIUS, &prefer, accept, sweep))
                return spot;

    return {};
}
}

Circles HealerCircles(JormungarsState const& state, Player* bot)
{
    float const range =
        AiOf(bot)->GetRange("heal") + bot->GetCombatReach() + DEFAULT_COMBAT_REACH - BILE_HEALER_REACH_PAD;
    Circles healers;
    for (WormMember const& member : state.roster)
        if (member.bot && member.role == WormRole::Heal && member.guid != bot->GetGUID() && !member.stuck)
            healers.emplace_back(state.SpotOf(member), range);

    return healers;
}

void DealBileScatter(Player* bot, JormungarsState& state)
{
    float const halfArc = WormSpewHalfArc(AiOf(bot));
    auto const youngerThan = [&state](uint32 stampMs, uint32 ms) { return getMSTimeDiff(stampMs, state.readMs) < ms; };
    for (auto& [guid, mine] : state.mine)
        if (WormMember const* member = state.Member(guid);
            mine.scatter && !(member && Scatters(state, *member) &&
                              youngerThan(mine.scatter->dealtMs, BILE_SCATTER_HOLD_MS) &&
                              StaysSafe(state, mine.scatter->spot, halfArc)))
            mine.scatter.reset();

    auto const undealt = [&](WormMember const& member)
    {
        if (!Scatters(state, member) || member.bileAgeMs >= BILE_SCATTER_FRESH_MS)
            return false;

        JormungarsMine const* mine = state.MineOf(member.guid);
        return !mine || (!mine->scatter && !(mine->scatterTriedMs &&
                                             youngerThan(*mine->scatterTriedMs, BILE_SCATTER_FRESH_MS)));
    };
    std::vector<WormMember const*> const fresh = state.Members(undealt);
    for (auto turn = fresh.begin(); turn != fresh.end(); ++turn)
    {
        WormMember const& member = **turn;
        Circles biles = {{member.pos, 0.0f}};
        bool shares = false;
        for (WormMember const& other : state.roster)
        {
            if (!other.bile || other.guid == member.guid)
                continue;

            shares = shares || other.pos.GetExactDist2d(member.pos) < WORM_BILE_CLEARANCE;
            if (std::find(std::next(turn), fresh.end(), &other) == fresh.end())
                biles.emplace_back(state.SpotOf(other), WORM_BILE_CLEARANCE);
        }

        Player* player = shares ? ObjectAccessor::GetPlayer(bot->GetMap(), member.guid) : nullptr;
        if (!AiOf(player))
            continue;

        JormungarsMine& mine = state.mine[member.guid];
        if (std::optional<Position> const spot = ScatterSpot(state, member, player, std::move(biles), halfArc))
            mine.scatter = WormScatter{*spot, state.readMs};
        else
            mine.scatterTriedMs = state.readMs;
    }
}
}
