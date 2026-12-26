/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakPhases.h"

#include <algorithm>

#include "AnubarakCommon.h"
#include "Creature.h"
#include "ObjectMgr.h"
#include "Opcodes.h"
#include "Player.h"
#include "RaidObs.h"
#include "Timer.h"
#include "WorldPacket.h"
#include "WorldSession.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
namespace
{
constexpr float ANUBARAK_BURST_HOLD_PCT = 50.0f;
constexpr float ANUBARAK_BURST_BEHIND_MARGIN_S = 5.0f;

constexpr uint32 ANUBARAK_SWARM_BURST_WAIT_MS = 15000;

uint32 NextWaveMs(AnubarakState const& state)
{
    uint32 const emerge = state.submergedMs + ANUBARAK_SUBMERGED_MS + ANUBARAK_WAVE_FIRST_EMERGE_MS;
    if (state.phaseValue == AnubarakPhase::Submerged)
        return emerge;

    bool const sinceSurface = state.waveSeen && static_cast<int32>(state.lastWaveMs - state.surfacedMs) >= 0;
    uint32 const first = state.submerges ? ANUBARAK_WAVE_FIRST_EMERGE_MS : ANUBARAK_WAVE_FIRST_PULL_MS;
    uint32 const next = sinceSurface ? state.lastWaveMs + ANUBARAK_WAVE_INTERVAL_MS : state.surfacedMs + first;
    if (state.phaseValue != AnubarakPhase::Surface)
        return next;

    uint32 const submerge = state.surfacedMs + SurfacedSpanMs(state);
    return static_cast<int32>(next - submerge) > 0 ? submerge + ANUBARAK_SUBMERGED_MS + ANUBARAK_WAVE_FIRST_EMERGE_MS
                                                   : next;
}

static bool SwarmBurstOpen(Player* bot, AnubarakState const& state, uint32 now)
{
    if (getMSTimeDiff(state.swarmMs, now) >= ANUBARAK_SWARM_BURST_WAIT_MS)
        return true;

    return std::none_of(state.swarmBurrowers.begin(), state.swarmBurrowers.end(),
                        [&](ObjectGuid const& guid)
                        {
                            Creature* burrower = ResolveCreature(bot, guid);
                            return burrower && burrower->IsAlive();
                        });
}

static bool BurstBehind(AnubarakState const& state, Creature* boss, uint32 now)
{
    float const elapsedS = static_cast<float>(getMSTimeDiff(state.surfacedMs, now)) / IN_MILLISECONDS;
    float const lost = state.surfacedHpPct - boss->GetHealthPct();
    if (elapsedS <= 0.0f || lost <= 0.0f)
        return true;

    float const toThirtyS = (boss->GetHealthPct() - ANUBARAK_SWARM_HEALTH_PCT) * elapsedS / lost;
    return toThirtyS > SurfacedLeftS(state, now) - ANUBARAK_BURST_BEHIND_MARGIN_S;
}
}

AnubarakPhase GetAnubarakPhase(PlayerbotAI* botAI) { return botAI ? PhaseOf(botAI->GetBot()) : AnubarakPhase::None; }

bool AnubarakSwarmHealing(PlayerbotAI* botAI) { return botAI && SwarmHealing(botAI->GetBot()); }

bool AnubarakLeechingSwarmActive(Player* bot) { return PhaseOf(bot) == AnubarakPhase::Swarm; }

bool SwarmHealing(Player* bot) { return AnubarakHeroic(bot) && AnubarakLeechingSwarmActive(bot); }

bool AnubarakBurstHeld(Player* bot)
{
    AnubarakState const* state = AnubarakHeroic(bot) ? StateOf(bot) : nullptr;
    Creature* boss = state ? GetAnubarak(bot) : nullptr;
    if (!boss)
        return false;

    uint32 const now = getMSTime();
    char const* verdict = "open";
    bool held = false;
    switch (state->phaseValue)
    {
        case AnubarakPhase::Swarm:
            held = !SwarmBurstOpen(bot, *state, now);
            verdict = held ? "wait" : "open";
            break;
        case AnubarakPhase::Surface:
            if (boss->GetHealthPct() <= ANUBARAK_BURST_HOLD_PCT)
            {
                held = !BurstBehind(*state, boss, now);
                verdict = held ? "hold" : "behind";
            }
            break;
        case AnubarakPhase::Submerged:
            held = boss->GetHealthPct() <= ANUBARAK_BURST_HOLD_PCT;
            verdict = held ? "hold" : "open";
            break;
        default:
            break;
    }

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "anub.burst", verdict);

    return held;
}

bool AnubarakLustOpen(Player* bot)
{
    AnubarakState const* state = StateOf(bot);
    return state && state->phaseValue == AnubarakPhase::Swarm &&
           (!AnubarakHeroic(bot) || SwarmBurstOpen(bot, *state, getMSTime()));
}

int32 AnubarakMsUntilWave(AnubarakState const& state, uint32 now)
{
    return static_cast<int32>(NextWaveMs(state) - now);
}

bool AnubarakWaveImminent(Player* bot)
{
    AnubarakState const* state = StateOf(bot);
    return state && state->phaseValue != AnubarakPhase::Submerged &&
           AnubarakMsUntilWave(*state, getMSTime()) <= static_cast<int32>(ANUBARAK_WAVE_READY_MS);
}

bool AnubarakChamberTriggerDue(Player* bot)
{
    if (!bot->IsAlive() || bot->IsInFlight() || !InToCInstance(bot) || AnubarakEngaged(bot))
        return false;

    Creature* boss = GetAnubarak(bot);
    if (!boss || boss->IsInCombat() || Selectable(boss) || !boss->HasAura(SPELL_SUBMERGE_ANUB))
        return false;

    AreaTrigger const* chamber = sObjectMgr->GetAreaTrigger(ANUBARAK_CHAMBER_TRIGGER);
    return chamber && bot->IsInAreaTriggerRadius(chamber);
}

bool SendAnubarakChamberTrigger(Player* bot)
{
    if (!AnubarakChamberTriggerDue(bot) || !ClaimAnubarakChamberTrigger(bot))
        return false;

    WorldPacket packet(CMSG_AREATRIGGER);
    packet << uint32(ANUBARAK_CHAMBER_TRIGGER);
    bot->GetSession()->HandleAreaTriggerOpcode(packet);
    RaidObs::NoteDerived(bot, "anub.intro", "sent");
    return true;
}
}
