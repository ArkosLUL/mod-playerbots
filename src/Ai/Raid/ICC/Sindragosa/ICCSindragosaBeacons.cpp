/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCSindragosaBeacons.h"

#include <algorithm>
#include <iterator>
#include <unordered_set>
#include <vector>

#include "ICCHelpers_Shared.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDifficulty.h"

namespace IccSindragosa
{
namespace
{
constexpr float TOMB_SPOT_FOUL = 6.0f;
constexpr uint8 BEACON_SPOT_A = 7;

uint8 AirBeaconSpotCount(Player* bot)
{
    return IsRaid25Man(bot) ? static_cast<uint8>(sizeof(ICC_SG_BEACON_SPOTS_25) / sizeof(ICC_SG_BEACON_SPOTS_25[0]))
                            : static_cast<uint8>(sizeof(ICC_SG_BEACON_SPOTS_10) / sizeof(ICC_SG_BEACON_SPOTS_10[0]));
}

Position const& AirBeaconSpot(Player* bot, uint8 id)
{
    return IsRaid25Man(bot) ? ICC_SG_BEACON_SPOTS_25[id - 1] : ICC_SG_BEACON_SPOTS_10[id - 1];
}

bool TombSpotFree(SgState const& st, Position const& spot)
{
    return std::none_of(st.tombs.begin(), st.tombs.end(),
                        [&](TombInfo const& tomb) { return tomb.pos.GetExactDist2d(spot) < TOMB_SPOT_FOUL; });
}
}

void AssignBeacons(SgState& st, Player* bot, std::vector<Player*> const& members)
{
    st.beaconed.clear();
    std::vector<Player*> beacons;
    for (Player* member : members)
    {
        if (!IsBeaconed(member) || IsTombed(member))
            continue;

        st.beaconed.push_back(member->GetGUID());
        if (IsDutyBot(member))
            beacons.push_back(member);
    }

    std::sort(beacons.begin(), beacons.end(), IccGuidLess());
    std::unordered_set<ObjectGuid> roster;
    for (Player* member : beacons)
        roster.insert(member->GetGUID());

    std::vector<ObjectGuid> ended;
    for (auto const& entry : st.beacon)
        if (!roster.count(entry.first))
            ended.push_back(entry.first);

    for (ObjectGuid const& guid : ended)
        st.beacon.erase(guid);

    for (auto itr = st.beaconSpots.begin(); itr != st.beaconSpots.end();)
        itr = roster.count(itr->first) ? std::next(itr) : st.beaconSpots.erase(itr);

    bool const air = st.phase == IccSindragosaPhaseId::Air;
    uint8 const count = AirBeaconSpotCount(bot);
    bool used[BEACON_SPOT_A + 2] = {};
    for (auto const& entry : st.beacon)
        if (entry.second < BEACON_SPOT_A + 2)
            used[entry.second] = true;

    for (Player* member : beacons)
    {
        if (st.beacon.count(member->GetGUID()))
            continue;

        uint8 spot = 0;
        Position pos;
        if (air)
        {
            for (uint8 id = 1; id <= count && !spot; ++id)
                if (!used[id])
                    spot = id;

            if (spot)
                pos = AirBeaconSpot(bot, spot);
        }
        else
        {
            Position const a = PolarSpot(st.anchor, TOMB_SPOTS[0]);
            Position const b = PolarSpot(st.anchor, TOMB_SPOTS[1]);
            bool const freeA = !used[BEACON_SPOT_A] && TombSpotFree(st, a);
            bool const freeB = !used[BEACON_SPOT_A + 1] && TombSpotFree(st, b);
            spot = freeA || !freeB ? BEACON_SPOT_A : BEACON_SPOT_A + 1;
            pos = spot == BEACON_SPOT_A ? a : b;
        }

        if (!spot)
            continue;

        used[spot] = true;
        st.beacon[member->GetGUID()] = spot;
        st.beaconSpots[member->GetGUID()] = pos;
    }
}

std::vector<Position> BeaconHazards(SgState const& st, Player* bot)
{
    std::vector<Position> hazards;
    for (ObjectGuid const& guid : st.beaconed)
    {
        if (guid == bot->GetGUID())
            continue;

        if (Player* member = PlayerOf(bot, guid))
            hazards.push_back(member->GetPosition());

        auto const spot = st.beaconSpots.find(guid);
        if (spot != st.beaconSpots.end())
            hazards.push_back(spot->second);
    }

    return hazards;
}
}
