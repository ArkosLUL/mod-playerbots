/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FrostGiantState.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "FrostGiantStateWrite.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "Playerbots.h"
#include "Timer.h"

namespace IccFrostGiant
{
namespace
{
constexpr uint32 RFG_UPDATE_MS = 250;

Player* Find(std::vector<Player*> const& members, ObjectGuid guid)
{
    auto const found = std::find_if(members.begin(), members.end(), [guid](Player* p) { return p->GetGUID() == guid; });
    return found == members.end() ? nullptr : *found;
}

bool IsEmpty(Position const& pos) { return !pos.GetPositionX() && !pos.GetPositionY(); }

Position PairSpot(Player* carrier, Player* partner, std::vector<Player*> const& members, Creature* giant,
                  RfgState const& state)
{
    std::vector<EncounterHelpers::HazardCircle> circles;
    for (Player* member : members)
        if (member != carrier && member != partner)
            circles.push_back({member->GetPosition(), RFG_PLAGUE_CLEAR});

    for (auto const& [guid, spot] : state.spots)
        if (guid != carrier->GetGUID())
            circles.push_back({spot, RFG_PLAGUE_CLEAR});

    auto seesGiant = [giant, carrier](float x, float y)
    { return giant->GetExactDist2d(x, y) <= RFG_SPOT_GIANT_MAX && giant->IsWithinLOS(x, y, carrier->GetPositionZ()); };

    Position const here = partner->GetPosition();
    auto insideCircle = [&here](EncounterHelpers::HazardCircle const& circle)
    { return circle.first.GetExactDist2d(here) < circle.second; };
    bool const clear = std::none_of(circles.begin(), circles.end(), insideCircle);
    if (clear && seesGiant(here.GetPositionX(), here.GetPositionY()))
        return here;

    Position const prefer = giant->GetPosition();
    return EncounterHelpers::FindNearestPositionClearOfHazards(carrier, circles, RFG_SPOT_SWEEP, 2.0f,
                                                               static_cast<float>(M_PI) / 8.0f, &prefer, seesGiant);
}

void RfgUpdatePartners(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    RfgState& state = sRfgState.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (state.updatedMs && getMSTimeDiff(state.updatedMs, now) < RFG_UPDATE_MS)
        return;
    state.updatedMs = now;

    std::vector<Player*> const members = MembersOnMap(bot);

    std::vector<ObjectGuid> released;
    for (auto const& [carrierGuid, partnerGuid] : state.partners)
    {
        Player* carrier = Find(members, carrierGuid);
        Player* partner = Find(members, partnerGuid);
        if (!carrier || !Carries(carrier) || !partner || Carries(partner))
            released.push_back(carrierGuid);
    }

    for (ObjectGuid const& carrier : released)
        state.partners.erase(carrier);

    std::vector<ObjectGuid> dropped;
    for (auto const& [carrierGuid, spot] : state.spots)
    {
        auto const pair = state.partners.find(carrierGuid);
        Player* carrier = Find(members, carrierGuid);
        Player* partner = pair == state.partners.end() ? nullptr : Find(members, pair->second);
        bool const late = getMSTimeDiff(state.spotSince[carrierGuid], now) > RFG_SPOT_BUDGET_MS;
        bool const placed = carrier && partner && carrier->GetExactDist2d(spot) <= RFG_SPOT_ARRIVE + 1.0f &&
                            partner->GetExactDist2d(spot) <= RFG_SPOT_ARRIVE + 1.0f;
        if (!partner || (late && !placed))
            dropped.push_back(carrierGuid);
    }

    for (ObjectGuid const& carrier : dropped)
    {
        state.spots.erase(carrier);
        state.spotSince.erase(carrier);
        state.apart.erase(carrier);
    }

    std::vector<Player*> carriers;
    for (Player* member : members)
        if (Carries(member) && !state.partners.count(member->GetGUID()))
            carriers.push_back(member);

    std::sort(carriers.begin(), carriers.end(), [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); });

    Creature* giant = RfgGiant(botAI);
    for (Player* carrier : carriers)
    {
        auto better = [carrier](Player* a, Player* b)
        {
            if (Cured(a) != Cured(b))
                return Cured(a);

            float const distA = carrier->GetExactDist2d(a);
            float const distB = carrier->GetExactDist2d(b);
            return distA != distB ? distA < distB : a->GetGUID() < b->GetGUID();
        };

        Player* best = nullptr;
        for (bool const tanks : {false, true})
        {
            for (Player* candidate : members)
            {
                if (candidate == carrier || Carries(candidate) || IsTankPlayer(candidate) != tanks ||
                    (IsTankPlayer(carrier) && !IsDutyBot(candidate)))
                    continue;

                bool taken = false;
                for (auto const& pair : state.partners)
                    taken = taken || pair.second == candidate->GetGUID();

                if (!taken && (!best || better(candidate, best)))
                    best = candidate;
            }

            if (best)
                break;
        }

        if (!best)
            continue;

        state.partners[carrier->GetGUID()] = best->GetGUID();
        if (!giant || IsTankPlayer(carrier) || IsTankPlayer(best) || !IsDutyBot(carrier) || !IsDutyBot(best))
            continue;

        Position const spot = PairSpot(carrier, best, members, giant, state);
        if (!IsEmpty(spot))
        {
            state.spots[carrier->GetGUID()] = spot;
            state.spotSince[carrier->GetGUID()] = now;
            state.apart.insert(carrier->GetGUID());
        }
    }
}
}

void RfgTick(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->GetInstanceId())
        return;

    Creature* giant = RfgGiant(botAI);
    if (!giant)
    {
        if (sRfgState.Find(bot->GetInstanceId()))
            sRfgState.Reset(bot->GetInstanceId());
        return;
    }

    IccMarkPull(bot, giant, "rotting-frost-giant");
    RfgUpdatePartners(botAI);
}
}
