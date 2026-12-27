/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThorimCamp.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <unordered_map>
#include <utility>
#include <vector>

#include "EncounterHelpers.h"
#include "Group.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "ThorimBlizzard.h"
#include "ThorimFrostNova.h"
#include "ThorimLightning.h"
#include "ThorimOpening.h"
#include "ThorimStands.h"
#include "ThorimState.h"
#include "Timer.h"
#include "Unit.h"

using namespace EncounterHelpers;

namespace UldThorim
{
namespace
{
std::array<Position, 7> const ULDUAR_THORIM_THUNDER_ORB_SPOTS = {
    Position(2145.50f, -222.62f, 433.30f), Position(2164.20f, -233.47f, 433.30f),
    Position(2164.55f, -293.00f, 433.30f), Position(2105.04f, -292.56f, 433.30f),
    Position(2092.95f, -263.00f, 433.30f), Position(2104.94f, -233.44f, 433.30f),
    Position(2124.30f, -222.60f, 433.30f)};

std::array<uint8, 3> const ULDUAR_THORIM_CHAIN_WAIT_ORBS = {0, 1, 2};

std::array<uint8, 4> const ULDUAR_THORIM_HEALER_SLOTS = {1, 3, 5, 6};

bool ThorimThunderOrbIndex(Unit* orb, uint8& index)
{
    for (size_t i = 0; i < ULDUAR_THORIM_THUNDER_ORB_SPOTS.size(); ++i)
    {
        if (ULDUAR_THORIM_THUNDER_ORB_SPOTS[i].GetExactDist2d(orb->GetPositionX(), orb->GetPositionY()) <=
            ULDUAR_THORIM_THUNDER_ORB_MATCH_RADIUS)
        {
            index = static_cast<uint8>(i);
            return true;
        }
    }

    return false;
}

bool ThorimChainWaitOrb(uint8 orbIndex)
{
    return std::find(ULDUAR_THORIM_CHAIN_WAIT_ORBS.begin(), ULDUAR_THORIM_CHAIN_WAIT_ORBS.end(), orbIndex) !=
           ULDUAR_THORIM_CHAIN_WAIT_ORBS.end();
}

bool ThorimHealerSlot(uint8 slot)
{
    return std::find(ULDUAR_THORIM_HEALER_SLOTS.begin(), ULDUAR_THORIM_HEALER_SLOTS.end(), slot) !=
           ULDUAR_THORIM_HEALER_SLOTS.end();
}

struct CampHazards
{
    Unit* orb = nullptr;
    float coneBearing = 0.0f;
    bool nova = false;
    bool tanked = false;
};

struct CampCandidate
{
    Position spot;
    float cost = 0.0f;
    float late = 0.0f;
    float bodyGap = 0.0f;
    bool floorChecked = false;
    bool refused = false;
};

struct CampMover
{
    uint8 slot = 0;
    Player* walker = nullptr;
    std::vector<CampCandidate> candidates;
};

struct CampPlan
{
    std::vector<std::pair<uint8, Position>> spots;
    float cost = 0.0f;
    float late = 0.0f;
};

struct CampPass
{
    float separation;
    float bodyClearance;
};

std::array<CampPass, 5> const ULDUAR_THORIM_CAMP_PASSES = {
    {{11.0f, 9.0f}, {10.0f, 9.0f}, {9.2f, 9.0f}, {8.6f, 8.3f}, {0.0f, 0.0f}}};

using CampHolders = std::array<std::vector<Player*>, ULDUAR_THORIM_RANGED_SLOTS>;

bool CampSpotCovered(ThorimEncounterState const& state, Player* bot, Unit* boss, CampHazards const& hazards,
                     Position const& spot)
{
    if (hazards.orb && InLightningChargeConeRanged(
                           BearingFromBoss(boss, spot.GetPositionX(), spot.GetPositionY()), hazards.coneBearing))
        return true;

    if (hazards.nova && state.sifSpot.GetExactDist2d(&spot) <
                            ULDUAR_THORIM_FROST_NOVA_STEP_RADIUS - ULDUAR_THORIM_FROST_NOVA_STEP_ARRIVE)
        return true;

    if (ThorimSpotUnderBlizzard(bot, spot) || ThorimRingBlizzardAhead(bot, spot))
        return true;

    float const range = boss->GetExactDist2d(&spot);
    return hazards.tanked &&
           (range > ULDUAR_THORIM_CAMP_SPOT_LEAVE_FAR || range < ULDUAR_THORIM_CAMP_SPOT_LEAVE_NEAR);
}

bool CampSpotClear(ThorimEncounterState const& state, Player* bot, Unit* boss, CampHazards const& hazards,
                   Position const& spot)
{
    float const x = spot.GetPositionX();
    float const y = spot.GetPositionY();
    float const range = boss->GetExactDist2d(x, y);
    if (x < ULDUAR_THORIM_ARENA_BOX_MIN_X || x > ULDUAR_THORIM_ARENA_BOX_MAX_X || y < ULDUAR_THORIM_ARENA_BOX_MIN_Y ||
        y > ULDUAR_THORIM_ARENA_BOX_MAX_Y || range > ULDUAR_THORIM_CAMP_MAX_BOSS_RANGE ||
        range < ULDUAR_THORIM_CAMP_SPOT_MIN_BOSS_RANGE)
        return false;

    float const halfWidth = ULDUAR_THORIM_LIGHTNING_CHARGE_CONE_ANGLE / 2.0f + ULDUAR_THORIM_CAMP_SPOT_CONE_MARGIN;
    if (hazards.orb && AbsAngleDelta(BearingFromBoss(boss, x, y), hazards.coneBearing) <= halfWidth)
        return false;

    if (hazards.nova && state.sifSpot.GetExactDist2d(x, y) < ULDUAR_THORIM_FROST_NOVA_STEP_RADIUS)
        return false;

    return !ThorimSpotUnderBlizzard(bot, spot) && !ThorimRingBlizzardAhead(bot, spot);
}

float CampReach(ThorimEncounterState const& state, Unit* boss, CampHazards const& hazards,
                std::vector<Player*> const& holders)
{
    float reach = ULDUAR_THORIM_CAMP_SPOT_SEARCH;
    uint32 const now = getMSTime();
    int32 const novaLeftMs = hazards.nova ? static_cast<int32>(state.sifNovaMs - now) : 0;
    uint8 orbIndex = 0;
    bool const waits = hazards.orb && ThorimThunderOrbIndex(hazards.orb, orbIndex) && ThorimChainWaitOrb(orbIndex) &&
                       ThorimChainWaitDue(state, boss);
    for (Player* holder : holders)
    {
        if (hazards.orb)
            reach = std::min(reach, ThorimConeReach(holder, waits ? ThorimChainWaitSetOff(state, boss) : now));
        else if (novaLeftMs > 0)
            reach = std::min(reach, holder->GetSpeed(MOVE_RUN) * static_cast<float>(novaLeftMs) / 1000.0f);
    }

    return reach;
}

std::vector<CampCandidate> CampCandidates(ThorimEncounterState const& state, Unit* boss, CampHazards const& hazards,
                                          uint8 slot, Player* walker, float reach, std::vector<Position> const& bodies)
{
    std::vector<CampCandidate> candidates;
    Position const& home = RangedSpot(slot);
    float const angleStep = 2.0f * static_cast<float>(M_PI) / static_cast<float>(ULDUAR_THORIM_CAMP_ANGLES);
    for (float distance = 0.0f; distance <= ULDUAR_THORIM_CAMP_SPOT_SEARCH; distance += ULDUAR_THORIM_CAMP_SPOT_STEP)
    {
        for (uint8 turn = 0; turn < (distance > 0.0f ? ULDUAR_THORIM_CAMP_ANGLES : 1); ++turn)
        {
            float const angle = angleStep * static_cast<float>(turn);
            CampCandidate candidate;
            candidate.spot = Position(walker->GetPositionX() + distance * std::cos(angle),
                                      walker->GetPositionY() + distance * std::sin(angle), walker->GetPositionZ());
            if (!CampSpotClear(state, walker, boss, hazards, candidate.spot))
                continue;

            candidate.bodyGap = std::numeric_limits<float>::max();
            for (Position const& body : bodies)
                candidate.bodyGap = std::min(candidate.bodyGap, candidate.spot.GetExactDist2d(&body));

            candidate.late = std::max(0.0f, distance - reach);
            candidate.cost = distance + ULDUAR_THORIM_CAMP_HOME_COST * home.GetExactDist2d(&candidate.spot) +
                             ULDUAR_THORIM_CAMP_LATE_COST * candidate.late;
            if (ThorimBlizzardTrailDistance(candidate.spot) < ULDUAR_THORIM_RING_BLIZZARD_CLEARANCE)
                candidate.cost += ULDUAR_THORIM_CAMP_TRAIL_COST;

            if (ThorimHealerSlot(slot))
                candidate.cost +=
                    ULDUAR_THORIM_CAMP_HEALER_COST *
                    std::max(0.0f, boss->GetExactDist2d(&candidate.spot) - ULDUAR_THORIM_CAMP_HEALER_BOSS_RANGE);

            candidates.push_back(candidate);
        }
    }

    return candidates;
}

bool CampFloorHolds(Player* walker, CampCandidate& candidate)
{
    if (candidate.floorChecked)
        return !candidate.refused;

    candidate.floorChecked = true;
    float x = candidate.spot.GetPositionX();
    float y = candidate.spot.GetPositionY();
    float z = candidate.spot.GetPositionZ();
    bool const passable = walker->GetExactDist2d(x, y) < ULDUAR_THORIM_CAMP_SPOT_FLOOR_SLIP ||
                          walker->GetMap()->CheckCollisionAndGetValidCoords(
                              walker, walker->GetPositionX(), walker->GetPositionY(), walker->GetPositionZ(), x, y, z);
    candidate.refused =
        !passable || candidate.spot.GetExactDist2d(x, y) > ULDUAR_THORIM_CAMP_SPOT_FLOOR_SLIP ||
        std::fabs(z - ULDUAR_THORIM_NEAR_ARENA_CENTER.GetPositionZ()) > ULDUAR_THORIM_ARENA_FLOOR_LIFT;
    if (!candidate.refused)
        candidate.spot = Position(candidate.spot.GetPositionX(), candidate.spot.GetPositionY(), z);

    return !candidate.refused;
}

CampCandidate* CheapestCampCandidate(CampMover& mover, std::vector<std::pair<uint8, Position>> const& taken,
                                     CampPass const& pass, float& bestCost)
{
    float const jump = ULDUAR_THORIM_CHAIN_LIGHTNING_JUMP + 2.0f * DEFAULT_COMBAT_REACH;
    while (true)
    {
        CampCandidate* best = nullptr;
        for (CampCandidate& candidate : mover.candidates)
        {
            if (candidate.refused || candidate.bodyGap < pass.bodyClearance)
                continue;

            float cost = candidate.cost;
            bool apart = true;
            for (std::pair<uint8, Position> const& other : taken)
            {
                if (candidate.spot.GetExactDist2d(&other.second) < pass.separation)
                {
                    apart = false;
                    break;
                }

                if (ThorimSegmentDistance2d(other.second, *mover.walker, candidate.spot) <= jump)
                    cost += ULDUAR_THORIM_CAMP_PASS_COST;
            }

            if (!apart || (best && cost >= bestCost))
                continue;

            best = &candidate;
            bestCost = cost;
        }

        if (!best || CampFloorHolds(mover.walker, *best))
            return best;
    }
}

bool PlaceCampMovers(std::vector<CampMover>& movers, std::vector<std::pair<uint8, Position>> const& kept,
                     CampPlan& plan)
{
    bool found = false;
    float relaxed = 0.0f;
    for (CampPass const& pass : ULDUAR_THORIM_CAMP_PASSES)
    {
        for (size_t first = 0; first < movers.size(); ++first)
        {
            CampPlan trial;
            trial.spots = kept;
            trial.cost = relaxed;
            bool placed = true;
            for (size_t turn = 0; turn < movers.size() && placed; ++turn)
            {
                CampMover& mover = movers[(first + turn) % movers.size()];
                float cost = 0.0f;
                CampCandidate const* best = CheapestCampCandidate(mover, trial.spots, pass, cost);
                placed = best != nullptr;
                if (!placed)
                    break;

                trial.spots.emplace_back(mover.slot, best->spot);
                trial.cost += cost;
                trial.late += best->late;
            }

            if (!placed || (found && trial.cost >= plan.cost))
                continue;

            plan = trial;
            found = true;
        }

        if (found && plan.late <= 0.0f)
            return true;

        relaxed += ULDUAR_THORIM_CAMP_TIGHTER_COST;
    }

    return found;
}

void GatherCampBodies(ThorimEncounterState const& state, Player* bot, CampHolders& holders,
                      std::vector<Position>& bodies)
{
    for (GroupReference* ref = bot->GetGroup() ? bot->GetGroup()->GetFirstMember() : nullptr; ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!MemberCounts(member, bot->GetInstanceId()) || !member->IsInWorld() ||
            member->GetPositionZ() > ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD)
            continue;

        if (!TakesRangedSpot(member))
        {
            bodies.push_back(member->GetPosition());
            continue;
        }

        auto const itr = state.rangedSlots.find(member->GetGUID());
        if (itr != state.rangedSlots.end() && itr->second < ULDUAR_THORIM_RANGED_SLOTS &&
            ThorimOpeningOver(state, member))
            holders[itr->second].push_back(member);
    }
}

bool CampSpotInJump(ThorimEncounterState const& state, CampHolders const& holders, uint8 slot)
{
    float const jump =
        ULDUAR_THORIM_CHAIN_LIGHTNING_JUMP + ULDUAR_THORIM_RING_CHAIN_MARGIN + 2.0f * DEFAULT_COMBAT_REACH;
    for (uint8 other = 0; other < slot; ++other)
        if (!holders[other].empty() &&
            state.campSpots[slot].spot.GetExactDist2d(&state.campSpots[other].spot) < jump)
            return true;

    return false;
}

std::array<bool, ULDUAR_THORIM_RANGED_SLOTS> CampSlotsToMove(ThorimEncounterState const& state, Player* bot,
                                                             Unit* boss, CampHazards const& hazards,
                                                             CampHolders const& holders,
                                                             std::vector<Position> const& bodies)
{
    float const jump =
        ULDUAR_THORIM_CHAIN_LIGHTNING_JUMP + ULDUAR_THORIM_RING_CHAIN_MARGIN + 2.0f * DEFAULT_COMBAT_REACH;
    bool const chainDue = ThorimChainLightningLandsWithin(state, boss, ULDUAR_THORIM_CAMP_CHAIN_LEAD_MS) &&
                          !ThorimChainLightningLandsWithin(state, boss, ULDUAR_THORIM_CAMP_CHAIN_LATE_MS);
    std::array<bool, ULDUAR_THORIM_RANGED_SLOTS> moves{};
    bool any = false;
    for (uint8 slot = 0; slot < ULDUAR_THORIM_RANGED_SLOTS; ++slot)
    {
        if (holders[slot].empty())
            continue;

        Position const& spot = state.campSpots[slot].spot;
        moves[slot] = CampSpotCovered(state, bot, boss, hazards, spot) ||
                      (chainDue && std::any_of(bodies.begin(), bodies.end(), [&spot, jump](Position const& body)
                                               { return spot.GetExactDist2d(&body) < jump; }));
        any = any || moves[slot];
    }

    for (uint8 slot = 0; slot < ULDUAR_THORIM_RANGED_SLOTS && !any; ++slot)
        any = moves[slot] = !holders[slot].empty() && CampSpotInJump(state, holders, slot);

    return moves;
}

void SolveCampSpots(ThorimEncounterState& state, PlayerbotAI* botAI, Player* bot, Unit* boss)
{
    if (!state.campLatched)
    {
        for (uint8 slot = 0; slot < ULDUAR_THORIM_RANGED_SLOTS; ++slot)
            state.campSpots[slot].spot = RangedSpot(slot);

        state.campLatched = true;
    }

    CampHazards hazards;
    hazards.orb = ThorimChargedThunderOrb(botAI, SPELL_THORIM_LIGHTNING_ORB_VISUAL);
    ObjectGuid const orbGuid = hazards.orb ? hazards.orb->GetGUID() : ObjectGuid::Empty;
    if (orbGuid == state.campOrb && state.sifLandedMs == state.campLandedMs && state.campSolveMs &&
        GetMSTimeDiffToNow(state.campSolveMs) < ULDUAR_THORIM_ENCOUNTER_SCAN_INTERVAL_MS)
        return;

    if (orbGuid != state.campOrb)
        for (ThorimEncounterState::CampSpot& held : state.campSpots)
            held.orb.Clear();

    state.campOrb = orbGuid;
    state.campLandedMs = state.sifLandedMs;
    state.campSolveMs = std::max<uint32>(getMSTime(), 1);

    if (hazards.orb)
        hazards.coneBearing = BearingFromBoss(boss, hazards.orb->GetPositionX(), hazards.orb->GetPositionY());

    Player* const victim = boss->GetVictim() ? boss->GetVictim()->ToPlayer() : nullptr;
    hazards.nova = ThorimFrostNovaPending(bot);
    hazards.tanked = !boss->isMoving() && victim && PlayerbotAI::IsTank(victim);

    CampHolders holders;
    std::vector<Position> bodies;
    GatherCampBodies(state, bot, holders, bodies);

    std::array<bool, ULDUAR_THORIM_RANGED_SLOTS> const moves =
        CampSlotsToMove(state, bot, boss, hazards, holders, bodies);
    std::vector<CampMover> movers;
    std::vector<std::pair<uint8, Position>> kept;
    for (uint8 slot = 0; slot < ULDUAR_THORIM_RANGED_SLOTS; ++slot)
    {
        if (holders[slot].empty())
            continue;

        Position const& spot = state.campSpots[slot].spot;
        if (!moves[slot])
        {
            kept.emplace_back(slot, spot);
            continue;
        }

        CampMover mover;
        mover.slot = slot;
        mover.walker = *std::min_element(holders[slot].begin(), holders[slot].end(),
                                         [&spot](Player* first, Player* second)
                                         { return first->GetExactDist2d(&spot) < second->GetExactDist2d(&spot); });
        mover.candidates = CampCandidates(state, boss, hazards, slot, mover.walker,
                                          CampReach(state, boss, hazards, holders[slot]), bodies);
        movers.push_back(std::move(mover));
    }

    if (movers.empty())
        return;

    CampPlan plan;
    if (!PlaceCampMovers(movers, kept, plan))
        return;

    for (std::pair<uint8, Position> const& placed : plan.spots)
    {
        if (!moves[placed.first])
            continue;

        ThorimEncounterState::CampSpot& held = state.campSpots[placed.first];
        held.spot = placed.second;
        if (hazards.orb)
            held.orb = orbGuid;
    }
}

static bool ThorimCampConeSearch(Player* bot, Unit* boss, Unit* orb, Position const& shelter, float reach,
                                 Position& out, HazardSweepCache* cache = nullptr)
{
    if (reach < ULDUAR_THORIM_SWEEP_STEP)
        return false;

    std::vector<HazardCircle> circles;
    circles.emplace_back(boss->GetPosition(), ULDUAR_THORIM_CAMP_CONE_STEP_MIN_BOSS_RANGE);
    for (Position const& zone : ThorimBlizzardSpots(bot))
        circles.emplace_back(zone, ULDUAR_THORIM_RING_BLIZZARD_CLEARANCE);

    float const coneBearing = BearingFromBoss(boss, orb->GetPositionX(), orb->GetPositionY());
    float const halfWidth = ULDUAR_THORIM_LIGHTNING_CHARGE_CONE_ANGLE / 2.0f + ULDUAR_THORIM_CONE_STEP_MARGIN;
    bool const inZone = ThorimSpotUnderBlizzard(bot, *bot);
    auto const accept = [bot, boss, coneBearing, halfWidth, inZone](float x, float y)
    {
        if (x < ULDUAR_THORIM_ARENA_BOX_MIN_X || x > ULDUAR_THORIM_ARENA_BOX_MAX_X ||
            y < ULDUAR_THORIM_ARENA_BOX_MIN_Y || y > ULDUAR_THORIM_ARENA_BOX_MAX_Y ||
            boss->GetExactDist2d(x, y) > ULDUAR_THORIM_CAMP_MAX_BOSS_RANGE ||
            AbsAngleDelta(BearingFromBoss(boss, x, y), coneBearing) <= halfWidth)
            return false;

        return inZone || !ThorimWalkUnderBlizzard(bot, *bot, Position(x, y, bot->GetPositionZ()));
    };

    Position const spot = FindNearestPositionClearOfHazards(bot, circles, reach, ULDUAR_THORIM_SWEEP_STEP,
                                                            ULDUAR_THORIM_SWEEP_ANGLE_STEP, &shelter, accept, cache);
    if (spot == Position())
        return false;

    out = spot;
    return true;
}

static bool ThorimCampConeStep(Player* bot, Unit* boss, Unit* orb, Position const& shelter, Position& out,
                               uint32 setOffMs, bool shelterInCone = false, HazardSweepCache* cache = nullptr)
{
    float const coneReach = ThorimConeReach(bot, setOffMs);
    float const reach = shelterInCone ? coneReach : std::min(ULDUAR_THORIM_CAMP_CONE_STEP_RADIUS, coneReach);
    return ThorimCampConeSearch(bot, boss, orb, shelter, reach, out, cache);
}

static bool ThorimCampConeStepOrExit(Player* bot, Unit* boss, Unit* orb, Position const& shelter, bool shelterInCone,
                                     Position& out, bool& exited)
{
    exited = false;
    HazardSweepCache sweep;
    if (ThorimCampConeStep(bot, boss, orb, shelter, out, getMSTime(), shelterInCone, &sweep))
        return true;

    float const reach = shelterInCone ? ULDUAR_THORIM_CAMP_CONE_EXIT_RADIUS
                                      : std::min(ULDUAR_THORIM_CAMP_CONE_STEP_RADIUS, bot->GetExactDist2d(&shelter));
    exited = ThorimCampConeSearch(bot, boss, orb, shelter, reach, out, &sweep);
    return exited;
}

bool ThorimCampWalkTarget(PlayerbotAI* botAI, Player* bot, Unit* boss, Unit* orb, Position const& shelter,
                          Position& out)
{
    out = shelter;
    if (bot->HasUnitState(UNIT_STATE_ROOT) || !ThorimCampSpotInLitCone(botAI, *bot))
        return false;

    bool const shelterInCone = ThorimCampSpotInLitCone(botAI, shelter);
    if (!shelterInCone && (bot->GetExactDist2d(&shelter) <= ULDUAR_THORIM_PHASE2_SPOT_TOLERANCE ||
                           ThorimWalkBeatsCone(bot, shelter, getMSTime())))
        return false;

    Position step;
    bool exited = false;
    if (!ThorimCampConeStepOrExit(bot, boss, orb, shelter, shelterInCone, step, exited))
        return false;

    out = step;
    return true;
}

bool ThorimCampChainWait(PlayerbotAI* botAI, Player* bot, Unit* boss, Unit* orb, uint8 slot, Position const& shelter,
                         ThorimRangedShelter& held)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    bool const due = state && ThorimChainWaitDue(*state, boss);

