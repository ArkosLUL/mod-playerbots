/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AlgalonUnder.h"

#include <algorithm>
#include <cstring>
#include <limits>
#include <string>
#include <unordered_set>
#include <vector>

#include "AlgalonStars.h"
#include "Creature.h"
#include "Group.h"
#include "Player.h"
#include "RaidObs.h"
#include "SharedDefines.h"
#include "Spell.h"
#include "Timer.h"
#include <RtiTargetValue.h>

namespace UldAlgalon
{
namespace
{
bool UnderBand(uint32 tickHp, int32 nextTickMs, int32 fromMs, int32 toMs, uint32& lo, uint32& hi)
{
    int32 const first = fromMs - nextTickMs;
    int32 const last = toMs - nextTickMs;
    if (last < 0)
        return false;

    int32 const second = static_cast<int32>(IN_MILLISECONDS);
    int32 const kLo = first <= 0 ? 1 : (first + second - 1) / second + 1;
    int32 const kHi = last / second + 1;
    if (kHi < kLo)
        return false;

    lo = static_cast<uint32>(kLo - 1) * tickHp;
    hi = static_cast<uint32>(kHi) * tickHp;
    return true;
}

uint32 StopLineHp(AlgalonScanUnit const& star)
{
    uint32 const half = star.tickHp / 2;
    return std::max(star.underLo + 1, star.underHi > half ? star.underHi - half : 0);
}

uint32 BulkLeftHp(AlgalonScanUnit const& star)
{
    uint32 const stop = StopLineHp(star);
    uint32 const due = star.health > star.pendingHp ? star.health - star.pendingHp : 0;
    return due > stop ? due - stop : 0;
}

int32 BulkWorkMs(AlgalonEncounterState const& state, AlgalonScanUnit const& star)
{
    uint32 const left = BulkLeftHp(star);
    if (!left)
        return 0;

    float const measured = state.bulkPctPerSec > 0.0f ? TeamSpeed(state, state.bulkPctPerSec, state.bulkTeam)
                                                      : TeamSpeed(state, state.teamKillPctPerSec, state.teamKillTeam);
    float const pctPerSec = measured > 0.0f ? std::min(measured, ULDUAR_ALGALON_UNDER_TEAM_PCT_PER_SEC)
                                            : ULDUAR_ALGALON_UNDER_TEAM_PCT_PER_SEC;
    float const closing = std::max(1.0f, pctPerSec - ULDUAR_ALGALON_STAR_DRAIN_PCT_PER_SEC);
    return static_cast<int32>(left / (star.tickHp * closing) * IN_MILLISECONDS) + ULDUAR_ALGALON_UNDER_SWITCH_MS;
}

void MarkUnder(AlgalonEncounterState& state, uint32 now)
{
    int32 const from = MsUntil(state.underFromMs, now);
    int32 const to = MsUntil(state.underToMs, now);
    bool const frozen = UnderFrozen(state, now);
    for (AlgalonScanUnit& star : state.stars)
    {
        star.under = state.underStars.count(star.guid) > 0;
        star.underLo = 0;
        star.underHi = 0;
        if (star.under && star.tickHp)
            UnderBand(star.tickHp, star.nextTickMs, from, to, star.underLo, star.underHi);

        star.underDying =
            star.under && frozen && star.tickHp && DrainDeathMs(star) <= ULDUAR_ALGALON_UNDER_DYING_MS;
    }
}

void PlanPairStar(AlgalonEncounterState& state)
{
    if (PairHoleUp(state))
    {
        state.pairStar = ObjectGuid::Empty;
        return;
    }

    AlgalonScanUnit const* latched = FindScanned(state.stars, state.pairStar.Get());
    if (latched && latched->position.GetExactDist2d(ULDUAR_ALGALON_TANK_SLOT) <= ULDUAR_ALGALON_PAIR_STAR_KEEP_REACH)
        return;

    AlgalonScanUnit const* pick = nullptr;
    bool pickClear = false;
    for (AlgalonScanUnit const& star : state.stars)
    {
        float const reach = star.position.GetExactDist2d(ULDUAR_ALGALON_TANK_SLOT);
        if (reach > ULDUAR_ALGALON_TANK_SHELTER_REACH)
            continue;

        bool const clear = star.position.GetExactDist2d(ULDUAR_ALGALON_HOLD_SPOT) >= ULDUAR_ALGALON_STAR_BOSS_CLEARANCE;
        if (!pick || (clear && !pickClear) ||
            (clear == pickClear && reach < pick->position.GetExactDist2d(ULDUAR_ALGALON_TANK_SLOT)))
        {
            pick = &star;
            pickClear = clear;
        }
    }

    state.pairStar = pick ? pick->guid : ObjectGuid::Empty;
}

void PlanShelterStar(AlgalonEncounterState& state)
{
    if (!state.holes.empty())
    {
        state.shelterStar = ObjectGuid::Empty;
        return;
    }

    if (FindScanned(state.stars, state.pairStar.Get()))
    {
        state.shelterStar = state.pairStar.Get();
        return;
    }

    if (FindScanned(state.stars, state.shelterStar))
        return;

    AlgalonScanUnit const* nearest = nullptr;
    for (AlgalonScanUnit const& star : state.stars)
        if (!nearest || star.position.GetExactDist2d(ULDUAR_ALGALON_HOLD_SPOT) <
                            nearest->position.GetExactDist2d(ULDUAR_ALGALON_HOLD_SPOT))
            nearest = &star;

    state.shelterStar = nearest ? nearest->guid : ObjectGuid::Empty;
}

void ReleaseUnderStar(Group* group, AlgalonEncounterState& state, AlgalonScanUnit const& star, char const* why,
                      int32 toCastMs)
{
    state.underReleased.insert(star.guid);
    if (!RaidObs::Active())
        return;

    if (Player* tracker = FindTracker(group))
        RaidObs::Note(tracker, "algalon.underdrop",
                      std::string(why) + " " + std::to_string(star.guid.GetCounter()) + " " +
                          std::to_string(static_cast<int32>(star.healthPct)) + " " + std::to_string(toCastMs));
}

void CarryBulkSpeed(Group* group, AlgalonEncounterState& state)
{
    bool const measured =
        state.bulkCycle == state.underPlanCycle && state.bulkCycleMs >= ULDUAR_ALGALON_STAR_LOG_MS;
    state.bulkPctPerSec = measured ? std::min(state.bulkCycleLostPct * IN_MILLISECONDS / state.bulkCycleMs,
                                              ULDUAR_ALGALON_STAR_KILL_PEAK_PCT_PER_SEC)
                                   : 0.0f;
    state.bulkTeam = measured ? (state.bulkCycleTeamMs + state.bulkCycleMs / 2) / state.bulkCycleMs : 0;
    if (!RaidObs::Active())
        return;

    if (Player* tracker = FindTracker(group))
        RaidObs::Note(tracker, "algalon.bulkspeed",
                      std::to_string(state.bigBangCount + 1) + " " +
                          std::to_string(static_cast<int32>(state.bulkPctPerSec * 100.0f)) + " " +
                          std::to_string(state.bulkTeam) + " " + std::to_string(measured ? state.bulkCycleMs : 0));
}

uint8 FinisherRank(Player* member)
{
    switch (member->getClass())
    {
        case CLASS_HUNTER:
            return 0;
        case CLASS_PRIEST:
            return 1;
        case CLASS_SHAMAN:
            return 2;
        case CLASS_DRUID:
            return 3;
        case CLASS_WARLOCK:
            return 4;
        case CLASS_MAGE:
            return 5;
        default:
            return 6;
    }
}

Player* ElectFinisher(Group* group, AlgalonEncounterState const& state, ObjectGuid const& taken)
{
    Player* best = nullptr;
    uint32 able = 0;
    for (ObjectGuid const& guid : state.starTeam)
    {
        Player* member = FindGroupMember(group, guid);
        if (guid == taken || !IsBot(member) || !CanStayOut(member))
            continue;

        ++able;
        if (!best || FinisherRank(member) < FinisherRank(best) ||
            (FinisherRank(member) == FinisherRank(best) && member->GetGUID() < best->GetGUID()))
            best = member;
    }

    return able >= 2 ? best : nullptr;
}

void ValidateUnderFinish(Group* group, AlgalonEncounterState& state)
{
    AlgalonScanUnit const* finish = FindScanned(state.stars, state.finishLatch);
    if (finish && finish->under && BulkLeftHp(*finish) && state.starTeam.count(state.finisherLatch) &&
        CanStayOut(FindGroupMember(group, state.finisherLatch)))
    {
        ObjectGuid const cofinisher = state.cofinisherLatch;
        if (!cofinisher.IsEmpty() &&
            (!state.starTeam.count(cofinisher) || !CanStayOut(FindGroupMember(group, cofinisher))))
            state.cofinisherLatch = ObjectGuid::Empty;

        return;
    }

    state.finishLatch = ObjectGuid::Empty;
    state.finisherLatch = ObjectGuid::Empty;
    state.cofinisherLatch = ObjectGuid::Empty;
}

uint32 FinishHandOverHp(AlgalonEncounterState const& state, AlgalonScanUnit const& star)
{
    uint32 const pair = ULDUAR_ALGALON_STAR_TEAM_10;
    uint32 const members = std::max(static_cast<uint32>(state.starTeam.size()), pair);
    return star.tickHp * ULDUAR_ALGALON_UNDER_FINISH_TICKS * members / pair;
}

void ElectCofinisher(Group* group, AlgalonEncounterState& state, int32 toCast)
{
    bool const late =
        state.bigBangCount + 1 == ULDUAR_ALGALON_UNDER_COFINISH_BIG_BANG && toCast <= ULDUAR_ALGALON_UNDER_COFINISH_MS;
    Player* cofinisher = late ? ElectFinisher(group, state, state.finisherLatch) : nullptr;
    state.cofinisherLatch = cofinisher ? cofinisher->GetGUID() : ObjectGuid::Empty;
}

bool HandOverFinish(Group* group, AlgalonEncounterState& state, AlgalonScanUnit const& star, int32 toCast)
{
    uint32 const left = BulkLeftHp(star);
    if (!state.finishLatch.IsEmpty() || !left || left > FinishHandOverHp(state, star))
        return false;

    Player* finisher = ElectFinisher(group, state, ObjectGuid::Empty);
    if (!finisher)
        return false;

    state.finishLatch = star.guid;
    state.finisherLatch = finisher->GetGUID();
    ElectCofinisher(group, state, toCast);
    if (state.bulkStar == star.guid)
        state.bulkStar = ObjectGuid::Empty;

    return true;
}

AlgalonScanUnit const* PickBulkStar(AlgalonEncounterState const& state)
{
    AlgalonScanUnit const* next = nullptr;
    for (AlgalonScanUnit const& star : state.stars)
        if (star.under && star.guid != state.finishLatch && BulkLeftHp(star) &&
            (!next || BulkLeftHp(star) > BulkLeftHp(*next)))
            next = &star;

    return next;
}
}

bool UnderFrozen(AlgalonEncounterState const& state, uint32 now)
{
    return state.bigBangCasting ||
           (state.lastBigBangEndMs && getMSTimeDiff(state.lastBigBangEndMs, now) < ULDUAR_ALGALON_UNDER_KEEP_MS);
}

void PlanUnderStars(Group* group, AlgalonEncounterState& state, uint32 now)
{
    if (UnderFrozen(state, now))
    {
        MarkUnder(state, now);
        return;
    }

    if (state.underPlanCycle != state.bigBangCount)
    {
        CarryBulkSpeed(group, state);
        state.underPlanCycle = state.bigBangCount;
        state.underStars.clear();
        state.underReleased.clear();
        state.underLateMs.clear();
        state.bulkStar = ObjectGuid::Empty;
        state.finishLatch = ObjectGuid::Empty;
        state.finisherLatch = ObjectGuid::Empty;
        state.cofinisherLatch = ObjectGuid::Empty;
    }

    PlanPairStar(state);
    PlanShelterStar(state);
    if (!state.nextBigBangMs || state.phase.Get() != AlgalonPhase::One)
    {
        state.underStars.clear();
        MarkUnder(state, now);
        return;
    }

    int32 const toCast = MsUntil(state.nextBigBangMs, now);

    if (state.disperser.Get().IsEmpty())
    {
        if (!state.underNoSoakMs)
            state.underNoSoakMs = now;

        if (getMSTimeDiff(state.underNoSoakMs, now) >= ULDUAR_ALGALON_UNDER_SOAKER_GRACE_MS)
        {
            for (AlgalonScanUnit const& star : state.stars)
                if (state.underStars.count(star.guid))
                    ReleaseUnderStar(group, state, star, "nosoak", toCast);

            state.underStars.clear();
        }

        MarkUnder(state, now);
        return;
    }

    state.underNoSoakMs = 0;
    int32 const toHit = toCast + static_cast<int32>(ULDUAR_ALGALON_BIG_BANG_CAST_MS);
    int32 const from = toHit - ULDUAR_ALGALON_UNDER_LEAD_MS;
    int32 const to = toHit + ULDUAR_ALGALON_UNDER_TAIL_MS;
    int32 const stretchFrom = toHit - (ULDUAR_ALGALON_HIDE_MARGIN_MS + ULDUAR_ALGALON_UNDER_HIDE_STRETCH_MS -
                                       ULDUAR_ALGALON_UNDER_DEATH_LEAD_MS);
    state.underFromMs = now + static_cast<uint32>(std::max(0, from));
    state.underToMs = now + static_cast<uint32>(std::max(0, to));

    std::unordered_set<ObjectGuid> const planned = std::move(state.underStars);
    state.underStars.clear();
    bool const releasing =
        toCast <= ULDUAR_ALGALON_UNDER_RELEASE_FROM_MS && toCast > ULDUAR_ALGALON_UNDER_RELEASE_TO_MS;
    std::vector<AlgalonScanUnit*> kept;
    std::vector<AlgalonScanUnit*> candidates;
    for (AlgalonScanUnit& star : state.stars)
    {
        star.underLo = 0;
        star.underHi = 0;
        if (state.underReleased.count(star.guid) || star.guid == state.shelterStar ||
            star.guid == state.pairStar.Get() || !star.tickHp ||
            !UnderBand(star.tickHp, star.nextTickMs, from, to, star.underLo, star.underHi))
            continue;

        if (!planned.count(star.guid))
        {
            if (DrainDeathMs(star) >= from)
                candidates.push_back(&star);

            continue;
        }

        if (DrainDeathMs(star) < stretchFrom)
        {
            ReleaseUnderStar(group, state, star, "early", toCast);
            continue;
        }

        kept.push_back(&star);
    }

    std::sort(kept.begin(), kept.end(), [&state](AlgalonScanUnit const* a, AlgalonScanUnit const* b)
              {
                  bool const aFinish = a->guid == state.finishLatch;
                  bool const bFinish = b->guid == state.finishLatch;
                  if (aFinish != bFinish)
                      return aFinish;

                  return BulkLeftHp(*a) < BulkLeftHp(*b);
              });

    int32 work = 0;
    for (AlgalonScanUnit* star : kept)
    {
        int32 const own = BulkWorkMs(state, *star);
        if (releasing && work + own > toCast)
        {
            auto const since = state.underLateMs.try_emplace(star->guid, now).first;
            if (getMSTimeDiff(since->second, now) >= ULDUAR_ALGALON_UNDER_LATE_HOLD_MS)
            {
                ReleaseUnderStar(group, state, *star, "late", toCast);
                continue;
            }
        }
        else
            state.underLateMs.erase(star->guid);

        work += own;
        state.underStars.insert(star->guid);
    }

    int32 const available = toCast - ULDUAR_ALGALON_UNDER_FINISH_MS;
    std::sort(candidates.begin(), candidates.end(), [&state](AlgalonScanUnit const* a, AlgalonScanUnit const* b)
              { return BulkWorkMs(state, *a) < BulkWorkMs(state, *b); });

    for (AlgalonScanUnit const* star : candidates)
    {
        int32 const own = BulkWorkMs(state, *star);
        if (work + own > available)
            break;

        work += own;
        state.underStars.insert(star->guid);
    }

    MarkUnder(state, now);
}

AlgalonScanUnit const* UnderBulkStar(Group* group, AlgalonEncounterState& state, uint32 now)
{
    ValidateUnderFinish(group, state);
    AlgalonScanUnit const* latched = FindScanned(state.stars, state.bulkStar);
    if (!latched || !latched->under || !BulkLeftHp(*latched))
    {
        state.bulkStar = ObjectGuid::Empty;
        latched = nullptr;
    }

    if (state.bigBangCasting || !state.nextBigBangMs)
        return nullptr;

    int32 const toCast = MsUntil(state.nextBigBangMs, now);
    if (!state.finishLatch.IsEmpty() && state.finishStar.Get().IsEmpty() && state.cofinisherLatch.IsEmpty())
        ElectCofinisher(group, state, toCast);

    if (latched && !HandOverFinish(group, state, *latched, toCast))
        return latched;

    int32 work = 0;
    for (AlgalonScanUnit const& star : state.stars)
        if (star.under && BulkLeftHp(star))
            work += BulkWorkMs(state, star);

    if (!latched && toCast > work + ULDUAR_ALGALON_UNDER_BULK_SLACK_MS)
        return nullptr;

    AlgalonScanUnit const* next = PickBulkStar(state);
    if (next && HandOverFinish(group, state, *next, toCast))
        next = PickBulkStar(state);

    if (!next)
        return nullptr;

    state.bulkStar = next->guid;
    return next;
}

void StopCastsAtLine(Player* bot, Group* group, AlgalonEncounterState const& state, char const* window)
{
    ObjectGuid const skull = group->GetTargetIcon(RtiTargetValue::skullIndex);
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!IsBot(member))
            continue;

