/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HeiganClock.h"
#include "Creature.h"
#include "Player.h"
#include "Timer.h"
#include <algorithm>
#include <limits>

namespace NaxxHeigan
{
namespace
{
constexpr uint32 SPELL_PLAGUE_CLOUD = 29350;

struct Dance
{
    uint32 firstMs;
    uint32 everyMs;
    uint32 eruptions;
    uint32 lengthMs;
};

constexpr Dance SLOW = {15000, 10000, 8, 90000};
constexpr Dance FAST = {7000, 4000, 10, 45000};

constexpr uint32 STEP_DELAY_MS = 250;
constexpr uint32 CLOUD_AFTER_MS = 1000;
constexpr uint32 PACK_OFF_MS = 41000;
constexpr uint32 ROUND = 6;
constexpr float PULL_HEALTH_PCT = 99.0f;
constexpr uint32 NEVER = std::numeric_limits<uint32>::max();

Dance const& DanceOf(Beat const& beat) { return beat.Fast() ? FAST : SLOW; }

constexpr uint32 StepMs(Dance const& dance, uint32 eruption)
{
    return dance.firstMs + eruption * dance.everyMs + STEP_DELAY_MS;
}

constexpr uint32 LEDGE_LEAVE_MS = StepMs(SLOW, SLOW.eruptions - 1);

uint32 Left(uint32 atMs, uint32 elapsedMs) { return atMs > elapsedMs ? atMs - elapsedMs : 0; }
}

Beat BeatAt(HeiganEncounterState const& state, uint32 now)
{
    Beat beat{state.phase.Get(), state.synced.Get(), getMSTimeDiff(state.phaseMs, now), 0};
    Dance const& dance = DanceOf(beat);
    if (beat.synced && beat.elapsedMs >= StepMs(dance, 0))
        beat.erupted = std::min(dance.eruptions, 1 + (beat.elapsedMs - StepMs(dance, 0)) / dance.everyMs);

    return beat;
}

Beat BeatOf(Player* bot) { return BeatAt(HeiganStateOf(bot), getMSTime()); }

void UpdateClock(HeiganEncounterState& state, Creature* boss, uint32 now)
{
    bool const fast = boss->HasReactState(REACT_PASSIVE) || boss->HasAura(SPELL_PLAGUE_CLOUD);
    Phase const phase = fast ? Phase::FastDance : Phase::SlowDance;
    if (state.phase.Get() != phase)
    {
        state.synced = state.phase.Get() != Phase::None || (!fast && boss->GetHealthPct() > PULL_HEALTH_PCT);
        state.phase = phase;
        state.phaseMs = now;
    }

    state.place = state.synced.Get() ? SafePlace(BeatAt(state, now)) + 1 : 0;
}

bool LastErupted(Beat const& beat) { return beat.erupted == DanceOf(beat).eruptions; }

uint32 SafePlace(Beat const& beat)
{
    if (LastErupted(beat))
        return 0;

    uint32 const step = beat.erupted % ROUND;
    return std::min(step, ROUND - step);
}

uint32 LedgeLeaveInMs(Beat const& beat)
{
    if (!beat.synced)
        return NEVER;

    return Left(beat.Fast() ? FAST.lengthMs + LEDGE_LEAVE_MS : LEDGE_LEAVE_MS, beat.elapsedMs);
}

uint32 StepInMs(Beat const& beat)
{
    if (!beat.synced)
        return NEVER;

    Dance const& dance = DanceOf(beat);
    uint32 const step = LastErupted(beat) ? dance.lengthMs + StepMs(beat.Fast() ? SLOW : FAST, 0)
                                          : StepMs(dance, beat.erupted);
    return Left(step, beat.elapsedMs);
}

uint32 EruptsInMs(Beat const& beat) { return beat.synced ? Left(StepInMs(beat), STEP_DELAY_MS) : NEVER; }

uint32 CloudInMs(Beat const& beat) { return beat.Fast() ? 0 : Left(SLOW.lengthMs + CLOUD_AFTER_MS, beat.elapsedMs); }

uint32 SlowLeftMs(Beat const& beat)
{
    if (beat.Fast())
        return 0;

    return beat.synced ? Left(SLOW.lengthMs, beat.elapsedMs) : NEVER;
}

bool PackTime(Beat const& beat) { return beat.Fast() && beat.synced && beat.elapsedMs < PACK_OFF_MS; }
}
