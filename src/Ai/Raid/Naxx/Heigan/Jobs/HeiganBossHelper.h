/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_HEIGANBOSSHELPER_H
#define PLAYERBOTS_HEIGANBOSSHELPER_H

#include <utility>
#include <vector>

#include "AiObject.h"
#include "ObjectGuid.h"
#include "Playerbots.h"

// The eruption schedule carries no RNG, so the safe zone is a pure function of the phase start.
// The boss never casts Eruption itself (the floor GameObjects do) and instance_naxxramas exposes no
// GetData, so a timer model anchored on the phase edge is the only thing the module can observe.
class HeiganBossHelper : public AiObject
{
public:
    const std::pair<float, float> platform = {2794.26f, -3706.67f};
    // Platform and arena sit on different Z-levels; both are explicit so nobody paths to an arena
    // waypoint while still holding the platform Z.
    const float platformZ = 276.54f;
    const float arenaZ = 264.00f;
    // Index i is the core's eruption section 3 - i. Index 0 is safe for the first eruption of every
    // phase; the walk from there is 0,1,2,3,2,1,0,...
    const std::vector<std::pair<float, float>> waypoints = {{2794.88f, -3668.12f},
                                                            {2775.49f, -3674.43f},
                                                            {2762.30f, -3684.59f},
                                                            {2755.99f, -3703.96f}};

    // Ranged hold the ledge through the slow dance, but the ramp down is a long walk and Plague
    // Cloud lands on the ledge one second after Heigan teleports up. Leave well before that.
    static constexpr uint32 LedgeDepartureMs = 12000;

    HeiganBossHelper(PlayerbotAI* botAI) : AiObject(botAI) {}

    bool UpdateBossAI();

    Unit* GetBoss() const { return _unit; }
    bool IsFastDance() const { return _state && _state->fastDance; }
    bool IsSynced() const { return _state && _state->synced; }
    bool IsOnPlatform() const { return bot->IsWithinDist2d(platform.first, platform.second, PlatformTolerance); }

    // Nothing on the ledge erupts, so it also serves as the parking spot when the phase clock is
    // unknown - but only while Heigan is down in the arena, since he teleports up for the fast dance.
    bool ShouldHoldLedge() const;

    // Safe waypoint for the *next* eruption, so bots step into the new zone the moment the previous
    // one has landed.
    uint32 SafeIndex() const;

    uint32 MsUntilNextEruption() const;

    uint32 MsUntilNextPhase() const;

private:
    static constexpr uint32 SlowFirstEruptionMs = 15000;
    static constexpr uint32 SlowPeriodMs = 10000;
    static constexpr uint32 SlowPhaseMs = 90000;
    static constexpr uint32 FastFirstEruptionMs = 7000;
    static constexpr uint32 FastPeriodMs = 4000;
    static constexpr uint32 FastPhaseMs = 45000;
    // Hold the old zone briefly after an eruption so its damage has landed before anyone steps.
    static constexpr uint32 StepDelayMs = 250;
    static constexpr float PlatformTolerance = 3.0f;
    // During a live fight the bots poll this several times a second, so a gap this long means combat
    // stopped and the clock has to be re-anchored.
    static constexpr uint32 StaleStateMs = 10000;

    struct PhaseState
    {
        ObjectGuid bossGuid;
        bool phaseKnown = false;
        bool fastDance = false;
        bool synced = false;
        uint32 phaseStartMs = 0;
        uint32 lastSeenMs = 0;
    };

    // One clock per Heigan, shared by every bot and by every trigger/action/multiplier holding a
    // helper. The eruption schedule is raid-wide, so a bot that battle-rezzed or arrived after the
    // pull can pick up an anchor somebody else already established instead of dancing blind. Keeping
    // the clock outside the helpers also stops a bot's own actions from disagreeing about the phase.
    static PhaseState& PhaseStateFor(Unit* boss);

    uint32 FirstEruptionMs() const { return IsFastDance() ? FastFirstEruptionMs : SlowFirstEruptionMs; }
    uint32 PeriodMs() const { return IsFastDance() ? FastPeriodMs : SlowPeriodMs; }

    uint32 NextEruptionTick() const;

    void Reset();

    Unit* _unit = nullptr;
    ObjectGuid _unitGuid;
    PhaseState* _state = nullptr;
};

#endif