    if (held.chainChecked)
    {
        if (held.chainWait && !due)
            RaidObs::NoteDerived(bot, "thorim.campchainwait", "none");

        held.chainWait = held.chainWait && due;
        return held.chainWait;
    }

    held.chainChecked = true;
    if (!due || !ThorimChainWaitOrb(held.orbIndex))
        return false;

    Position walk;
    bool const toStep = ThorimCampWalkTarget(botAI, bot, boss, orb, shelter, walk);
    if (bot->GetExactDist2d(&walk) <= ULDUAR_THORIM_PHASE2_SPOT_TOLERANCE ||
        !ThorimCampWalkBridgesChain(bot, slot, walk))
        return false;

    uint32 const setOffMs = ThorimChainWaitSetOff(*state, boss);
    Position step;
    held.chainWait = !ThorimCampSpotInLitCone(botAI, *bot) ||
                     (!ThorimCampSpotInLitCone(botAI, shelter) && ThorimWalkBeatsCone(bot, shelter, setOffMs)) ||
                     ThorimCampConeStep(bot, boss, orb, shelter, step, setOffMs);
    RaidObs::NoteDerived(bot, "thorim.campchainwait", held.chainWait ? (toStep ? "wait step" : "wait row") : "none");
    return held.chainWait;
}

