/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MarrowgarColdflame.h"

#include <algorithm>
#include <list>
#include <utility>
#include <vector>

#include "CellImpl.h"
#include "Creature.h"
#include "DynamicObject.h"
#include "EncounterHelpers.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "MarrowgarState.h"
#include "MoveSpline.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccMarrowgar
{
namespace
{
constexpr float HAZARD_SEARCH_RADIUS = 110.0f;
constexpr uint32 HAZARD_SCAN_MS = 100;
constexpr float HEAD_MOVED = 0.5f;
constexpr uint32 HEAD_STALL_MS = 700;
constexpr uint32 HEAD_LIFETIME_MS = 12500;
constexpr uint32 HEAD_LOOKAHEAD = 3;
constexpr float CROSS_FIRST = 2.5f;
constexpr uint32 CROSS_LOOKAHEAD = 2;
constexpr uint32 CROSS_NOTE_TTL_MS = 3000;
constexpr float DODGE_SWEEP_RADIUS = 16.0f;
}

void ScanColdflame(LmState& state, Creature* boss, uint32 now)
{
    if (state.hazardScanned && getMSTimeDiff(state.hazardMs, now) < HAZARD_SCAN_MS)
        return;

    state.hazardScanned = true;
    state.hazardMs = now;
    state.circles.clear();

    uint32 const patchId = sSpellMgr->GetSpellIdForDifficulty(SPELL_LM_COLDFLAME_PATCH, boss);
    std::list<WorldObject*> objects;
    Acore::AllWorldObjectsInRange check(boss, HAZARD_SEARCH_RADIUS);
    Acore::WorldObjectListSearcher<Acore::AllWorldObjectsInRange> searcher(boss, objects, check,
                                                                           GRID_MAP_TYPE_MASK_DYNAMICOBJECT);
    Cell::VisitObjects(boss, searcher, HAZARD_SEARCH_RADIUS);
    for (WorldObject* object : objects)
    {
        DynamicObject* patch = object->ToDynObject();
        if (patch && patch->GetSpellId() == patchId)
            state.circles.push_back(patch->GetPosition());
    }

    std::list<Creature*> found;
    boss->GetCreatureListWithEntryInGrid(found, NPC_COLDFLAME, HAZARD_SEARCH_RADIUS);
    std::vector<Head> heads;
    for (Creature* coldflame : found)
    {
        auto const known = std::find_if(state.heads.begin(), state.heads.end(),
                                        [coldflame](Head const& head) { return head.guid == coldflame->GetGUID(); });
        Head head =
            known != state.heads.end() ? *known : Head{coldflame->GetGUID(), coldflame->GetPosition(), now, now};
        if (head.last.GetExactDist2d(coldflame) > HEAD_MOVED)
        {
            head.last = coldflame->GetPosition();
            head.lastMoveMs = now;
        }
        heads.push_back(head);

        uint32 const age = getMSTimeDiff(head.firstSeenMs, now);
        bool const stalled = age > HEAD_STALL_MS && getMSTimeDiff(head.lastMoveMs, now) > HEAD_STALL_MS;
        if (age > HEAD_LIFETIME_MS || stalled)
            continue;

        for (uint32 step = 0; step < HEAD_LOOKAHEAD; ++step)
            state.circles.push_back(
                Offset(coldflame->GetPosition(), coldflame->GetOrientation(), step * LM_COLDFLAME_STEP));
    }
    state.heads = std::move(heads);

    if (boss->HasAura(SPELL_LM_BONE_STORM) && !boss->movespline->Finalized())
    {
        G3D::Vector3 const end = boss->movespline->FinalDestination();
        Position const destination(end.x, end.y, end.z);
        for (uint32 line = 0; line < 4; ++line)
        {
            float const angle = static_cast<float>(M_PI) / 4.0f + line * static_cast<float>(M_PI) / 2.0f;
            for (uint32 step = 0; step < CROSS_LOOKAHEAD; ++step)
                state.circles.push_back(Offset(destination, angle, CROSS_FIRST + step * LM_COLDFLAME_STEP));
        }

        if (RaidObs::Active() && (!state.crossNoted || state.notedCross.GetExactDist2d(destination) > 1.0f))
        {
            float const reach = CROSS_FIRST + (CROSS_LOOKAHEAD - 1) * LM_COLDFLAME_STEP + LM_COLDFLAME_REACH;
            RaidObs::NoteHazardCircle(boss->GetMap(), SPELL_LM_COLDFLAME_STORM, destination, reach, CROSS_NOTE_TTL_MS);
            state.notedCross = destination;
            state.crossNoted = true;
        }
    }
}

void GetLmColdflame(PlayerbotAI* botAI, std::vector<Position>& circles)
{
    circles.clear();
    LmState const* state = GetLmBoss(botAI) ? LiveState(botAI) : nullptr;
    if (state)
        circles = state->circles;
}

bool IsLmInColdflame(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsAlive() || bot->HasAura(SPELL_LM_IMPALED))
        return false;

    std::vector<Position> circles;
    GetLmColdflame(botAI, circles);
    bool const inside = !ClearOf(bot->GetPosition(), circles, LM_DODGE_TRIGGER);

    if (!inside && RaidObs::Active())
        RaidObs::NoteDerived(bot, "lm.dodge", "clear");

    return inside;
}

