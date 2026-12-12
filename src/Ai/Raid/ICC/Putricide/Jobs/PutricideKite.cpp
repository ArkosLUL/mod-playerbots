/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideKite.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iterator>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PutricideDodge.h"
#include "PutricideState.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccPutricide
{
namespace
{
constexpr float KITE_LEG = 10.0f;
constexpr float KITE_MIN_TRAVEL = 4.0f;
constexpr float KITE_HAZARD_MARGIN = 1.5f;
constexpr float KITE_CONTINUITY = 0.3f;
constexpr int KITE_TURNS_DEG[] = {0, 20, -20, 40, -40, 60, -60, 80, -80, 100, -100, 120, -120};
constexpr float KITE_KEEP_DOT = -0.2f;

struct LegPass
{
    bool forward;
    bool overSoft;
    bool endInSoft;
    bool strict;
    char const* branch;
};

constexpr LegPass KITE_PASSES[] = {{true, false, false, true, nullptr},
                                   {true, true, false, true, "puddle"},
                                   {true, true, true, true, "wade"},
                                   {false, false, false, true, "back"},
                                   {false, false, false, false, "cross"}};

bool IsSoftHazard(Hazard const& hazard)
{
    return std::strcmp(hazard.kind, "puddle") == 0 || std::strcmp(hazard.kind, "gas") == 0;
}

bool LegCrosses(std::vector<Hazard> const& hazards, Position const& from, Position const& to, float margin)
{
    return std::any_of(hazards.begin(), hazards.end(),
                       [&](Hazard const& hazard)
                       {
                           return hazard.at.GetExactDist2d(from) >= hazard.radius + margin &&
                                  SegmentCrossesCircle(from, to, {hazard.at, hazard.radius + margin});
                       });
}
}

bool IsPpKiter(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    return st && KiteCloud(*st, botAI->GetBot()) != nullptr;
}

bool GetPpKiteLeg(PlayerbotAI* botAI, Position& spot, char const*& branch)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* cloud = st ? KiteCloud(*st, bot) : nullptr;
    if (!cloud)
        return false;

    Position const here = bot->GetPosition();
    float ax = here.GetPositionX() - cloud->GetPositionX();
    float ay = here.GetPositionY() - cloud->GetPositionY();
    float length = std::sqrt(ax * ax + ay * ay);
    if (length < 0.5f)
    {
        ax = here.GetPositionX() - ICC_PP_CENTER.GetPositionX();
        ay = here.GetPositionY() - ICC_PP_CENTER.GetPositionY();
        length = std::max(0.5f, std::sqrt(ax * ax + ay * ay));
    }

    ax /= length;
    ay /= length;

    Position last;
    auto const dir = st->kiteDir.find(bot->GetGUID());
    if (dir != st->kiteDir.end())
        last = dir->second;

    std::vector<Hazard> hazards;
    FloorHazards(*st, getMSTime(), hazards);
    std::vector<Hazard> hard;
    std::copy_if(hazards.begin(), hazards.end(), std::back_inserter(hard),
                 [](Hazard const& hazard) { return !IsSoftHazard(hazard); });

    float const cx = ICC_PP_CENTER.GetPositionX();
    float const cy = ICC_PP_CENTER.GetPositionY();
    for (LegPass const& pass : KITE_PASSES)
    {
        std::vector<Hazard> const& crossed = pass.overSoft ? hard : hazards;
        std::vector<Hazard> const& landed = pass.endInSoft ? hard : hazards;
        bool found = false;
        float bestScore = 0.0f;
        for (int const turn : KITE_TURNS_DEG)
        {
            float const angle = turn * PI_F / 180.0f;
            float const dx = ax * std::cos(angle) - ay * std::sin(angle);
            float const dy = ax * std::sin(angle) + ay * std::cos(angle);
            float px = here.GetPositionX() + dx * KITE_LEG;
            float py = here.GetPositionY() + dy * KITE_LEG;
            bool clamped = false;
            float const out = std::sqrt((px - cx) * (px - cx) + (py - cy) * (py - cy));
            if (out > PP_KITE_RADIUS)
            {
                px = cx + (px - cx) * PP_KITE_RADIUS / out;
                py = cy + (py - cy) * PP_KITE_RADIUS / out;
                clamped = true;
            }

            Position const to(px, py, ICC_PP_CENTER.GetPositionZ());
            float const travel = here.GetExactDist2d(to);
            if (travel < KITE_MIN_TRAVEL)
                continue;

            if (pass.strict &&
                (Covered(landed, to, KITE_HAZARD_MARGIN) || LegCrosses(crossed, here, to, KITE_HAZARD_MARGIN)))
                continue;

            float const lx = (px - here.GetPositionX()) / travel;
            float const ly = (py - here.GetPositionY()) / travel;
            float const away = lx * ax + ly * ay;
            float const continuity = lx * last.GetPositionX() + ly * last.GetPositionY();
            if (pass.forward && (continuity < 0.0f || away <= KITE_KEEP_DOT))
                continue;

            float const score = away + KITE_CONTINUITY * continuity;
            if (!found || score > bestScore)
            {
                found = true;
                bestScore = score;
                spot = to;
                branch = pass.branch ? pass.branch : (clamped ? "wall" : "away");
            }
        }

        if (found)
            return true;
    }

    branch = "none";
    return false;
}

bool IsPpKiteLegSafe(PlayerbotAI* botAI, Position const& spot)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* cloud = st ? KiteCloud(*st, bot) : nullptr;
    if (!cloud)
        return false;

    std::vector<Hazard> hazards;
    FloorHazards(*st, getMSTime(), hazards);
    if (Covered(hazards, spot, 0.0f))
        return false;

    float const ax = bot->GetPositionX() - cloud->GetPositionX();
    float const ay = bot->GetPositionY() - cloud->GetPositionY();
    float const lx = spot.GetPositionX() - bot->GetPositionX();
    float const ly = spot.GetPositionY() - bot->GetPositionY();
    float const norm = std::sqrt(ax * ax + ay * ay) * std::sqrt(lx * lx + ly * ly);
    return norm < 0.01f || (ax * lx + ay * ly) / norm > KITE_KEEP_DOT;
}
}