uint32 ThorimCampSetOffMs(ThorimEncounterState const& state, Player* member, Unit* boss, Unit* orb,
                          float coneBearing)
{
    auto const inCone = [boss, coneBearing](Position const& spot)
    {
        return InLightningChargeConeRanged(BearingFromBoss(boss, spot.GetPositionX(), spot.GetPositionY()),
                                           coneBearing);
    };

    uint32 const now = getMSTime();
    uint8 slot = 0;
    uint8 orbIndex = 0;
    if (!ThorimChainWaitDue(state, boss) || !RangedSlotOf(member, slot) || !ThorimThunderOrbIndex(orb, orbIndex) ||
        !ThorimChainWaitOrb(orbIndex))
        return now;

    Position const shelter = CampSpot(member, slot);
    if (inCone(shelter) || member->GetExactDist2d(&shelter) <= ULDUAR_THORIM_PHASE2_SPOT_TOLERANCE ||
        !ThorimCampWalkBridgesChain(member, slot, shelter))
        return now;

    uint32 const setOffMs = ThorimChainWaitSetOff(state, boss);
    return ThorimWalkBeatsCone(member, shelter, setOffMs) ? setOffMs : now;
}
}

bool ThorimCampWalkBridgesChain(Player* bot, uint8 slot, Position const& shelter)
{
    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member == bot || !MemberCounts(member, bot->GetInstanceId()) || !member->IsInWorld() ||
            member->GetPositionZ() > ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD)
            continue;

        uint8 memberSlot = 0;
        if (RangedSlotOf(member, memberSlot) && memberSlot == slot)
            continue;

        float const jump = ULDUAR_THORIM_CHAIN_LIGHTNING_JUMP + bot->GetCombatReach() + member->GetCombatReach();
        if (ThorimSegmentDistance2d(*member, *bot, shelter) <= jump)
            return true;
    }

    return false;
}

