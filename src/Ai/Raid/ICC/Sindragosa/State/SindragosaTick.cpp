/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaState.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <list>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "Group.h"
#include "ICCData.h"
#include "SindragosaBeacons.h"
#include "SindragosaBuffet.h"
#include "SindragosaHeals.h"
#include "SindragosaPredict.h"
#include "SindragosaStateWrite.h"
#include "SindragosaSupport.h"
#include "SindragosaTanks.h"
#include "SindragosaTargets.h"
#include "SindragosaTombModel.h"
#include "SindragosaUnchained.h"
#include "SindragosaWalks.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "RtiTargetValue.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
constexpr float SCAN_RANGE = 150.0f;
constexpr uint32 SCAN_MS = 200;
constexpr uint32 DUTY_MS = 250;
constexpr uint32 LAST_CUT_MS = 50;
constexpr float STATIONS_RADIUS = 50.0f;
constexpr float ANCHOR_DRIFT = 2.0f;
constexpr float PRISONER_MATCH = 3.0f;
constexpr float PRISONER_TIE = 0.5f;
constexpr float PRISONER_LOW_PCT = 40.0f;
constexpr uint32 GRIP_AFTER_PULL_MS = 33500;
constexpr uint32 GRIP_AFTER_LANDING_MS = 32000;
constexpr uint32 GRIP_STOP_LEAD_MS = 6500;
constexpr uint32 TAIL_FIRST_MS = 20000;
constexpr uint32 TAIL_LANDED_MS = 16000;
constexpr uint32 TAIL_REPEAT_MS = 22000;
constexpr uint32 TAIL_CAST_MS = 1000;
constexpr float MELEE_TOMB_OFF_DEG = 40.0f;
constexpr float MELEE_TOMB_TANK_KEEP = 10.0f;

uint8 PrisonerTier(Player* prisoner)
{
    if (IsTankPlayer(prisoner))
        return 0;

    return PlayerbotAI::IsHeal(prisoner) ? 1 : 2;
}

time_t TombedAt(Player* prisoner)
{
    Aura const* tomb = prisoner->GetAura(SPELL_SG_ICE_TOMB);
    return tomb ? tomb->GetApplyTime() : 0;
}

void MatchPrisoners(std::vector<TombInfo>& tombs, std::vector<Player*> prisoners)
{
    std::sort(prisoners.begin(), prisoners.end(), [](Player* a, Player* b) { return TombedAt(a) < TombedAt(b); });
    std::vector<TombInfo*> oldestFirst;
    for (TombInfo& tomb : tombs)
        oldestFirst.push_back(&tomb);

    std::sort(oldestFirst.begin(), oldestFirst.end(),
              [](TombInfo const* a, TombInfo const* b) { return a->seenMs < b->seenMs; });
    for (TombInfo* tomb : oldestFirst)
    {
        auto pick = prisoners.end();
        float best = PRISONER_MATCH;
        for (auto itr = prisoners.begin(); itr != prisoners.end(); ++itr)
        {
            float const distance = (*itr)->GetExactDist2d(tomb->pos);
            if (distance > PRISONER_MATCH || (pick != prisoners.end() && distance + PRISONER_TIE > best))
                continue;

            pick = itr;
            best = distance;
        }

        if (pick == prisoners.end())
            continue;

        Player* prisoner = *pick;
        prisoners.erase(pick);
        tomb->prisoner = prisoner->GetGUID();
        tomb->tier = PrisonerTier(prisoner);
        tomb->asphyxiating = prisoner->HasAura(SPELL_SG_ASPHYXIATION);
        tomb->danger = tomb->asphyxiating || prisoner->GetHealthPct() < PRISONER_LOW_PCT;
    }
}

