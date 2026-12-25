/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HeiganBossHelper.h"

#include <mutex>
#include <unordered_map>

#include "HeiganSpellIds.h"
#include "ObjectAccessor.h"
#include "Timer.h"

bool HeiganBossHelper::UpdateBossAI()
{
    _unit = ObjectAccessor::GetUnit(*bot, _unitGuid);
    if (!bot->IsInCombat())
    {
        Reset();
        return false;
    }
    if (_unitGuid && (!_unit || !_unit->IsAlive()))
    {
        Reset();
    }
    if (!_unit)
    {
        _unit = AI_VALUE2(Unit*, "find target", "heigan the unclean");
        _unitGuid = _unit ? _unit->GetGUID() : ObjectGuid::Empty;
        if (!_unit)
        {
            return false;
        }
    }

    Creature* creature = _unit->ToCreature();
    if (!creature)
    {
        return false;
    }

    _state = &PhaseStateFor(_unit);

    uint32 now = getMSTime();
    bool fast = creature->GetReactState() == REACT_PASSIVE || _unit->HasAura(NaxxSpellIds::PlagueCloud);

    if (!_state->phaseKnown || getMSTimeDiff(_state->lastSeenMs, now) > StaleStateMs)
    {
        // Either the first look at this Heigan, or nobody has watched him for a while - the raid
        // wiped or reset, so the old clock says nothing about the phase running now.
        _state->phaseKnown = true;
        _state->fastDance = fast;
        _state->phaseStartMs = now;
        // Only a pull gives a trustworthy anchor. Bots that show up later inherit the clock from
        // whoever was here first, and dance blind if nobody was.
        _state->synced = !fast && _unit->GetHealthPct() > 99.0f;
    }
    else if (fast != _state->fastDance)
    {
        _state->fastDance = fast;
        _state->phaseStartMs = now;
        _state->synced = true;
    }
    _state->lastSeenMs = now;
    return true;
}

bool HeiganBossHelper::ShouldHoldLedge() const
{
    if (IsFastDance())
    {
        return false;
    }
    return !IsSynced() || MsUntilNextPhase() > LedgeDepartureMs;
}

uint32 HeiganBossHelper::SafeIndex() const
{
    uint32 tick = NextEruptionTick();
    uint32 m = tick % 6;
    return m <= 3 ? m : 6 - m;
}

uint32 HeiganBossHelper::MsUntilNextEruption() const
{
    if (!IsSynced())
    {
        return 0;
    }
    uint32 elapsed = getMSTime() - _state->phaseStartMs;
    uint32 first = FirstEruptionMs();
    if (elapsed < first)
    {
        return first - elapsed;
    }
    return PeriodMs() - ((elapsed - first) % PeriodMs());
}

uint32 HeiganBossHelper::MsUntilNextPhase() const
{
    if (!IsSynced())
    {
        return 0;
    }
    uint32 length = IsFastDance() ? FastPhaseMs : SlowPhaseMs;
    uint32 elapsed = getMSTime() - _state->phaseStartMs;
    return elapsed >= length ? 0 : length - elapsed;
}

HeiganBossHelper::PhaseState& HeiganBossHelper::PhaseStateFor(Unit* boss)
{
    // Instances update on parallel map threads, so the container lookup needs guarding. The state
    // itself is only ever touched by the map thread that owns the instance, and unordered_map
    // nodes keep their address across rehashes.
    static std::mutex mutex;
    static std::unordered_map<uint32, PhaseState> states;

    std::lock_guard<std::mutex> guard(mutex);
    PhaseState& state = states[boss->GetInstanceId()];
    if (state.bossGuid != boss->GetGUID())
    {
        state = PhaseState();
        state.bossGuid = boss->GetGUID();
    }
    return state;
}

uint32 HeiganBossHelper::NextEruptionTick() const
{
    if (!IsSynced())
    {
        return 0;
    }
    uint32 elapsed = getMSTime() - _state->phaseStartMs;
    uint32 base = FirstEruptionMs() + StepDelayMs;
    return elapsed < base ? 0 : 1 + (elapsed - base) / PeriodMs();
}

void HeiganBossHelper::Reset()
{
    _unit = nullptr;
    _unitGuid.Clear();
    _state = nullptr;
}