void EnsureRangedSlot(ThorimEncounterState& state, Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
    {
        state.rangedSlots[bot->GetGUID()] = 0;
        return;
    }

    uint32 const instanceId = bot->GetInstanceId();

    std::unordered_map<ObjectGuid, bool> present;
    uint8 healersDue = 0;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!HoldsFormationSlot(member, instanceId) || !TakesRangedSpot(member))
            continue;

        bool const healer = IsBotPlayer(member) && PlayerbotAI::IsHeal(member);
        present[member->GetGUID()] = healer;
        if (healer && !state.rangedSlots.count(member->GetGUID()))
            ++healersDue;
    }

    for (auto itr = state.rangedSlots.begin(); itr != state.rangedSlots.end();)
        itr = present.count(itr->first) ? std::next(itr) : state.rangedSlots.erase(itr);

    if (state.rangedSlots.count(bot->GetGUID()))
        return;

    std::array<uint8, ULDUAR_THORIM_RANGED_SLOTS> load = {};
    std::array<bool, ULDUAR_THORIM_RANGED_SLOTS> healed = {};
    for (auto const& assignment : state.rangedSlots)
    {
        if (assignment.second >= ULDUAR_THORIM_RANGED_SLOTS)
            continue;

        ++load[assignment.second];
        healed[assignment.second] = healed[assignment.second] || present[assignment.first];
    }

    for (uint8 const slot : ULDUAR_THORIM_HEALER_SLOTS)
    {
        if (healed[slot] || !healersDue)
            continue;

        if (present[bot->GetGUID()])
        {
            state.rangedSlots[bot->GetGUID()] = slot;
            return;
        }

        ++load[slot];
        --healersDue;
    }

    uint8 chosen = 0;
    for (uint8 slot = 1; slot < ULDUAR_THORIM_RANGED_SLOTS; ++slot)
        if (load[slot] < load[chosen])
            chosen = slot;

    state.rangedSlots[bot->GetGUID()] = chosen;
}

