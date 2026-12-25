/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubrekhanBossHelper.h"

#include <algorithm>
#include <mutex>
#include <unordered_map>
#include <vector>

#include "AnubrekhanSpellIds.h"
#include "NaxxSpellIds.h"
#include "ObjectAccessor.h"
#include "ObjectGuid.h"
#include "Timer.h"

bool AnubrekhanBossHelper::UpdateBossAI()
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
        _unit = AI_VALUE2(Unit*, "find target", "anub'rekhan");
        _unitGuid = _unit ? _unit->GetGUID() : ObjectGuid::Empty;
        if (!_unit)
        {
            return false;
        }
    }

    _state = &EncounterStateFor(_unit);
    uint32 now = getMSTime();
    if (!_state->clockKnown || getMSTimeDiff(_state->lastSeenMs, now) > StaleStateMs)
    {
        // Either the first look at this Anub'Rekhan, or nobody has watched him for a while - the
        // raid wiped or reset, so the old anchor says nothing about the pull running now.
        _state->clockKnown = true;
        // The swarm anchor belongs to the attempt that set it, so it goes with the clock.
        _state->swarmSeen = false;
        _state->swarmActive = false;
        _state->lastSwarmStartMs = 0;
    }
    _state->lastSeenMs = now;

    // The core rolls the first swarm anywhere in 70-120s after the pull (boss_anubrekhan.cpp,
    // JustEngagedWith), so it cannot be predicted - but every later one is exactly 90s after the
    // last, and the aura gives a clean edge to anchor on.
    bool swarmActive = IsLocustSwarmActive();
    if (swarmActive && !_state->swarmActive)
    {
        _state->lastSwarmStartMs = now;
        _state->swarmSeen = true;
    }
    _state->swarmActive = swarmActive;
    return true;
}

bool AnubrekhanBossHelper::IsLocustSwarmActive() const
{
    if (!_unit)
    {
        return false;
    }
    return NaxxSpellIds::HasAnyAura(_unit, {NaxxSpellIds::LocustSwarm10, NaxxSpellIds::LocustSwarm25}) ||
           botAI->HasAura("locust swarm", _unit);
}

uint32 AnubrekhanBossHelper::MsUntilNextSwarm() const
{
    if (!_state || !_state->swarmSeen)
    {
        return 0;
    }
    return SwarmPeriodMs - (getMSTimeDiff(_state->lastSwarmStartMs, getMSTime()) % SwarmPeriodMs);
}

bool AnubrekhanBossHelper::IsSwarmImminent() const
{
    return _state && _state->swarmSeen && !IsLocustSwarmActive() && MsUntilNextSwarm() <= SwarmWarningMs;
}

AnubrekhanBossHelper::SlotState& AnubrekhanBossHelper::SlotStateFor(ObjectGuid guid)
{
    static std::mutex mutex;
    static std::unordered_map<ObjectGuid, SlotState> states;

    std::lock_guard<std::mutex> guard(mutex);
    return states[guid];
}

AnubrekhanBossHelper::EncounterState& AnubrekhanBossHelper::EncounterStateFor(Unit* boss)
{
    // Instances update on parallel map threads, so the container lookup needs guarding. The state
    // itself is only ever touched by the map thread that owns the instance, and unordered_map
    // nodes keep their address across rehashes.
    static std::mutex mutex;
    static std::unordered_map<uint32, EncounterState> states;

    std::lock_guard<std::mutex> guard(mutex);
    EncounterState& state = states[boss->GetInstanceId()];
    if (state.bossGuid != boss->GetGUID())
    {
        state = EncounterState();
        state.bossGuid = boss->GetGUID();
    }
    return state;
}

std::vector<Unit*> AnubrekhanBossHelper::GetLivingAttackersByEntry(uint32 entry)
{
    std::vector<Unit*> result;
    GuidVector attackers = AI_VALUE(GuidVector, "attackers");
    for (ObjectGuid const& guid : attackers)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
        {
            continue;
        }
        Creature* creature = unit->ToCreature();
        if (creature && creature->GetEntry() == entry)
        {
            result.push_back(unit);
        }
    }
    std::sort(result.begin(), result.end(), [](Unit* left, Unit* right)
              { return left->GetGUID() < right->GetGUID(); });
    return result;
}

void AnubrekhanBossHelper::Reset()
{
    // The spread angle and the last destination are latched for a whole attempt, so they have to
    // die with it - kept across a wipe, they point at wherever the boss stood on the last pull.
    if (_unit || _state)
    {
        SlotStateFor(bot->GetGUID()) = SlotState();
    }

    _unit = nullptr;
    _unitGuid.Clear();
    _state = nullptr;
}
