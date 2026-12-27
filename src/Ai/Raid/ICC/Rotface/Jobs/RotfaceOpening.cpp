/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceOpening.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidWaitingGeometry.h"
#include "RaidWaitingPlaces.h"
#include "RotfaceCommon.h"
#include <algorithm>
#include <vector>

namespace IccRotface
{
namespace
{
constexpr float WAITING_DOOR_BEARING = -PI_F / 2.0f;
constexpr float WAITING_MAX_STEP = PI_F / 6.0f;

std::vector<Player*> WaitingRing(Player* bot)
{
    std::vector<Player*> healers;
    std::vector<Player*> ring;
    for (Player* member : MembersOnMap(bot))
        if (!IsTankPlayer(member) && (PlayerbotAI::IsHeal(member) || PlayerbotAI::IsRanged(member)))
            (PlayerbotAI::IsHeal(member) ? healers : ring).push_back(member);

    std::sort(healers.begin(), healers.end(), IccGuidLess());
    std::sort(ring.begin(), ring.end(), IccGuidLess());
    std::size_t const seats = healers.size() + ring.size();
    for (std::size_t i = 0; i < healers.size(); ++i)
    {
        std::size_t const seat = std::min((2 * i + 1) * seats / (2 * healers.size()), ring.size());
        ring.insert(ring.begin() + static_cast<std::ptrdiff_t>(seat), healers[i]);
    }

    return ring;
}
}

std::optional<Position> RfWaitingSpot(PlayerbotAI* botAI, Creature* boss)
{
    using namespace RaidWaitingGeometry;

    Player* bot = botAI->GetBot();
    std::vector<Player*> const ring = WaitingRing(bot);
    auto const found = std::find(ring.begin(), ring.end(), bot);
    if (found == ring.end())
        return std::nullopt;

    int32 const seats = static_cast<int32>(ring.size());
    int32 const seat = static_cast<int32>(found - ring.begin());
    float const step = std::min(2.0f * PI_F / static_cast<float>(seats + 1), WAITING_MAX_STEP);
    int32 const steps = seat < (seats + 1) / 2 ? seat + 1 : seat - seats;
    Point const place = Ahead({boss->GetPositionX(), boss->GetPositionY()},
                              WAITING_DOOR_BEARING + static_cast<float>(steps) * step,
                              RaidWaitingPathClearance(boss, bot) + TANK_GAP);
    return Position(place.x, place.y, boss->GetPositionZ());
}
}