bool RangedSlotOf(Player* bot, uint8& slot)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state)
        return false;

    auto const itr = state->rangedSlots.find(bot->GetGUID());
    if (itr == state->rangedSlots.end())
        return false;

    slot = itr->second;
    return true;
}

Position const& RangedSpot(uint8 slot)
{
    static Position const* const spots[ULDUAR_THORIM_RANGED_SLOTS] = {
        &ULDUAR_THORIM_PHASE2_RANGE1_SPOT, &ULDUAR_THORIM_PHASE2_RANGE2_SPOT, &ULDUAR_THORIM_PHASE2_RANGE3_SPOT,
        &ULDUAR_THORIM_PHASE2_RANGE4_SPOT, &ULDUAR_THORIM_PHASE2_RANGE5_SPOT, &ULDUAR_THORIM_PHASE2_RANGE6_SPOT,
        &ULDUAR_THORIM_PHASE2_RANGE7_SPOT};

    return *spots[std::min<uint8>(slot, ULDUAR_THORIM_RANGED_SLOTS - 1)];
}

Position CampSpot(Player* bot, uint8 slot)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state || !state->campLatched || slot >= ULDUAR_THORIM_RANGED_SLOTS)
        return RangedSpot(slot);

    return state->campSpots[slot].spot;
}

