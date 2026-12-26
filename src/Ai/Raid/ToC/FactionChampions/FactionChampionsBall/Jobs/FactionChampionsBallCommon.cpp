/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsBallCommon.h"

#include <algorithm>
#include <cmath>
#include <limits>

#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ToCData.h"

namespace ToCFactionChampionsFight
{
Point Rotate(Point v, float degrees)
{
    float const r = degrees * static_cast<float>(M_PI) / 180.0f;
    return {v.x * std::cos(r) - v.y * std::sin(r), v.x * std::sin(r) + v.y * std::cos(r)};
}

Point Toward(Point from, Point to)
{
    float const away = Distance(from, to);
    return away > 0.0f ? Point{(to.x - from.x) / away, (to.y - from.y) / away} : Point{1.0f, 0.0f};
}

Position Along(Position const& from, Point dir, float distance)
{
    return Position(from.GetPositionX() + dir.x * distance, from.GetPositionY() + dir.y * distance,
                    from.GetPositionZ());
}

SpellInfo const* ReadyInstant(Player* player, uint32 rank)
{
    SpellInfo const* info = SpellReady(player, rank) ? sSpellMgr->GetSpellInfo(rank) : nullptr;
    return info && !info->CalcCastTime(player) ? info : nullptr;
}

float SpellRadius(SpellInfo const* info, Unit* caster)
{
    float radius = 0.0f;
    for (SpellEffectInfo const& effect : info->Effects)
        if (effect.IsEffect())
            radius = std::max(radius, effect.CalcRadius(caster));

    return radius;
}

bool Clear(Position const& spot, std::vector<HazardCircle> const& hazards)
{
    return ARENA_CENTER.GetExactDist2d(spot) <= ARENA_FLOOR_RADIUS &&
           std::ranges::none_of(hazards, [&spot](HazardCircle const& hazard)
                                { return spot.GetExactDist2d(hazard.first) < hazard.second; });
}

std::vector<Unit*> MeleeOf(std::vector<Unit*> const& champions)
{
    std::vector<Unit*> melee;
    std::ranges::copy_if(champions, std::back_inserter(melee), [](Unit* champion) { return IsMelee(champion); });
    return melee;
}

float Clearance(std::vector<Unit*> const& champions, Position const& spot)
{
    float nearest = std::numeric_limits<float>::max();
    for (Unit* champion : champions)
        nearest = std::min(nearest, champion->GetExactDist2d(&spot));

    return nearest;
}
}