void Scan(SgState& st, Player* bot, uint32 now)
{
    if (st.scanned && getMSTimeDiff(st.scanMs, now) < SCAN_MS)
        return;

    st.scanned = true;
    st.scanMs = now;
    st.tombs.clear();
    st.markers.clear();

    std::vector<Player*> prisoners;
    for (Player* member : MembersOnMap(bot))
        if (IsTombed(member))
            prisoners.push_back(member);

    Group* group = bot->GetGroup();
    ObjectGuid const skull = group ? group->GetTargetIcon(RtiTargetValue::skullIndex) : ObjectGuid::Empty;

    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, NPC_SG_ICE_TOMB, SCAN_RANGE);
    std::unordered_set<ObjectGuid> alive;
    for (Creature* tomb : found)
    {
        if (!tomb->IsAlive() || tomb->GetExactDist2d(ICC_SG_LAND) > SCAN_RANGE)
            continue;

        alive.insert(tomb->GetGUID());
        auto const seen = st.tombSeen.try_emplace(tomb->GetGUID());
        if (seen.second)
        {
            seen.first->second.ms = now;
            seen.first->second.air = st.phase == IccSindragosaPhaseId::Air;
        }

        TombInfo info;
        info.guid = tomb->GetGUID();
        info.pos = tomb->GetPosition();
        info.healthPct = tomb->GetHealthPct();
        info.air = seen.first->second.air;
        info.seenMs = seen.first->second.ms;
        info.skulled = skull && skull == info.guid;
        st.tombs.push_back(info);
    }

    MatchPrisoners(st.tombs, prisoners);
    for (auto itr = st.tombSeen.begin(); itr != st.tombSeen.end();)
        itr = alive.count(itr->first) ? std::next(itr) : st.tombSeen.erase(itr);

    found.clear();
    bot->GetCreatureListWithEntryInGrid(found, NPC_SG_FROST_BOMB, SCAN_RANGE);
    std::unordered_set<ObjectGuid> live;
    for (Creature* marker : found)
    {
        if (!marker->IsAlive() || !marker->HasAura(SPELL_SG_FROST_BOMB_VISUAL) ||
            marker->GetExactDist2d(ICC_SG_LAND) > SCAN_RANGE)
            continue;

        live.insert(marker->GetGUID());
        auto const seen = st.markerSeen.try_emplace(marker->GetGUID(), now);
        if (st.phase == IccSindragosaPhaseId::Air && st.airMarkers.insert(marker->GetGUID()).second)
            st.lastMarkerMs = std::max(st.lastMarkerMs, seen.first->second);

        st.markers.push_back({marker->GetGUID(), marker->GetPosition(), seen.first->second});
    }

    for (auto itr = st.markerSeen.begin(); itr != st.markerSeen.end();)
        itr = live.count(itr->first) ? std::next(itr) : st.markerSeen.erase(itr);
}

void UpdatePhase(SgState& st, Creature* boss, uint32 now)
{
    IccSindragosaPhaseId const phase = PhaseOf(boss);
    if (phase == IccSindragosaPhaseId::Air && st.phase != IccSindragosaPhaseId::Air)
    {
        st.airStartMs = now;
        st.anchor = ICC_SG_LAND;
        st.stationReached = false;
        st.released = false;
        st.airMarkers.clear();
        st.lastMarkerMs = 0;
        st.lastBlastMs = 0;
        st.bombs = 0;
        st.tombPairs.clear();
        for (auto& entry : st.bots)
        {
            entry.second.hidThisAir = false;
            entry.second.coverTomb.Clear();
            entry.second.pair = 0;
            entry.second.pairMoved = false;
        }
    }

    if (phase != IccSindragosaPhaseId::Air && st.phase == IccSindragosaPhaseId::Air)
    {
        st.gripDueMs = now + GRIP_AFTER_LANDING_MS;
        st.coldDone = false;
        st.landMs = now;
        ++st.landings;
        st.tailHitMs = now + TAIL_LANDED_MS + TAIL_CAST_MS;
    }

    if (phase == IccSindragosaPhaseId::Last && !st.lastMs)
        st.lastMs = now;

    st.phase = phase;
    if (phase == IccSindragosaPhaseId::Air)
    {
        bool const over = boss->GetExactDist2d(ICC_SG_FAR_STATION) <= STATIONS_RADIUS;
        if (over)
            st.stationReached = true;

        if (!st.released && st.markers.empty() &&
            (st.airMarkers.size() >= BOMBS_PER_AIR_PHASE || (st.stationReached && !over)))
            st.released = true;

        st.bombs = static_cast<uint32>(st.airMarkers.size());
    }

    st.tombhold = phase == IccSindragosaPhaseId::Air && !st.released;

    if (!boss->IsInCombat())
        st.anchor = ICC_SG_LAND;
    else if (phase != IccSindragosaPhaseId::Air && !boss->isMoving() &&
             boss->GetExactDist2d(st.anchor) > ANCHOR_DRIFT)
        st.anchor = boss->GetPosition();
}