bool ThorimRangedSpot(PlayerbotAI* botAI, Player* bot, Unit* boss, uint8 slot, Position& out, uint8& orbIndex,
                      bool& stepped, bool& exited, bool& waiting)
{
    out = CampSpot(bot, slot);
    stepped = false;
    exited = false;
    waiting = false;

    Unit* orb = ThorimChargedThunderOrb(botAI, SPELL_THORIM_LIGHTNING_ORB_VISUAL);

    ThorimRangedShelter& held = Mine(bot).shelter;

    if (!orb)
    {
        held = {};
        return false;
    }

    if (held.orb != orb->GetGUID())
    {
        held = {};
        held.orb = orb->GetGUID();
        if (!ThorimThunderOrbIndex(orb, held.orbIndex))
            held.orbIndex = static_cast<uint8>(ULDUAR_THORIM_THUNDER_ORB_SPOTS.size());
    }

    ThorimEncounterState const* state = ThorimStateOf(bot);
    bool const inCone = ThorimCampSpotInLitCone(botAI, *bot);
    held.sheltered = held.sheltered || inCone ||
                     (state && slot < ULDUAR_THORIM_RANGED_SLOTS && state->campSpots[slot].orb == held.orb);
    if (!held.sheltered)
        return false;

    Position const shelter = out;
    if (ThorimCampChainWait(botAI, bot, boss, orb, slot, shelter, held))
    {
        out = bot->GetPosition();
        orbIndex = held.orbIndex;
        waiting = true;
        return true;
    }

    if (!held.stepped &&
        (!held.stepSoughtMs ||
         GetMSTimeDiffToNow(held.stepSoughtMs) >= ULDUAR_THORIM_ENCOUNTER_SCAN_INTERVAL_MS) &&
        !bot->HasUnitState(UNIT_STATE_ROOT) && inCone)
    {
        bool const shelterInCone = ThorimCampSpotInLitCone(botAI, shelter);
        if (shelterInCone || (bot->GetExactDist2d(&shelter) > ULDUAR_THORIM_PHASE2_SPOT_TOLERANCE &&
                              !ThorimWalkBeatsCone(bot, shelter, getMSTime())))
        {
            held.stepSoughtMs = getMSTime();
            held.stepped =
                ThorimCampConeStepOrExit(bot, boss, orb, shelter, shelterInCone, held.step, held.exited);
        }
    }

    out = held.stepped ? held.step : shelter;
    orbIndex = held.orbIndex;
    stepped = held.stepped;
    exited = held.stepped && held.exited;
    return true;
}

