/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SavianaAirPhase.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "SavianaCommon.h"
#include "SavianaPlaces.h"
#include "Timer.h"

using namespace RsMiniboss;

namespace RsSaviana
{
namespace
{
constexpr float RUN_DISTANCE = 18.0f;
constexpr uint32 RUN_COUNT = 7;
constexpr float RUN_DEGREES[RUN_COUNT] = {0.0f, 45.0f, 135.0f, 180.0f, 225.0f, 270.0f, 315.0f};
constexpr float RUN_Z[RUN_COUNT] = {78.6f, 78.7f, 78.6f, 78.0f, 76.5f, 75.6f, 76.9f};

constexpr float BLAST_CLEAR = 11.5f;
constexpr float CONFUSED_CLEAR = 9.5f;
constexpr uint32 STANDS_STILL_MS = 2000;
constexpr uint32 STILL_NEAR_MS = 3500;
constexpr float STEP_RANGE = 20.0f;

bool InHazard(std::vector<EncounterHelpers::HazardCircle> const& hazards, Position const& spot)
{
    return std::any_of(hazards.begin(), hazards.end(),
                       [&spot](EncounterHelpers::HazardCircle const& hazard)
                       { return hazard.first.GetExactDist2d(spot) < hazard.second; });
}

void AssignRuns(SavianaState& state, std::vector<Player*> const& members)
{
    std::array<bool, RUN_COUNT + 1> taken{};
    for (auto const& [guid, run] : state.run)
        taken[run] = true;

    std::vector<Player*> open;
    std::vector<Player*> playersOut;
    for (Player* member : members)
    {
        if (!member->HasAura(SPELL_FLAME_BEACON) || member->GetGUID() == state.seat.tank)
            continue;

        if (!IsDutyBot(member))
            playersOut.push_back(member);
        else if (!state.run.count(member->GetGUID()))
            open.push_back(member);
    }

    auto const crowded = [&playersOut](Position const& spot)
    {
        return std::any_of(playersOut.begin(), playersOut.end(),
                           [&spot](Player* player) { return player->GetExactDist2d(spot) < BLAST_CLEAR; });
    };

    while (!open.empty())
    {
        auto runner = open.end();
        uint32 pick = 0;
        float pickCost = 0.0f;
        for (auto member = open.begin(); member != open.end(); ++member)
        {
            for (uint32 run = 1; run <= RUN_COUNT; ++run)
            {
                if (taken[run])
                    continue;

                Position const spot = SavianaRunSpot(run);
                float const cost = (*member)->GetExactDist2d(spot) + (crowded(spot) ? 2.0f * RUN_DISTANCE : 0.0f);
                if (!pick || cost < pickCost)
                {
                    runner = member;
                    pick = run;
                    pickCost = cost;
                }
            }
        }

        if (!pick)
            return;

        taken[pick] = true;
        state.run.Set((*runner)->GetGUID(), pick);
        open.erase(runner);
    }
}
}

Position SavianaRunSpot(uint32 run)
{
    Position spot = Around(SAV_STACK, RUN_DEGREES[run - 1], RUN_DISTANCE);
    spot.m_positionZ = RUN_Z[run - 1];
    return spot;
}

void TrackSavianaMarks(SavianaState& state, std::vector<Player*> const& members, uint32 now)
{
    state.hazards.clear();
    std::vector<ObjectGuid> over;
    for (Player* member : members)
    {
        ObjectGuid const guid = member->GetGUID();
        bool const marked = member->HasAura(SPELL_FLAME_BEACON);
        bool const blasted = member->HasAura(SPELL_SAV_BLAST);
        if (marked)
        {
            state.marks.insert(guid);
            state.markedThisFlight.insert(guid);
            uint32 const age = getMSTimeDiff(state.markedSinceMs.try_emplace(guid, now).first->second, now);
            if (age >= STILL_NEAR_MS || (age >= STANDS_STILL_MS && !member->isMoving()))
                state.hazards.emplace_back(member->GetPosition(), BLAST_CLEAR);
        }
        else
        {
            state.marks.erase(guid);
            state.markedSinceMs.erase(guid);
        }

        if (blasted)
        {
            state.hazards.emplace_back(member->GetPosition(), CONFUSED_CLEAR);
            if (!state.markedThisFlight.count(guid))
                state.caught.insert(guid);
        }
        else
            state.caught.erase(guid);

        if (!marked && !blasted && state.run.count(guid))
            over.push_back(guid);
    }

    for (auto const& [guid, run] : state.run)
        if (std::none_of(members.begin(), members.end(), [&guid](Player* member) { return member->GetGUID() == guid; }))
            over.push_back(guid);
    for (ObjectGuid const& guid : over)
        state.run.erase(guid);

    AssignRuns(state, members);
}

void UpdateSavianaStep(SavianaState& state, Player* bot)
{
    ObjectGuid const guid = bot->GetGUID();
    Position home;
    bool const steps = bot->IsAlive() && IsDutyBot(bot) && !state.hazards.empty() && guid != state.seat.tank &&
                       !state.run.count(guid) && !bot->HasAura(SPELL_SAV_BLAST) && SavianaPlaceSpot(state, bot, home);
    auto const step = state.steps.find(guid);
    bool const homeHot = steps && InHazard(state.hazards, home);
    bool const hot = steps && InHazard(state.hazards, bot->GetPosition());
    if (!steps || (!homeHot && !hot))
    {
        if (step != state.steps.end())
            state.steps.erase(step);

        NoteDerived(bot, "sav.step", "0");
        return;
    }

    if (step != state.steps.end() && !InHazard(state.hazards, step->second))
        return;

    if (!hot)
        state.steps[guid] = bot->GetPosition();
    else if (!homeHot)
        state.steps[guid] = home;
    else
    {
        std::vector<EncounterHelpers::HazardCircle> circles = state.hazards;
        for (auto const& [runner, run] : state.run)
            circles.emplace_back(SavianaRunSpot(run), BLAST_CLEAR);

        EncounterHelpers::HazardSweepCache sweep;
        Position const spot = EncounterHelpers::FindNearestPositionClearOfHazards(
            bot, circles, STEP_RANGE, 2.0f, static_cast<float>(M_PI) / 8.0f, &home, {}, &sweep);
        if (spot == Position())
        {
            state.steps.erase(guid);
            NoteDerived(bot, "sav.step", "stuck");
            return;
        }

        state.steps[guid] = spot;
    }

    NoteDerived(bot, "sav.step", "1");
}
}
