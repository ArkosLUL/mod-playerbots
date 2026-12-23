/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingSight.h"

#include <algorithm>
#include <cmath>
#include <iterator>

#include "LichKingRound.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
Position const SHARDS[] = {{533.56f, -2096.48f, FLOOR_Z},
                           {473.75f, -2096.48f, FLOOR_Z},
                           {473.75f, -2152.83f, FLOOR_Z},
                           {533.56f, -2152.83f, FLOOR_Z}};
constexpr float SHARD_REACH = 12.0f;
constexpr float SIGHT_SIDE = 1.0f;
constexpr float REAR_DEG[] = {108.0f, 180.0f, -108.0f};

bool RayClear(Player* bot, Position const& from, Position const& to)
{
    return bot->GetMap()->isInLineOfSight(from.GetPositionX(), from.GetPositionY(), from.GetPositionZ(),
                                          to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(),
                                          bot->GetPhaseMask(), LINEOFSIGHT_ALL_CHECKS,
                                          VMAP::ModelIgnoreFlags::Nothing);
}

bool SightClear(Player* bot, Position const& from, Position const& to)
{
    if (std::none_of(std::begin(SHARDS), std::end(SHARDS), [&](Position const& shard)
                     { return SegmentCrossesCircle(from, to, HazardCircle(shard, SHARD_REACH)); }))
        return true;

    float const across = from.GetAbsoluteAngle(to) + static_cast<float>(M_PI) / 2.0f;
    for (float const side : {0.0f, SIGHT_SIDE, -SIGHT_SIDE})
        if (!RayClear(bot, Position(from.GetPositionX() + side * std::cos(across),
                                    from.GetPositionY() + side * std::sin(across), from.GetPositionZ()), to))
            return false;

    return true;
}

Position EyesAt(Player* bot, Position const& spot)
{
    return Position(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ() + bot->GetCollisionHeight());
}
}

bool ShardNear(Position const& spot, float within)
{
    return std::any_of(std::begin(SHARDS), std::end(SHARDS),
                       [&](Position const& shard) { return shard.GetExactDist2d(spot) < within; });
}

bool InSight(Player* bot, Position const& from, Position const& to)
{
    return SightClear(bot, EyesAt(bot, from), EyesAt(bot, to));
}

bool InSight(Player* bot, Position const& from, Unit const* target)
{
    Position const eyes = EyesAt(bot, from);
    return SightClear(bot, eyes, target->IsPlayer() ? EyesAt(bot, target->GetPosition())
                                                    : target->GetHitSpherePointFor(eyes));
}

bool SeesFight(LkState const& st, Player* bot, Position const& spot, Unit const* target)
{
    if (st.phase != IccLichKingPhaseId::One)
        return true;

    return (!target || InSight(bot, spot, target)) && InSight(bot, spot, PlaceOf(st, RingLine::Middle).at);
}

bool IsLkRearBlind(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    Unit* target = bot->GetVictim();
    if (!st || st->phase != IccLichKingPhaseId::One || !target)
        return false;

    float const reach = bot->GetExactDist2d(target);
    return std::any_of(std::begin(REAR_DEG), std::end(REAR_DEG), [&](float deg)
                       {
                           float const angle = target->GetOrientation() + deg * static_cast<float>(M_PI) / 180.0f;
                           return !InSight(bot, Position(target->GetPositionX() + reach * std::cos(angle),
                                                         target->GetPositionY() + reach * std::sin(angle), FLOOR_Z),
                                           target);
                       });
}
}