void UpdateBreath(SgState& st, Creature* boss, uint32 now)
{
    bool const casting = boss->IsInCombat() && BreathCast(boss);
    if (casting && !st.breathCasting)
    {
        st.breath = st.breath.Get() + 1;
        st.lastBreathMs = now;
    }

    if (!casting && st.breathCasting)
        st.breathEndMs = now;

    st.breathCasting = casting;
}

void UpdateTail(SgState& st, Creature* boss, uint32 now)
{
    if (!boss->IsInCombat())
        return;

    if (!st.tailHitMs)
        st.tailHitMs = st.pullMs + TAIL_FIRST_MS + TAIL_CAST_MS;

    if (Spell* smash = boss->FindCurrentSpellBySpellId(SPELL_SG_TAIL_SMASH))
    {
        if (!st.tailCasting)
            st.tailCastMs = now;

        st.tailCasting = true;
        st.tailHitMs = now + static_cast<uint32>(std::max(smash->GetCastTimeRemaining(), 0));
        return;
    }

    if (st.tailCasting)
        st.tailHitMs = st.tailCastMs + TAIL_REPEAT_MS + TAIL_CAST_MS;

    st.tailCasting = false;
}

void UpdateGrip(SgState& st, Creature* boss, uint32 now)
{
    if (!st.gripDueMs && st.pullMs)
        st.gripDueMs = st.pullMs + GRIP_AFTER_PULL_MS;

    bool const cold = boss->IsInCombat() && ColdCast(boss);
    if (st.coldCasting && !cold)
    {
        st.coldDone = true;
        st.coldEndMs = now;
    }

    st.coldCasting = cold;
    st.gripStop = st.phase == IccSindragosaPhaseId::Ground && st.gripDueMs && !st.coldDone &&
                  static_cast<int32>(st.gripDueMs - now) <= static_cast<int32>(GRIP_STOP_LEAD_MS);
}

void UpdateNewestTomb(SgState& st)
{
    st.newestTomb.Clear();
    uint32 newest = 0;
    for (TombInfo const& tomb : st.tombs)
        if (!tomb.air && (!st.newestTomb || tomb.seenMs >= newest))
        {
            st.newestTomb = tomb.guid;
            newest = tomb.seenMs;
        }
}

void UpdateMeleeTombs(SgState& st, Creature* boss)
{
    st.meleeTombs.clear();
    if (st.phase == IccSindragosaPhaseId::Air || !boss->IsInCombat())
        return;

    Unit* victim = boss->GetVictim();
    float const line = victim ? boss->GetAbsoluteAngle(victim) : boss->GetOrientation();
    float const minOff = std::cos(MELEE_TOMB_OFF_DEG * static_cast<float>(M_PI) / 180.0f);
    for (TombInfo const& tomb : st.tombs)
        if (tomb.air && std::cos(boss->GetAbsoluteAngle(tomb.pos) - line) <= minOff &&
            (!victim || victim->GetExactDist2d(tomb.pos) > MELEE_TOMB_TANK_KEEP))
            st.meleeTombs.insert(tomb.guid);
}

