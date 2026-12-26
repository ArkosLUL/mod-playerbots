/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "GothikFight.h"
#include "GothikStands.h"
#include "GothikState.h"
#include "GothikStateWrite.h"
#include "GothikSupport.h"
#include "GothikTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"
#include <algorithm>

namespace NaxxGothik
{
namespace
{
constexpr uint32 GATHER_MS = 115000;
constexpr uint32 GATHER_END_MS = 125000;
constexpr uint32 PILE_LEAST_MS = 8000;
constexpr std::ptrdiff_t PILE_ADDS = 3;
constexpr std::ptrdiff_t ADDS_BEFORE_HIM = 3;
constexpr float TELEPORT_YARDS = 20.0f;

void UpdateGate(GothikState& state, Player* bot, uint32 now)
{
    FightView const& view = ViewOf(bot);
    if (view.gateOpen && !state.gateOpen)
        state.gateOpenMs = now;
    state.gateOpen = view.gateOpen;

    uint32 const fightMs = getMSTimeDiff(state.fightStartMs, now);
    auto const spectral = std::count_if(view.adds.begin(), view.adds.end(),
                                        [](Creature* add) { return RowOf(add).spectral && IsFightingAdd(add); });
    bool const gathers = !view.gateOpen && fightMs >= GATHER_MS && fightMs < GATHER_END_MS;
    bool const holds =
        view.gateOpen && (getMSTimeDiff(state.gateOpenMs, now) < PILE_LEAST_MS || spectral > PILE_ADDS);
    state.pile = !view.down && (gathers || holds);
}

void UpdateLanding(GothikState& state, Player* bot, uint32 now)
{
    FightView const& view = ViewOf(bot);
    Point const at = At(view.boss);
    if (view.down && (!state.landings.Get() || Distance(state.bossAt, at) > TELEPORT_YARDS))
    {
        state.landings = state.landings.Get() + 1;
        state.landedMs = now;
        state.deadSide = OnDeadSide(view.boss);
    }
    state.bossAt = at;
}

void UpdateFight(GothikState& state, Player* bot, uint32 now)
{
    FightView const& view = ViewOf(bot);
    Unit* victim = view.boss->GetVictim();
    state.phase = view.down ? Phase::Down : Phase::Waves;
    state.holder = victim ? victim->GetGUID() : ObjectGuid::Empty;

    UpdateGate(state, bot, now);
    UpdateLanding(state, bot, now);
    if (view.down && view.gateOpen)
        UpdateGatePlace(state, bot);
    state.addsFirst = view.down && std::count_if(view.adds.begin(), view.adds.end(), &IsFightingAdd) > ADDS_BEFORE_HIM;
    UpdateKicker(state, bot, now);
}
}

void TickGothik(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    if (!Fighting(bot))
        return;

    GothikState& state = gothikStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.fightStartMs)
        state.fightStartMs = now;

    state.refreshedMs = now;
    if (state.sharedTick != WorldTick())
    {
        state.sharedTick = WorldTick();
        UpdateFight(state, bot, now);
    }

    UpdatePick(state, bot);
    LetGo(bot);
    NoteDuty(bot);
}
}