bool ThorimCampSpotInLitCone(PlayerbotAI* botAI, Position const& spot)
{
    Unit* boss = GetThorim(botAI);
    if (!boss)
        return false;

    Unit* orb = ThorimChargedThunderOrb(botAI, SPELL_THORIM_LIGHTNING_ORB_VISUAL);
    if (!orb)
        return false;

    return InLightningChargeConeRanged(BearingFromBoss(boss, spot.GetPositionX(), spot.GetPositionY()),
                                       BearingFromBoss(boss, orb->GetPositionX(), orb->GetPositionY()));
}

bool ThorimCampUnderLitOrb(PlayerbotAI* botAI, Player* bot)
{
    return TakesRangedSpot(bot) && ThorimPhase2Active(botAI) &&
           bot->GetPositionZ() <= ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD &&
           ThorimChargedThunderOrb(botAI, SPELL_THORIM_LIGHTNING_ORB_VISUAL);
}

bool ThorimCampWalkEntersLitCone(PlayerbotAI* botAI, Player* bot, Position const& spot)
{
    Unit* boss = GetThorim(botAI);
    Unit* orb = boss ? ThorimChargedThunderOrb(botAI, SPELL_THORIM_LIGHTNING_ORB_VISUAL) : nullptr;
    if (!orb)
        return false;

    float const coneBearing = BearingFromBoss(boss, orb->GetPositionX(), orb->GetPositionY());
    if (InLightningChargeConeRanged(BearingFromBoss(boss, bot->GetPositionX(), bot->GetPositionY()), coneBearing))
        return false;

    float const dx = spot.GetPositionX() - bot->GetPositionX();
    float const dy = spot.GetPositionY() - bot->GetPositionY();
    uint32 const samples = static_cast<uint32>(std::hypot(dx, dy) / ULDUAR_THORIM_RING_CONE_WALK_SAMPLE) + 1;
    for (uint32 i = 1; i <= samples; ++i)
    {
        float const share = static_cast<float>(i) / static_cast<float>(samples);
        float const bearing =
            BearingFromBoss(boss, bot->GetPositionX() + dx * share, bot->GetPositionY() + dy * share);
        if (InLightningChargeConeRanged(bearing, coneBearing))
            return true;
    }

    return false;
}

bool ThorimCampWaitingOnChain(PlayerbotAI* botAI, Player* bot)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    ThorimMine const* mine = MineOf(bot);
    if (!state || !mine || !mine->shelter.chainWait)
        return false;

    Unit* orb = ThorimChargedThunderOrb(botAI, SPELL_THORIM_LIGHTNING_ORB_VISUAL);
    return orb && orb->GetGUID() == mine->shelter.orb && ThorimChainWaitDue(*state, GetThorim(botAI));
}