void RefreshDuties(SgState& st, Player* bot, Creature* boss, uint32 now)
{
    if (st.dutiesRan && getMSTimeDiff(st.dutyMs, now) < DUTY_MS)
        return;

    st.dutiesRan = true;
    st.dutyMs = now;
    std::vector<Player*> const members = MembersOnMap(bot);
    std::vector<Player*> const tanks = RankedTanks(members);

    IccSindragosaPhaseId const before = st.phase;
    UpdatePhase(st, boss, now);
    if (st.phase == IccSindragosaPhaseId::Air && before != IccSindragosaPhaseId::Air)
        RaidObs::LogHitsOn(bot, NPC_SG_ICE_TOMB);

    UpdateAirHold(st);
    UpdateTombModel(st, members, now);
    CutFlooredTombCasts(st, members);
    DealTombPairs(st, bot, members, now);
    UpdateGrip(st, boss, now);
    UpdateStands(st, bot, boss);
    AssignTanks(st, bot, members, tanks, boss);
    UpdateSwap(st, bot, tanks, boss, now);
    AssignBeacons(st, bot, members);
    AssignUnchained(st, bot, members, boss, now);
    CutStoppedCasts(st, members, boss, now);
    AssignFreedom(st, bot, members, boss, now);
    DropCostlyHand(st, bot);
    AssignCover(st, bot, members, boss, now);
    AssignRaidCover(st, members, boss, now);
    AssignSpareMastery(st, members, boss, now);
    AssignHealers(st, members, boss);
    UpdateNewestTomb(st);
    UpdateTombBreak(st, bot, members, now);
    UpdateTombHands(st, bot, members, now);
    UpdateCleaveStand(st, bot, boss);
    UpdateBuffetTick(st, boss, now);
    CutLateCasts(st, members, boss, now);
    UpdateMeleeTombs(st, boss);
}

void CutLastPhaseCasts(SgState& st, Player* bot, Creature* boss, uint32 now)
{
    if (st.phase != IccSindragosaPhaseId::Last || getMSTimeDiff(st.lastCutMs, now) < LAST_CUT_MS)
        return;

    st.lastCutMs = now;
    CutStoppedCasts(st, MembersOnMap(bot), boss, now);
}
}

void TickSgEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId() ||
        bot->GetExactDist2d(ICC_SG_LAND) > GATE_RANGE)
        return;

    Creature* unit = BossUnit(bot);
    SgState* found = sgStates.Find(bot->GetInstanceId());
    if (!unit || !unit->IsAlive() || (found && found->pullMs && !unit->IsInCombat()))
    {
        if (found)
            sgStates.Reset(bot->GetInstanceId());
        return;
    }

    bool const live = unit->IsInCombat();
    if (!live && !unit->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
        return;

    if (sgRtiChecked.For(bot->GetInstanceId()).insert(bot->GetGUID()).second)
    {
        Value<std::string>* rti = botAI->GetAiObjectContext()->GetValue<std::string>("rti");
        if (rti->Get() == "cross" || rti->Get() == "star")
            rti->Set("skull");
    }

    SgState& st = sgStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (live && !st.pullMs)
        st.pullMs = now;

    UpdateBreath(st, unit, now);
    UpdateTail(st, unit, now);
    Scan(st, bot, now);
    RefreshDuties(st, bot, unit, now);
    CutLastPhaseCasts(st, bot, unit, now);
    UpdatePrediction(st, bot, unit, now);
    if (IsDutyBot(bot))
        CallHumanTank(st, bot, unit, now);

    if (live)
        IccSindragosaPhase(bot, unit);

    if (!IsDutyBot(bot))
        return;

    SgBotState& bs = st.bots[bot->GetGUID()];
    UpdateBrake(st, bot, unit);
    UpdateHolds(st, bs, bot, unit, now);
    UpdateWalks(st, bs, bot, unit, now);
    NoteUnchained(st, bs, bot);
    NoteDerived(bot, "sg.chilled", bs.chilled ? "stop" : "none");
    NoteSwap(st, bot);
}
}
