/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenState.h"

#include <algorithm>
#include <list>
#include <vector>

#include "BloodQueenBites.h"
#include "BloodQueenDefensives.h"
#include "BloodQueenFear.h"
#include "BloodQueenHeals.h"
#include "BloodQueenMindControl.h"
#include "BloodQueenPact.h"
#include "BloodQueenShadows.h"
#include "BloodQueenStands.h"
#include "BloodQueenStateWrite.h"
#include "BloodQueenTanks.h"
#include "BloodQueenTargets.h"
#include "Creature.h"
#include "ICCData.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "TemporarySummon.h"
#include "Timer.h"

namespace IccBloodQueen
{
namespace
{
constexpr float SCAN_RANGE = 100.0f;
constexpr uint32 SCAN_MS = 200;
constexpr uint32 DUTY_MS = 250;
constexpr uint32 FIRST_BITE_MS = 20000;
constexpr uint32 FIRST_AIR_MS_10 = 124000;
constexpr uint32 FIRST_AIR_MS_25 = 127000;
constexpr float CENTER_ARRIVED = 1.5f;

void Scan(BqlState& st, Player* bot, uint32 now)
{
    if (st.scanned && getMSTimeDiff(st.scanMs, now) < SCAN_MS)
        return;

    st.scanned = true;
    st.scanMs = now;
    st.shadows.clear();
    st.shadowOwners.clear();
    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, NPC_BQL_SWARMING_SHADOWS, SCAN_RANGE);
    for (Creature* shadow : found)
    {
        if (!shadow->IsAlive())
            continue;

        TempSummon* summon = shadow->ToTempSummon();
        st.shadows.push_back(shadow->GetPosition());
        st.shadowOwners.push_back(summon ? summon->GetSummonerGUID() : ObjectGuid::Empty);
    }
}

void UpdatePhase(BqlState& st, Creature* queen, Player* bot, uint32 now)
{
    IccBqlPhase const phase = PhaseOf(queen);
    if (!st.pullMs)
    {
        st.pullMs = now;
        st.nextCenterMs = now + (Is25(bot) ? FIRST_AIR_MS_25 : FIRST_AIR_MS_10);
    }

    uint32 const nextAir = Is25(bot) ? BQL_NEXT_AIR_MS_25 : BQL_NEXT_AIR_MS_10;
    if (phase != IccBqlPhase::Ground && st.phase == IccBqlPhase::Ground)
        st.centerSinceMs = now;

    if (phase == IccBqlPhase::Center && st.phase != IccBqlPhase::Center)
    {
        st.centerArrived = false;
        st.nextCenterMs = now + BQL_CENTER_WALK_MS + nextAir;
    }

    if (phase == IccBqlPhase::Center && !st.centerArrived &&
        queen->GetExactDist2d(ICC_BQL_ROOM_CENTER) <= CENTER_ARRIVED)
    {
        st.centerArrived = true;
        st.centerArrivedMs = now;
        st.nextCenterMs = now + nextAir;
    }

    bool const whirling = queen->HasAura(SPELL_BQL_BLOODBOLT_WHIRL);
    if (phase == IccBqlPhase::Ground)
    {
        st.whirlSeen = false;
        st.whirlDone = false;
    }
    else if (whirling)
    {
        if (!st.whirlSeen)
            st.nextWhirlMs = now + nextAir + BQL_CENTER_WALK_MS;

        st.whirlSeen = true;
        st.whirlLastMs = now;
    }
    else if (st.whirlSeen && getMSTimeDiff(st.whirlLastMs, now) >= BQL_WHIRL_TAIL_MS)
        st.whirlDone = true;

    st.phase = phase;
}

void RefreshDuties(BqlState& st, Player* bot, Creature* queen, uint32 now)
{
    if (st.dutiesRan && getMSTimeDiff(st.dutyMs, now) < DUTY_MS)
        return;

    st.dutiesRan = true;
    st.dutyMs = now;
    std::vector<Player*> const members = MembersOnMap(bot);

    UpdatePhase(st, queen, bot, now);
    UpdateHer(st, queen, now);
    AssignTanks(st, bot, members);
    UpdateMirrorLink(st, members);

    st.vampires = static_cast<uint32>(std::count_if(members.begin(), members.end(), &IsVampire));
    if (st.vampires || getMSTimeDiff(st.pullMs, now) >= FIRST_BITE_MS)
        st.vampireSeen = true;

    PlanFirstVampire(st, members, queen, now);
    UpdatePactPlace(st, members, queen, now);
    BreakPactCasts(st, members);
    AssignPactCover(st, bot, members, now);
    AssignSlots(st, bot, members, queen);
    uint8 const groups = AssignGroups(st, members);
    UpdateGroupSpots(st, queen, groups);
    AssignTremor(st, members, now);
    AssignAirSlots(st, members);
    AssignWardKeeper(st, members);
    AssignMirrorHealer(st, members);
    AssignBites(st, bot, members, queen);
    AssignCc(st, bot, members, now);
    BreakCarrierCasts(members);
}
}

void TickBqlEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    Creature* queen = GetBqlQueen(botAI);
    if (!queen)
        return;

    BqlState& st = bqlStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    Scan(st, bot, now);
    RefreshDuties(st, bot, queen, now);
    CallHumanTank(st, bot, queen, now);
    IccBqlPhaseOf(bot, queen);
    NoteOpeningHold(st, bot);
    UpdateBrake(st, bot, queen);
    UpdateMassDispel(st, botAI);
    UpdateLane(st, botAI, queen);
    UpdateStand(st, bot, queen);
    NotePact(st, bot);
}

void ResetBqlEncounter(PlayerbotAI* botAI) { bqlStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