void ThorimTickCampCastBreaks(ThorimEncounterState& state, PlayerbotAI* botAI)
{
    if (!state.lightningOrbLitMs || !ThorimPhase2Active(botAI) ||
        GetMSTimeDiffToNow(state.lightningOrbLitMs) >= ULDUAR_THORIM_LIGHTNING_CHARGE_WARNING_MS)
        return;

    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    Unit* boss = GetThorim(botAI);
    Unit* orb = ThorimChargedThunderOrb(botAI, SPELL_THORIM_LIGHTNING_ORB_VISUAL);
    if (!group || !boss || !orb)
        return;

    float const coneBearing = BearingFromBoss(boss, orb->GetPositionX(), orb->GetPositionY());
    uint32 const now = getMSTime();
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        PlayerbotAI* memberAI = member ? GET_PLAYERBOT_AI(member) : nullptr;
        if (!memberAI || !MemberCounts(member, bot->GetInstanceId()) ||
            member->GetPositionZ() > ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD || member->HasUnitState(UNIT_STATE_ROOT))
            continue;

        Spell* cast = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (!cast || cast->getState() != SPELL_STATE_PREPARING || !member->IsMovementPreventedByCasting())
            continue;

        ThorimMine& mine = state.mine[member->GetGUID()];
        if (mine.castBreakLitMs == state.lightningOrbLitMs ||
            ResolveThorimPhase2Role(memberAI, member) != ThorimPhase2Role::Ranged ||
            !InLightningChargeConeRanged(BearingFromBoss(boss, member->GetPositionX(), member->GetPositionY()),
                                         coneBearing))
            continue;

        int32 const setOffIn =
            std::max(static_cast<int32>(ThorimCampSetOffMs(state, member, boss, orb, coneBearing) - now), 0);
        if (cast->GetCastTimeRemaining() <=
            std::max(setOffIn, static_cast<int32>(ULDUAR_THORIM_CAMP_CAST_BREAK_MIN_MS)))
            continue;

        mine.castBreakLitMs = state.lightningOrbLitMs;
        memberAI->RequestSpellInterrupt();
        RaidObs::Note(member, "thorim.castbreak", cast->GetSpellInfo()->SpellName[0]);
    }
}

bool ThorimCampBlizzardEscape(PlayerbotAI* botAI, Player* bot, Position& out)
{
    if (!botAI || !bot)
        return false;

    Unit* boss = GetThorim(botAI);
    if (!boss)
        return false;

    std::vector<Position> const zones = ThorimBlizzardSpots(bot);
    if (zones.empty())
        return false;

    std::vector<HazardCircle> circles;
    circles.reserve(zones.size());
    for (Position const& zone : zones)
        circles.emplace_back(zone, ULDUAR_THORIM_RING_BLIZZARD_CLEARANCE);

    Position spot;
    if (!TryGetThorimPhase2Spot(botAI, bot, ThorimPhase2Role::Ranged, spot))
        spot = bot->GetPosition();

    Unit* orb = ThorimChargedThunderOrb(botAI, SPELL_THORIM_LIGHTNING_ORB_VISUAL);
    float const coneBearing = orb ? BearingFromBoss(boss, orb->GetPositionX(), orb->GetPositionY()) : 0.0f;

    auto const accept = [boss, orb, coneBearing](float x, float y)
    {
        if (boss->GetExactDist2d(x, y) > ULDUAR_THORIM_CAMP_MAX_BOSS_RANGE)
            return false;

        return !orb || !InLightningChargeConeRanged(BearingFromBoss(boss, x, y), coneBearing);
    };

    ThorimEncounterState const* state = ThorimStateOf(bot);
    bool const novaClear = !state || !ThorimFrostNovaPending(bot) ||
                           state->sifSpot.GetExactDist2d(&spot) >= ULDUAR_THORIM_FROST_NOVA_STEP_RADIUS;
    if (novaClear && !ThorimSpotUnderBlizzard(bot, spot) && accept(spot.GetPositionX(), spot.GetPositionY()) &&
        bot->GetExactDist2d(&spot) <= ULDUAR_THORIM_CAMP_BLIZZARD_ESCAPE_RADIUS)
    {
        out = spot;
        return true;
    }

    Position clear;
    HazardSweepCache cache;
    if (state && ThorimFrostNovaPending(bot) && !bot->HasUnitState(UNIT_STATE_ROOT))
    {
        std::vector<HazardCircle> clearOfNova = circles;
        clearOfNova.emplace_back(state->sifSpot, ULDUAR_THORIM_FROST_NOVA_STEP_RADIUS);
        clear = FindNearestPositionClearOfHazards(bot, clearOfNova, ULDUAR_THORIM_CAMP_BLIZZARD_ESCAPE_RADIUS,
                                                  ULDUAR_THORIM_SWEEP_STEP, ULDUAR_THORIM_SWEEP_ANGLE_STEP, &spot,
                                                  accept, &cache);
    }

    if (clear == Position())
        clear = FindNearestPositionClearOfHazards(bot, circles, ULDUAR_THORIM_CAMP_BLIZZARD_ESCAPE_RADIUS,
                                                  ULDUAR_THORIM_SWEEP_STEP, ULDUAR_THORIM_SWEEP_ANGLE_STEP, &spot,
                                                  accept, &cache);
    if (clear == Position())
        return false;

    out = clear;
    return true;
}

void UpdateThorimCamp(ThorimEncounterState& state, PlayerbotAI* botAI, Player* bot)
{
    if (bot->GetPositionZ() > ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD || !ThorimPhase2Active(botAI) ||
        ResolveThorimPhase2Role(botAI, bot) != ThorimPhase2Role::Ranged)
        return;

    EnsureRangedSlot(state, bot);
    if (Unit* boss = GetThorim(botAI))
        SolveCampSpots(state, botAI, bot, boss);
}
}
