/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsTargets.h"

#include <algorithm>
#include <array>
#include <tuple>
#include <utility>

#include "Creature.h"
#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsIce.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr std::array DANGER_ORDER = {ChampionKind::Rogue, ChampionKind::DeathKnight,
                                     ChampionKind::RetributionPaladin, ChampionKind::Warrior};
constexpr std::array FEAR_CASTERS = {ChampionKind::Warlock, ChampionKind::DisciplinePriest,
                                     ChampionKind::ShadowPriest, ChampionKind::Warrior};

constexpr float PACK_RADIUS = 20.0f;
constexpr float PACK_SEED_RADIUS = 15.0f;
constexpr float PULLED_FROM_PACK = 20.0f;
constexpr float PULLED_CLEAR = 12.0f;
constexpr float PULLED_SWITCH_MIN_PCT = 30.0f;
constexpr float GRIP_JUMP_YD = 10.0f;
constexpr uint32 GRIP_JUMP_MS = 1000;
constexpr uint32 TRACK_STEP_MS = 200;
constexpr float ESCAPE_DIST = 20.0f;

bool InPack(FactionChampionsState const& state, Champion const& champion)
{
    return champion.inCombat && champion.guid != state.killTarget.Get();
}

std::optional<Point> PackMean(FactionChampionsState const& state, Point around)
{
    std::vector<Point> packed;
    for (Champion const& champion : state.champions)
        if (InPack(state, champion) && Distance(around, champion.at) <= PACK_RADIUS)
            packed.push_back(champion.at);

    return packed.empty() ? std::nullopt : std::optional(MeanOf(packed));
}

Champion const* DensestSpot(FactionChampionsState const& state)
{
    Champion const* densest = nullptr;
    std::ptrdiff_t most = 0;
    for (Champion const& champion : state.champions)
    {
        if (!InPack(state, champion))
            continue;

        auto const packed = std::ranges::count_if(
            state.champions, [&champion](Champion const& other)
            { return other.inCombat && Distance(other.at, champion.at) <= PACK_SEED_RADIUS; });
        if (!densest || packed > most)
        {
            densest = &champion;
            most = packed;
        }
    }

    return densest;
}

void TrackHealer(FactionChampionsState& state, Champion const& champion, uint32 now)
{
    std::vector<TrackPoint>& track = state.tracks[champion.guid];
    std::erase_if(track, [now](TrackPoint const& point) { return getMSTimeDiff(point.ms, now) > GRIP_JUMP_MS; });
    if (std::ranges::any_of(track, [&champion](TrackPoint const& point)
                            { return Distance(point.at, champion.at) >= GRIP_JUMP_YD; }))
        state.gripped.insert(champion.guid);

    if (track.empty() || getMSTimeDiff(track.back().ms, now) >= TRACK_STEP_MS)
        track.push_back({now, champion.at});
}

Champion const* BestPulled(FactionChampionsState const& state, ObjectGuid exclude)
{
    Champion const* best = nullptr;
    for (Champion const& champion : state.champions)
        if (champion.inCombat && champion.touchable && champion.pulled && champion.guid != exclude &&
            (!best || champion.packDist > best->packDist))
            best = &champion;

    return best;
}

Champion const* BestCandidate(FactionChampionsState const& state, bool touchable, ObjectGuid exclude)
{
    return state.First(
        [touchable, exclude](Champion const& champion)
        { return champion.inCombat && champion.touchable == touchable && champion.guid != exclude; });
}

template <class Pick>
Unit* PickedChampion(Player* bot, Pick const& pick)
{
    FactionChampionsState const* state = LiveChampions(bot);
    return state ? AliveCreature(bot, pick(*state)) : nullptr;
}
}

