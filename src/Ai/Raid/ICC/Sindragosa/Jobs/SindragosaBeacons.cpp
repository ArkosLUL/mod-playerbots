/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaBeacons.h"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <unordered_set>
#include <vector>

#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDifficulty.h"
#include "SpellAuras.h"

namespace IccSindragosa
{
namespace
{
constexpr uint8 LAST_BEACON_SPOT = 7;
constexpr int32 TOMB_GAP_MS = 21000;
constexpr int32 BEACON_LASTS_MS = 7000;

uint8 AirBeaconSpotCount(Player* bot)
{
    return IsRaid25Man(bot) ? static_cast<uint8>(sizeof(ICC_SG_BEACON_SPOTS_25) / sizeof(ICC_SG_BEACON_SPOTS_25[0]))
                            : static_cast<uint8>(sizeof(ICC_SG_BEACON_SPOTS_10) / sizeof(ICC_SG_BEACON_SPOTS_10[0]));
}

Position const& AirBeaconSpot(Player* bot, uint8 id)
{
    return IsRaid25Man(bot) ? ICC_SG_BEACON_SPOTS_25[id - 1] : ICC_SG_BEACON_SPOTS_10[id - 1];
}

int32 BeaconLeft(Player* member)
{
    Aura const* beacon = member->GetAura(SPELL_SG_FROST_BEACON);
    return beacon ? beacon->GetDuration() : 0;
}

float RunReach(Player* member, int32 ms)
{
    using namespace EncounterHelpers;

    Aura const* boost = member->GetAura(NITRO_BOOSTS_SPEED_SPELL);
    int32 const lasts = boost                      ? boost->GetDuration()
                        : NitroBoostsReady(member) ? static_cast<int32>(NITRO_BOOSTS_DURATION_MS)
                                                   : 0;
    float const speed = member->GetSpeed(MOVE_RUN) / (boost ? NITRO_BOOSTS_SPEED_FACTOR : 1.0f);
    int32 const all = std::max(ms, 0);
    int32 const boosted = std::clamp(lasts, 0, all);
    return speed * (static_cast<float>(all - boosted) + static_cast<float>(boosted) * NITRO_BOOSTS_SPEED_FACTOR) /
           1000.0f;
}

Position FreezeSpot(Player* member, Position const& spot)
{
    Position const from = member->GetPosition();
    float const reach = RunReach(member, BeaconLeft(member));
    return from.GetExactDist2d(spot) <= reach ? spot : PolarSpot(from, {BearingDeg(from, spot), reach});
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

    bool used[LAST_BEACON_SPOT + 1] = {};
    for (auto const& entry : st.beacon)
        if (entry.second <= LAST_BEACON_SPOT)
            used[entry.second] = true;

    std::vector<Player*> waiting;
    for (Player* member : beacons)
        if (!st.beacon.count(member->GetGUID()))
            waiting.push_back(member);

    if (st.phase == IccSindragosaPhaseId::Air)
    {
        uint8 const count = AirBeaconSpotCount(bot);
        while (!waiting.empty())
        {
            size_t bestMember = 0;
            uint8 bestSpot = 0;
            float bestDistance = 0.0f;
            for (size_t i = 0; i < waiting.size(); ++i)
                for (uint8 id = 1; id <= count; ++id)
                {
                    if (used[id])
                        continue;

                    float const distance = waiting[i]->GetExactDist2d(AirBeaconSpot(bot, id));
                    if (!bestSpot || distance < bestDistance)
                    {
                        bestMember = i;
                        bestSpot = id;
                        bestDistance = distance;
                    }
                }

            if (!bestSpot)
                break;

            used[bestSpot] = true;
            st.beacon[waiting[bestMember]->GetGUID()] = bestSpot;
            st.beaconSpots[waiting[bestMember]->GetGUID()] = AirBeaconSpot(bot, bestSpot);
            waiting.erase(waiting.begin() + static_cast<std::ptrdiff_t>(bestMember));
        }

        return;
    }

    for (Player* member : waiting)
    {
        st.beacon[member->GetGUID()] = LAST_BEACON_SPOT;
        st.beaconSpots[member->GetGUID()] = st.stands.tomb;
    }
}

std::vector<Position> BeaconHazards(SgState const& st, Player* bot, int32 withinMs)
{
    bool const last = st.phase == IccSindragosaPhaseId::Last;
    std::vector<Position> hazards;
    for (ObjectGuid const& guid : st.beaconed)
    {
        if (guid == bot->GetGUID())
            continue;

        Player* member = PlayerOf(bot, guid);
        if (last && withinMs && member && BeaconLeft(member) > withinMs)
            continue;

        auto const spot = st.beaconSpots.find(guid);
        bool const walks = spot != st.beaconSpots.end();
        if (last && walks && member)
        {
            hazards.push_back(FreezeSpot(member, spot->second));
            continue;
        }

        if (member)
            hazards.push_back(member->GetPosition());

        if (walks)
            hazards.push_back(spot->second);
    }

    return hazards;
}

int32 BeaconMs(SgState const& st, Player* bot)
{
    int32 soonest = -1;
    for (ObjectGuid const& guid : st.beaconed)
        if (Player* member = PlayerOf(bot, guid))
            if (int32 const left = BeaconLeft(member); soonest < 0 || left < soonest)
                soonest = left;

    return soonest;
}

int32 NextTombMs(SgState const& st, Player* bot, TombInfo const& tomb, uint32 now)
{
    int32 const beacon = BeaconMs(st, bot);
    return beacon >= 0 ? beacon : std::max(static_cast<int32>(tomb.seenMs - now) + TOMB_GAP_MS, BEACON_LASTS_MS);
}
}