char const* FindLmDodgeSpot(Player* bot, std::vector<Position> const& circles, Position const* preferNear,
                            Position const* leash, DodgeRing const* ring, Position& spot)
{
    Position const from = bot->GetPosition();
    std::vector<HazardCircle> others;
    for (Position const& circle : circles)
        if (circle.GetExactDist2d(from) >= LM_DODGE_TRIGGER)
            others.emplace_back(circle, LM_DODGE_TRIGGER);

    HazardSweepCache sweep;
    auto const findSpot = [&](float clearance, bool checkWalk)
    {
        std::vector<HazardCircle> hazards;
        hazards.reserve(circles.size());
        for (Position const& circle : circles)
            hazards.emplace_back(circle, clearance);
        auto const accept = [&](float x, float y)
        {
            if (x >= LM_GATE_X_LIMIT || (leash && leash->GetExactDist2d(x, y) > LM_CHASE_HOLD))
                return false;

            float const off = ICC_LM_BOSS_SPOT.GetExactDist2d(x, y);
            if (ring && (off < ring->nearest || off > ring->farthest || x < LM_FLOOR_WEST_X))
                return false;

            Position const to(x, y, from.GetPositionZ());
            return !checkWalk || std::none_of(others.begin(), others.end(), [&](HazardCircle const& other)
                                              { return SegmentCrossesCircle(from, to, other); });
        };
        return FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP_RADIUS, 2.0f,
                                                 static_cast<float>(M_PI) / 8.0f, preferNear, accept, &sweep);
    };

    struct Attempt
    {
        float clearance;
        bool checkWalk;
        char const* branch;
    };
    Attempt attempts[] = {{LM_DODGE_CLEARANCE, true, "move"},
                          {LM_DODGE_TIGHT_CLEARANCE, true, "tight"},
                          {LM_DODGE_CLEARANCE, false, "cross"},
                          {LM_DODGE_TIGHT_CLEARANCE, false, "cross"}};
    if (ring && ring->soak)
        std::swap(attempts[0], attempts[1]);

    char const* branch = "move";
    for (Attempt const& attempt : attempts)
    {
        spot = findSpot(attempt.clearance, attempt.checkWalk);
        if (spot != Position())
        {
            branch = attempt.branch;
            break;
        }
    }

    return spot == Position() ? nullptr : branch;
}

bool GetLmStormRing(PlayerbotAI* botAI, DodgeRing& ring)
{
    Creature* boss = GetLmBoss(botAI);
    LmState const* state = boss ? LiveState(botAI) : nullptr;
    if (!state || ReadPhase(boss) == IccLmPhase::Normal)
        return false;

    Player* bot = botAI->GetBot();
    float const off = bot->GetExactDist2d(ICC_LM_BOSS_SPOT);
    ring.soak = AnchorOf(*state, bot->GetGUID()) != 0;
    ring.nearest = ring.soak ? std::min(LM_SOAK_NEAREST, off) : 0.0f;
    ring.farthest = std::max(ring.soak ? LM_SOAK_FARTHEST : LM_STORM_INSIDE, off);
    return true;
}
}