        ObjectGuid const focus = StarFocusOf(state, member->GetGUID());
        for (CurrentSpellTypes const type : {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL, CURRENT_AUTOREPEAT_SPELL})
        {
            Spell* spell = member->GetCurrentSpell(type);
            ObjectGuid const target = spell ? spell->m_targets.GetUnitTargetGUID() : ObjectGuid::Empty;
            AlgalonScanUnit const* scanned = target.IsEmpty() ? nullptr : FindScanned(state.stars, target);
            if (!scanned || !scanned->under ||
                (target == focus && target == state.focusStar.Get() && std::strcmp(window, "under")))
                continue;

            bool const left = target != focus && target != skull;
            Creature* star = Resolve(bot, target);
            if (star && (left || star->GetHealth() <= StopLineHp(*scanned) + scanned->pendingHp))
                member->InterruptSpell(type);
        }
    }
}

void CommitBulkSpeed(AlgalonEncounterState& state, uint32 now)
{
    AlgalonScanUnit const* star = FindScanned(state.stars, state.bulkFrom);
    uint32 const span = getMSTimeDiff(state.bulkFromMs, now);
    if (star && span && star->healthPct < state.bulkFromPct)
    {
        float const lost = state.bulkFromPct - star->healthPct;
        if (state.bulkCycle != state.bulkFromCycle)
        {
            state.bulkCycle = state.bulkFromCycle;
            state.bulkCycleLostPct = 0.0f;
            state.bulkCycleMs = 0;
            state.bulkCycleTeamMs = 0;
        }

        state.bulkCycleLostPct += lost;
        state.bulkCycleMs += span;
        state.bulkCycleTeamMs += state.bulkFromTeam * span;
        if (span >= ULDUAR_ALGALON_STAR_LOG_MS)
        {
            state.bulkPctPerSec = std::min(lost * IN_MILLISECONDS / span, ULDUAR_ALGALON_STAR_KILL_PEAK_PCT_PER_SEC);
            state.bulkTeam = state.bulkFromTeam;
        }
    }

    state.bulkFrom = ObjectGuid::Empty;
}

