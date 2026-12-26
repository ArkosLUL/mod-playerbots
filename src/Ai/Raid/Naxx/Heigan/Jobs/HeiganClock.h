/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_HEIGANCLOCK_H
#define _PLAYERBOT_HEIGANCLOCK_H

#include "HeiganState.h"

class Creature;

namespace NaxxHeigan
{
struct Beat
{
    Phase phase = Phase::None;
    bool synced = false;
    uint32 elapsedMs = 0;
    uint32 erupted = 0;

    bool Fast() const { return phase == Phase::FastDance; }
};

Beat BeatAt(HeiganEncounterState const& state, uint32 now);
Beat BeatOf(Player* bot);
void UpdateClock(HeiganEncounterState& state, Creature* boss, uint32 now);

bool LastErupted(Beat const& beat);
uint32 SafePlace(Beat const& beat);
uint32 LedgeLeaveInMs(Beat const& beat);
uint32 StepInMs(Beat const& beat);
uint32 EruptsInMs(Beat const& beat);
uint32 CloudInMs(Beat const& beat);
uint32 SlowLeftMs(Beat const& beat);
bool PackTime(Beat const& beat);
}

#endif
