/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSWaitingBosses.h"
#include "Creature.h"
#include "Group.h"
#include "HalionRoles.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "RaidWaitingGeometry.h"
#include <utility>

using namespace RaidWaitingGeometry;

namespace
{
constexpr float HALION_RAID_BEARING = 292.0f * RAID_PI / 180.0f;
constexpr float HALION_TANK_BEARING = 220.0f * RAID_PI / 180.0f;

bool IsHalionAwake(Creature* halion) { return halion->HasReactState(REACT_AGGRESSIVE); }

bool WaitsInFront(Player* player)
{
    return !PlayerbotAI::IsTank(player) && (PlayerbotAI::IsHeal(player) || PlayerbotAI::IsRanged(player));
}

std::pair<bool, ObjectGuid> SeatRank(Player* player) { return {!PlayerbotAI::IsHeal(player), player->GetGUID()}; }

std::optional<Position> HalionWaitingSpot(PlayerbotAI* botAI, Creature* halion)
{
    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    if (!group || RaidWaitsWithArmy(bot))
        return std::nullopt;

    KeepOut const keepOut{{halion->GetPositionX(), halion->GetPositionY()}, RaidWaitingPathClearance(halion, bot)};
    Player* tank = RsHalion::HalionOutsideTank(bot);
    if (tank == bot)
    {
        Point const place = DefaultPlace(keepOut, HALION_TANK_BEARING, 0.0f, Seat::Tank, 0);
        return Position(place.x, place.y, halion->GetPositionZ());
    }

    bool const inFront = WaitsInFront(bot);
    std::size_t seat = 0;
    std::size_t front = 0;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || member == tank || !member->IsInMap(bot) || RaidWaitsWithArmy(member))
            continue;

        bool const memberInFront = WaitsInFront(member);
        front += memberInFront ? 1 : 0;
        if (memberInFront == inFront && SeatRank(member) < SeatRank(bot))
            ++seat;
    }

    std::size_t const rowsAhead = inFront ? 0 : (front + CASTERS_PER_ROW - 1) / CASTERS_PER_ROW;
    float const radius =
        RaidWaitingClearance(halion, bot) + TANK_GAP + static_cast<float>(rowsAhead) * SEAT_SPACING;
    Point const place = DefaultPlace(keepOut, HALION_RAID_BEARING, radius, Seat::Caster, seat);
    return Position(place.x, place.y, halion->GetPositionZ());
}
}  // namespace

RaidWaitingBosses const& RsWaitingBosses()
{
    using RaidPrePullSchedule::Step;
    using RaidPrePullSchedule::StepBit;

    static RaidWaitingBosses const bosses = {
        {.entry = NPC_HALION,
         .leaderRange = 60.0f,
         .stepsOff = StepBit(Step::Totems),
         .facing = HALION_RAID_BEARING,
         .puller = &RsHalion::HalionOutsideTank,
         .opening = &HalionWaitingSpot,
         .roomReady = &IsHalionAwake},
        {.entry = NPC_SAVIANA_RAGEFIRE,
         .leaderRange = 60.0f,
         .stepsOff = StepBit(Step::Totems),
         .facing = -RAID_PI / 2.0f},
        {.entry = NPC_BALTHARUS_THE_WARBORN,
         .leaderRange = 60.0f,
         .stepsOff = StepBit(Step::Totems),
         .facing = RAID_PI / 2.0f},
        {.entry = NPC_GENERAL_ZARITHRIAN, .noCountdown = true},
    };
    return bosses;
}