int32 CastStarDeathMs(AlgalonEncounterState const& state, int32 remaining, uint32 now)
{
    int32 earliest = std::numeric_limits<int32>::max();
    if (!state.bigBangCasting)
        return earliest;

    int32 const age = state.lastTickMs ? static_cast<int32>(getMSTimeDiff(state.lastTickMs, now)) : 0;
    for (AlgalonScanUnit const& star : state.stars)
    {
        if (!star.tickHp)
            continue;

        int32 const death = DrainDeathMs(star) - age;
        if (death <= remaining + ULDUAR_ALGALON_UNDER_TAIL_MS)
            earliest = std::min(earliest, death);
    }

    return earliest;
}

int32 UnderHideExtraMs(AlgalonEncounterState const& state, int32 remaining, uint32 now)
{
    int32 const earliest = CastStarDeathMs(state, remaining, now);
    if (earliest == std::numeric_limits<int32>::max())
    {
        bool const unread = state.bigBangCasting &&
                            std::any_of(state.stars.begin(), state.stars.end(), [](AlgalonScanUnit const& star)
                                        { return star.under && !star.tickHp; });
        return unread ? ULDUAR_ALGALON_UNDER_HIDE_EXTRA_MS : 0;
    }

    int32 const extra =
        std::max(ULDUAR_ALGALON_UNDER_HIDE_EXTRA_MS,
                 remaining - earliest + ULDUAR_ALGALON_UNDER_DEATH_LEAD_MS - ULDUAR_ALGALON_HIDE_MARGIN_MS);
    return std::min(extra, ULDUAR_ALGALON_UNDER_HIDE_STRETCH_MS);
}
}