void ScanChampions(FactionChampionsState& state, Player* bot)
{
    static ToCEntrySet const championSet(ChampionEntries());
    std::vector<Creature*> creatures;
    GetCreatureListWithEntriesInGrid(bot, creatures, championSet, CHAMPION_SEARCH_RADIUS);

    state.champions.clear();
    for (Creature* creature : creatures)
    {
        if (!creature || !creature->IsAlive())
            continue;

        Champion champion;
        champion.guid = creature->GetGUID();
        champion.kind = KindOf(creature);
        champion.inCombat = creature->IsInCombat();
        champion.touchable = !(creature->IsImmunedToDamage(SPELL_SCHOOL_MASK_NORMAL) &&
                               creature->IsImmunedToDamage(SPELL_SCHOOL_MASK_MAGIC));
        champion.healthPct = creature->GetHealthPct();
        champion.ccAura = PlayerCcAura(creature);
        champion.disarmed = creature->HasAuraType(SPELL_AURA_MOD_DISARM);
        champion.at = At(creature);
        champion.iced = std::any_of(state.ice.begin(), state.ice.end(),
                                    [creature](auto const& duty)
                                    {
                                        return duty.second == creature->GetGUID() &&
                                               creature->HasAura(SPELL_CHAINS_OF_ICE, duty.first);
                                    });
        Player* victim = HeldBy(creature);
        champion.covered = champion.iced || (victim && PlayerbotAI::IsTank(victim));
        champion.escapee = creature->GetExactDist2d(&state.packCentre) > ESCAPE_DIST && !champion.covered;
        state.champions.push_back(champion);
    }

    std::ranges::sort(state.champions, {}, [](Champion const& champion)
                      { return std::tuple(champion.kind, champion.guid.GetRawValue()); });
}

void UpdatePack(FactionChampionsState& state, uint32 now)
{
    std::optional<Point> centre = PackMean(state, {state.packCentre.GetPositionX(), state.packCentre.GetPositionY()});
    if (!centre)
        if (Champion const* densest = DensestSpot(state))
            centre = PackMean(state, densest->at);

    if (centre)
        state.packCentre.Relocate(centre->x, centre->y);

    for (Champion& champion : state.champions)
    {
        champion.packDist = state.packCentre.GetExactDist2d(champion.at.x, champion.at.y);
        if (!champion.Heals())
            continue;

        TrackHealer(state, champion, now);
        if (champion.packDist < PULLED_FROM_PACK)
            state.gripped.erase(champion.guid);

        champion.pulled = champion.inCombat && state.gripped.count(champion.guid) &&
                          !state.First(
                              [&champion](Champion const& other)
                              {
                                  return other.guid != champion.guid &&
                                         Distance(other.at, champion.at) < PULLED_CLEAR;
                              });
    }
}

Champion const* PackHealer(FactionChampionsState const& state)
{
    Champion const* kill = state.Fighting(state.killTarget.Get());
    if (!kill)
        return nullptr;

    Champion const* best = nullptr;
    for (Champion const& champion : state.champions)
        if (champion.Heals() && champion.inCombat && !champion.pulled && champion.guid != kill->guid &&
            champion.guid != state.suspended &&
            (!best || Distance(champion.at, kill->at) < Distance(best->at, kill->at)))
            best = &champion;

    return best;
}

void UpdateDanger(FactionChampionsState& state)
{
    auto const rank = [](Champion const& champion)
    {
        return std::pair(champion.ccAura || champion.disarmed,
                         std::ranges::find(DANGER_ORDER, champion.kind) - DANGER_ORDER.begin());
    };

    Champion const* best = nullptr;
    for (Champion const& champion : state.champions)
        if (InPack(state, champion) && !champion.pulled && !champion.iced && champion.guid != state.suspended &&
            std::ranges::find(DANGER_ORDER, champion.kind) != DANGER_ORDER.end() &&
            (!best || rank(champion) < rank(*best)))
            best = &champion;

    state.danger = best ? best->guid : ObjectGuid::Empty;
}

