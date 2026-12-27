/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadHazards.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "NaxxInterrupts.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include <algorithm>
#include <array>

namespace NaxxKelthuzad
{
namespace
{
struct Hazard
{
    Point at;
    float inside;
    float outside;
};

constexpr float FISSURE_INSIDE = 5.5f;
constexpr float FISSURE_OUTSIDE = 6.25f;
constexpr float WEAVER_INSIDE = 9.0f;
constexpr float WEAVER_OUTSIDE = 12.0f;
constexpr float WALK_PAST = 1.0f;

constexpr int STEP_TURNS = 16;
constexpr float STEP_TOLERANCE = 0.5f;
constexpr float STEP_SPREAD = 10.5f;
constexpr float CROWD_COST = 2.0f;
constexpr float OUTWARDS_MOST = 1.0f;
constexpr float ADDS_STEP_MOST = 16.0f;
constexpr float HIS_REACH = 8.6f;

constexpr uint32 SPELL_DIVINE_SHIELD = 642;
constexpr uint32 SPELL_ICE_BLOCK = 45438;
constexpr uint32 SPELL_DISPERSION = 47585;
constexpr std::array<uint32, 3> FROZEN_SHIELDS = {SPELL_DIVINE_SHIELD, SPELL_ICE_BLOCK, SPELL_DISPERSION};

constexpr float INNER_FLOOR = 141.29f;
constexpr float OUTER_FLOOR = 142.02f;
constexpr float INNER_FLOOR_YARDS = 15.0f;
constexpr float OUTER_FLOOR_YARDS = 20.0f;

std::vector<Hazard> HazardsFor(Player* bot)
{
    FightView const& view = ViewOf(bot);
    std::vector<Hazard> hazards;
    for (Creature* fissure : view.fissures)
        hazards.push_back({At(fissure), FISSURE_INSIDE, FISSURE_OUTSIDE});

    if (InAddsPhase(bot) && StandsOff(bot))
        for (Creature* weaver : view.weavers)
            hazards.push_back({At(weaver), WEAVER_INSIDE, WEAVER_OUTSIDE});

    return hazards;
}

bool InHazard(std::vector<Hazard> const& hazards, Point at)
{
    return std::any_of(hazards.begin(), hazards.end(),
                       [at](Hazard const& hazard) { return Distance(hazard.at, at) < hazard.inside; });
}

bool Crosses(Player* bot, Hazard const& hazard, Point to)
{
    Position const goal(to.x, to.y, bot->GetPositionZ());
    Position const middle(hazard.at.x, hazard.at.y, bot->GetPositionZ());
    return EncounterHelpers::SegmentCrossesCircle(bot->GetPosition(), goal, {middle, hazard.inside - WALK_PAST});
}

bool WalksInto(Player* bot, std::vector<Hazard> const& hazards, Point to)
{
    return std::any_of(hazards.begin(), hazards.end(),
                       [=](Hazard const& hazard)
                       {
                           return Distance(hazard.at, At(bot)) > hazard.inside - WALK_PAST &&
                                  Crosses(bot, hazard, to);
                       });
}

bool StaysAtWork(Player* bot, Point spot)
{
    if (InAddsPhase(bot))
        return Distance(MIDDLE, spot) <= ADDS_STEP_MOST;

    if (StandsOff(bot))
        return Distance(MIDDLE, spot) <= Distance(MIDDLE, At(bot)) + OUTWARDS_MOST;

    return HoldsGuardians(bot) || Distance(KelthuzadStateOf(bot).anchor.at, spot) <= HIS_REACH;
}

std::optional<Point> StepSpot(Player* bot, std::vector<Hazard> const& hazards)
{
    Point const here = At(bot);
    std::vector<Point> spots;
    for (Hazard const& hazard : hazards)
        for (int turn = 0; turn < STEP_TURNS && Distance(hazard.at, here) < hazard.inside; ++turn)
            spots.push_back(Ahead(hazard.at, Bearing(hazard.at, here) + turn * 2.0f * RAID_PI / STEP_TURNS,
                                  hazard.outside));

    std::vector<Player*> const raid = LivingRaiders(bot);
    float const spread = InAddsPhase(bot) ? 0.0f : STEP_SPREAD;
    auto const cost = [&](Point spot)
    {
        float crowd = 0.0f;
        for (Player* other : raid)
            if (other != bot)
                crowd = std::max(crowd, spread - Distance(At(other), spot));

        return Distance(here, spot) + crowd * CROWD_COST;
    };
    auto const clear = [&hazards](Point spot) { return !InHazard(hazards, spot); };
    auto const safe = [&](Point spot) { return clear(spot) && !WalksInto(bot, hazards, spot); };
    std::optional<Point> best =
        CheapestStand(spots, cost, [&](Point spot) { return safe(spot) && StaysAtWork(bot, spot); });
    if (!best)
        best = CheapestStand(spots, cost, safe);

    return best ? best : CheapestStand(spots, cost, clear);
}

std::optional<Stand> StepOf(Player* bot)
{
    auto const& steps = KelthuzadStateOf(bot).steps;
    auto const step = steps.find(bot->GetGUID());
    return step == steps.end() ? std::nullopt : std::optional<Stand>(step->second);
}
}

float FloorZ(Point at)
{
    float const slope = (Distance(MIDDLE, at) - INNER_FLOOR_YARDS) / (OUTER_FLOOR_YARDS - INNER_FLOOR_YARDS);
    return INNER_FLOOR + std::clamp(slope, 0.0f, 1.0f) * (OUTER_FLOOR - INNER_FLOOR);
}

std::optional<Stand> FissureStep(Player* bot) { return InFight(bot) ? StepOf(bot) : std::nullopt; }

uint32 FrozenShield(Player* bot)
{
    if (!FissureStep(bot) || !Frozen(bot))
        return 0;

    auto const shield = std::find_if(FROZEN_SHIELDS.begin(), FROZEN_SHIELDS.end(),
                                     [bot](uint32 spellId)
                                     { return bot->HasSpell(spellId) && !bot->GetSpellHistory()->HasCooldown(spellId); });
    return shield == FROZEN_SHIELDS.end() ? 0 : *shield;
}

bool RaiseFrozenShield(Player* bot) { return AiOf(bot)->CastSpell(FrozenShield(bot), bot); }

std::optional<Stand> WeaverStep(Player* bot) { return InAddsPhase(bot) ? StepOf(bot) : std::nullopt; }

bool WayBlocked(Player* bot, Point to)
{
    std::vector<Hazard> const hazards = HazardsFor(bot);
    return InHazard(hazards, to) || std::any_of(hazards.begin(), hazards.end(),
                                                [=](Hazard const& hazard) { return Crosses(bot, hazard, to); });
}

void CutCastsInFissures(Player* bot)
{
    std::vector<Creature*> const& fissures = ViewOf(bot).fissures;
    if (fissures.empty())
        return;

    for (Player* member : LivingRaiders(bot))
        if (IsDutyBot(member) && std::any_of(fissures.begin(), fissures.end(),
                                             [member](Creature* fissure)
                                             { return Distance(At(fissure), At(member)) < FISSURE_INSIDE; }))
            CutCast(member);
}

void DropTankShield(Player* bot)
{
    if (!ViewOf(bot).fissures.empty() && PlayerbotAI::IsTank(bot) && !Frozen(bot) && !FissureStep(bot))
        bot->RemoveAurasDueToSpell(SPELL_DIVINE_SHIELD);
}

void UpdateStep(KelthuzadEncounterState& state, Player* bot)
{
    std::vector<Hazard> const hazards = HazardsFor(bot);
    if (!InHazard(hazards, At(bot)))
    {
        state.steps.erase(bot->GetGUID());
        return;
    }

    auto const known = state.steps.find(bot->GetGUID());
    if (known != state.steps.end() && !InHazard(hazards, known->second.at))
        return;

    std::optional<Point> const spot = StepSpot(bot, hazards);
    if (spot)
        state.steps[bot->GetGUID()] = Stand{*spot, STEP_TOLERANCE, InFight(bot), FloorZ(*spot)};
    else
        state.steps.erase(bot->GetGUID());
}
}
