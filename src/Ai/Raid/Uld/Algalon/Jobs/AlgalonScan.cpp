/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AlgalonScan.h"

#include <algorithm>
#include <cstdio>
#include <limits>
#include <list>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "CellImpl.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Map.h"
#include "Player.h"
#include "RaidObs.h"
#include "SharedDefines.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace UldAlgalon
{
namespace
{
std::string DescribeYards(float yards)
{
    if (yards == std::numeric_limits<float>::max())
        return "-";

    char buffer[16];
    std::snprintf(buffer, sizeof(buffer), "%.1f", yards);
    return buffer;
}

struct AlgalonRoomCreatureCheck
{
    bool operator()(Creature* creature) const
    {
        switch (creature->GetEntry())
        {
            case PB_NPC_COLLAPSING_STAR:
            case PB_NPC_BLACK_HOLE:
            case PB_NPC_WORM_HOLE:
            case PB_NPC_LIVING_CONSTELLATION:
            case NPC_ALGALON_ASTEROID_TARGET_1:
            case NPC_ALGALON_ASTEROID_TARGET_2:
            case PB_NPC_UNLEASHED_DARK_MATTER:
                break;
            default:
                return false;
        }

        return creature->IsAlive() &&
               creature->GetExactDist2d(ULDUAR_ALGALON_ROOM_CENTER.GetPositionX(),
                                        ULDUAR_ALGALON_ROOM_CENTER.GetPositionY()) <= ULDUAR_ALGALON_SCAN_RADIUS;
    }
};

void NoteMeteor(Creature* boss, Creature* marker)
{
    if (!RaidObs::Active() || marker->GetEntry() != NPC_ALGALON_ASTEROID_TARGET_2)
        return;

    uint32 const spell =
        boss->GetMap()->Is25ManRaid() ? SPELL_ALGALON_COSMIC_SMASH_DAMAGE_25 : SPELL_ALGALON_COSMIC_SMASH_DAMAGE;
    Position const impact(marker->GetPositionX(), marker->GetPositionY(), ULDUAR_ALGALON_ROOM_CENTER.GetPositionZ());
    RaidObs::NoteHazardCircle(boss->GetMap(), spell, impact, 6.0f, ULDUAR_ALGALON_MARKER_LIFETIME_MS);
}

void LogStarHealth(AlgalonEncounterState const& state, AlgalonScanUnit& star, uint32 now,
                   std::unordered_map<ObjectGuid, std::vector<std::pair<uint32, float>>>& logs)
{
    std::vector<std::pair<uint32, float>> log;
    auto const previous = state.starHealthLog.find(star.guid);
    if (previous != state.starHealthLog.end())
        log = previous->second;

    if (log.empty() || getMSTimeDiff(log.back().first, now) >= ULDUAR_ALGALON_STAR_LOG_STEP_MS)
        log.emplace_back(now, star.healthPct);

    while (log.size() > 1 && getMSTimeDiff(log.front().first, now) > ULDUAR_ALGALON_STAR_LOG_MS)
        log.erase(log.begin());

    uint32 const span = getMSTimeDiff(log.front().first, now);
    star.lossMeasured = span >= ULDUAR_ALGALON_STAR_LOG_MIN_MS;
    if (star.lossMeasured)
        star.lossPctPerSec =
            std::max(ULDUAR_ALGALON_STAR_DRAIN_PCT_PER_SEC,
                     (log.front().second - star.healthPct) * IN_MILLISECONDS / static_cast<float>(span));

    logs[star.guid] = std::move(log);
}

uint32 PendingPeriodicHp(Creature* star)
{
    uint64 pending = 0;
    for (AuraType const type :
         {SPELL_AURA_PERIODIC_DAMAGE, SPELL_AURA_PERIODIC_LEECH, SPELL_AURA_PERIODIC_DAMAGE_PERCENT})
    {
        for (AuraEffect const* effect : star->GetAuraEffectsByType(type))
        {
            int32 const left = effect->GetTotalTicks() - static_cast<int32>(effect->GetTickNumber());
            if (effect->GetId() == SPELL_ALGALON_COLLAPSE || left <= 0 || effect->GetAmount() <= 0)
                continue;

            uint32 const tick = type == SPELL_AURA_PERIODIC_DAMAGE_PERCENT
                                    ? star->CountPctFromMaxHealth(effect->GetAmount())
                                    : static_cast<uint32>(effect->GetAmount());
            pending += static_cast<uint64>(tick) * left;
        }
    }

    SpellInfo const* explosive = sSpellMgr->GetSpellInfo(SPELL_ALGALON_EXPLOSIVE_SHOT_TICK);
    for (AuraEffect const* effect : star->GetAuraEffectsByType(SPELL_AURA_PERIODIC_DUMMY))
    {
        SpellInfo const* info = effect->GetSpellInfo();
        int32 const left = effect->GetTotalTicks() - static_cast<int32>(effect->GetTickNumber());
        Unit* caster = effect->GetCaster();
        if (!explosive || !caster || left <= 0 || effect->GetAmount() <= 0 ||
            info->SpellFamilyName != SPELLFAMILY_HUNTER ||
            !(info->SpellFamilyFlags[1] & ULDUAR_ALGALON_EXPLOSIVE_SHOT_FAMILY_FLAG_1))
            continue;

        uint32 const done = caster->SpellDamageBonusDone(star, explosive, static_cast<uint32>(effect->GetAmount()),
                                                         SPELL_DIRECT_DAMAGE, EFFECT_0);
        uint32 const tick = star->SpellDamageBonusTaken(caster, explosive, done, SPELL_DIRECT_DAMAGE);
        pending += static_cast<uint64>(tick) * left;
    }

    return static_cast<uint32>(std::min<uint64>(pending, star->GetHealth()));
}
}

void ScanRoom(Player* bot, Creature* boss, AlgalonEncounterState& state, uint32 now)
{
    std::vector<AlgalonScanUnit> const previousHoles = std::move(state.holes);
    std::vector<AlgalonScanUnit> const previousStars = std::move(state.stars);
    size_t const previousConstellations = state.constellations.size();
    bool const hadWormHoles = state.wormHolesSeen;

    state.stars.clear();
    state.holes.clear();
    state.constellations.clear();
    state.markers.clear();
    state.darkMatter.clear();
    std::unordered_map<ObjectGuid, uint32> markerSeenMs;
    std::unordered_map<ObjectGuid, uint32> starSeenMs;
    std::unordered_map<ObjectGuid, std::vector<std::pair<uint32, float>>> starHealthLog;

    std::list<Creature*> found;
    AlgalonRoomCreatureCheck check;
    Acore::CreatureListSearcher<AlgalonRoomCreatureCheck> searcher(boss, found, check);
    Cell::VisitObjects(ULDUAR_ALGALON_ROOM_CENTER.GetPositionX(), ULDUAR_ALGALON_ROOM_CENTER.GetPositionY(),
                       boss->GetMap(), searcher, ULDUAR_ALGALON_SCAN_RADIUS);

    for (Creature* creature : found)
    {
        AlgalonScanUnit unit;
        unit.guid = creature->GetGUID();
        unit.position = creature->GetPosition();
        Unit* victim = creature->GetVictim();
        unit.victim = victim ? victim->GetGUID() : ObjectGuid::Empty;
        unit.healthPct = creature->GetHealthPct();
        unit.active = !creature->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE);

        switch (creature->GetEntry())
        {
            case PB_NPC_COLLAPSING_STAR:
            {
                auto const seen = state.starSeenMs.find(unit.guid);
                unit.firstSeenMs = seen != state.starSeenMs.end() ? seen->second : now;
                starSeenMs[unit.guid] = unit.firstSeenMs;
                unit.health = creature->GetHealth();
                unit.pendingHp = PendingPeriodicHp(creature);
                unit.tickHp = std::max<uint32>(1, creature->CountPctFromMaxHealth(1));
                if (AuraEffect const* drain = creature->GetAuraEffect(SPELL_ALGALON_COLLAPSE, EFFECT_0))
                    unit.nextTickMs = std::max(0, drain->GetPeriodicTimer());
                unit.under = state.underStars.count(unit.guid) > 0;
                LogStarHealth(state, unit, now, starHealthLog);
                state.stars.push_back(unit);
                break;
            }
            case PB_NPC_WORM_HOLE:
                state.wormHolesSeen = true;
                [[fallthrough]];
            case PB_NPC_BLACK_HOLE:
                state.holes.push_back(unit);
                break;
            case PB_NPC_LIVING_CONSTELLATION:
                unit.active = unit.active && creature->AI() && creature->AI()->GetData(0);
                state.constellations.push_back(unit);
                break;
            case PB_NPC_UNLEASHED_DARK_MATTER:
                state.darkMatter.push_back(unit);
                break;
            default:
            {
                auto const seen = state.markerSeenMs.find(unit.guid);
                if (seen == state.markerSeenMs.end())
                {
                    NoteMeteor(boss, creature);
                    state.nextSmashImpactMs =
                        now + ULDUAR_ALGALON_COSMIC_SMASH_IMPACT_MS + ULDUAR_ALGALON_COSMIC_SMASH_INTERVAL_MS;
                }

                uint32 const seenMs = seen != state.markerSeenMs.end() ? seen->second : now;
                markerSeenMs[unit.guid] = seenMs;
                if (getMSTimeDiff(seenMs, now) <= ULDUAR_ALGALON_MARKER_LIFETIME_MS)
                    state.markers.push_back(unit);
                break;
            }
        }
    }

    state.markerSeenMs = std::move(markerSeenMs);
    state.starSeenMs = std::move(starSeenMs);
    state.starHealthLog = std::move(starHealthLog);

    bool const phaseTwoStarted = state.wormHolesSeen && !hadWormHoles;
    auto const gone = [&state](AlgalonScanUnit const& star) { return !FindScanned(state.stars, star.guid); };
    bool const starDied = std::any_of(previousStars.begin(), previousStars.end(), gone);
    if (starDied && !phaseTwoStarted)
        state.lastStarDeathMs = now;

    bool const despawnedAll = !previousHoles.empty() && state.holes.empty() && state.stars.empty() &&
                              state.constellations.empty() && (!previousStars.empty() || previousConstellations);
    if (!RaidObs::Active() || despawnedAll)
        return;

    if (!phaseTwoStarted)
    {
        for (AlgalonScanUnit const& star : previousStars)
        {
            if (FindScanned(state.stars, star.guid))
                continue;

            float const drainedTo = 100.0f - static_cast<float>(getMSTimeDiff(star.firstSeenMs, now)) / IN_MILLISECONDS;
            char const* cause = "chewed";
            if (star.under)
            {
                int32 const sinceFrom = static_cast<int32>(now - state.underFromMs);
                int32 const sinceTo = static_cast<int32>(now - state.underToMs);
                cause = sinceFrom < 0 ? "early" : (sinceTo > 0 ? "late" : "under");
            }
            else if (star.guid == state.focusStar.Get())
                cause = "killed";
            else if (star.healthPct >= drainedTo - ULDUAR_ALGALON_STAR_DRAIN_SLACK_PCT)
                cause = "drained";

            RaidObs::Note(bot, "algalon.stardeath",
                          std::string(cause) + " " + DescribeYards(NearestRaidMember(bot->GetGroup(), star.position)));
        }
    }

    for (AlgalonScanUnit const& hole : previousHoles)
    {
        if (FindScanned(state.holes, hole.guid))
            continue;

        char const* reason = "stray";
        if (IsKiteHole(state, hole))
            reason = "kite";
        else if (phaseTwoStarted)
            reason = "phase2";
        else if (state.bigBangCasting)
            reason = "bigbang";

        RaidObs::Note(bot, "algalon.holelost", reason);
    }
}

AlgalonPhase ReadPhase(Creature* boss, AlgalonEncounterState const& state)
{
    if (state.engagedSeen && boss->GetFaction() == FACTION_FRIENDLY)
        return AlgalonPhase::Won;

    if (!boss->IsInCombat())
        return AlgalonPhase::Idle;

    if (boss->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
        return AlgalonPhase::Intro;

    return state.wormHolesSeen ? AlgalonPhase::Two : AlgalonPhase::One;
}
}