void UpdateKillLatch(FactionChampionsState& state, Player* bot)
{
    ObjectGuid const latched = state.killTarget.Get();
    Champion const* current = state.Fighting(latched);
    Champion const* suspended = state.Fighting(state.suspended);
    if (!suspended)
        state.suspended.Clear();

    Champion const* skulled = state.Fighting(state.skulled);
    if (skulled && skulled->touchable)
    {
        if (skulled->guid != latched)
        {
            if (skulled->guid == state.suspended)
                state.suspended.Clear();

            RaidObs::Note(bot, "fc.switch", "skull");
            state.killTarget = skulled->guid;
        }

        return;
    }

    Champion const* next = nullptr;
    char const* reason = nullptr;
    if (current && current->touchable)
    {
        Champion const* best = BestCandidate(state, true, ObjectGuid::Empty);
        bool const healerBack = suspended && suspended->Heals() && !current->Heals();
        if (suspended && suspended->touchable && (healerBack || suspended->healthPct <= current->healthPct))
        {
            next = suspended;
            reason = "back";
            state.suspended.Clear();
        }
        else if (!current->Heals() && best && best->Heals())
        {
            next = best;
            reason = "healer";
        }
        else if (!current->pulled && state.outOnce != current->guid && current->healthPct > PULLED_SWITCH_MIN_PCT)
        {
            next = BestPulled(state, current->guid);
            reason = "pulled";
        }
    }
    else if (current)
    {
        next = BestPulled(state, current->guid);
        if (!next)
            next = BestCandidate(state, true, current->guid);

        reason = "immune";
        if (next)
            state.suspended = current->guid;
    }
    else
    {
        next = BestPulled(state, ObjectGuid::Empty);
        for (bool touchable : {true, false})
            if (!next)
                next = BestCandidate(state, touchable, ObjectGuid::Empty);

        reason = latched.IsEmpty() ? "first" : "dead";
        if (next && next->guid == state.suspended)
            state.suspended.Clear();

        if (next && !next->Heals())
            if (Champion const* shielded = state.First(
                    [](Champion const& champion)
                    { return champion.Heals() && champion.inCombat && !champion.touchable; }))
                state.suspended = shielded->guid;
    }

    if (next)
        RaidObs::Note(bot, "fc.switch", reason);
    else
        next = current;

    ObjectGuid const kill = next ? next->guid : ObjectGuid::Empty;
    state.killTarget = kill;
    if (state.outOnce != kill)
        state.outOnce.Clear();

    if (next && next->pulled)
        state.outOnce = kill;
}

Unit* KillTarget(Player* bot)
{
    return PickedChampion(bot, [](FactionChampionsState const& state) { return state.killTarget.Get(); });
}

Unit* SuspendedTarget(Player* bot)
{
    return PickedChampion(bot, [](FactionChampionsState const& state) { return state.suspended; });
}

Unit* DangerTarget(Player* bot)
{
    return PickedChampion(bot, [](FactionChampionsState const& state) { return state.danger.Get(); });
}

Unit* FocusPick(Player* bot)
{
    return !PlayerbotAI::IsHeal(bot) && IceDutyOf(bot).IsEmpty() ? KillTarget(bot) : nullptr;
}

std::vector<Unit*> ChampionsInCombat(Player* bot)
{
    std::vector<Unit*> fighting;
    if (FactionChampionsState const* state = LiveChampions(bot))
        for (Champion const& champion : state->champions)
            if (Creature* creature = champion.inCombat ? AliveCreature(bot, champion.guid) : nullptr)
                fighting.push_back(creature);

    return fighting;
}

bool ChampionIs(Player* bot, Unit* champion, bool Champion::*what)
{
    FactionChampionsState const* state = champion ? LiveChampions(bot) : nullptr;
    Champion const* found = state ? state->Fighting(champion->GetGUID()) : nullptr;
    return found && found->*what;
}

std::optional<Position> PackCentre(Player* bot)
{
    FactionChampionsState const* state = LiveChampions(bot);
    return state ? std::optional(state->packCentre) : std::nullopt;
}

bool FearCasterUp(Player* bot)
{
    FactionChampionsState const* state = LiveChampions(bot);
    return state && state->First(
                        [](Champion const& champion)
                        { return std::ranges::find(FEAR_CASTERS, champion.kind) != FEAR_CASTERS.end(); });
}
}
