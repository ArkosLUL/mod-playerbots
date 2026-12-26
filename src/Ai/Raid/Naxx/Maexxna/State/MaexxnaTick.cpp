/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MaexxnaState.h"

#include "Creature.h"
#include "MaexxnaCocoons.h"
#include "MaexxnaFight.h"
#include "MaexxnaSpray.h"
#include "MaexxnaStands.h"
#include "MaexxnaStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellAuras.h"
#include "Timer.h"

#include <algorithm>

namespace NaxxMaexxna
{
namespace
{
constexpr uint32 SPELL_WEB_SPRAY_10 = 29484;
constexpr uint32 SPELL_WEB_SPRAY_25 = 54125;
constexpr uint32 SAME_SPRAY_MS = 2000;

constexpr float FRENZY_HEALTH_PCT = 30.0f;
constexpr uint32 OPENER_MS = 5000;
constexpr float LOOKS_AT_RAID_DEGREES = 180.0f;

std::optional<uint32> SprayedForMs(Player* member)
{
    Aura const* spray = member->GetAura(SPELL_WEB_SPRAY_10);
    spray = spray ? spray : member->GetAura(SPELL_WEB_SPRAY_25);
    return spray ? std::optional<uint32>(std::max(0, spray->GetMaxDuration() - spray->GetDuration())) : std::nullopt;
}

void UpdateRound(MaexxnaEncounterState& state, Player* bot, uint32 now)
{
    for (Player* member : LivingRaiders(bot))
    {
        std::optional<uint32> const forMs = SprayedForMs(member);
        if (!forMs)
            continue;

        if (!state.sprays.Get() || getMSTimeDiff(state.sprayMs, now) > *forMs + SAME_SPRAY_MS)
        {
            state.sprayMs = now - *forMs;
            state.sprays = state.sprays.Get() + 1;
        }
        return;
    }
}
}

void TickMaexxna(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    FightView const& view = ViewOf(bot);
    if (!view.boss)
        return;

    MaexxnaEncounterState& state = maexxnaStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.fightStartMs)
        state.fightStartMs = now;
    state.refreshedMs = now;

    if (state.sharedTick != WorldTick())
    {
        state.sharedTick = WorldTick();
        Unit* victim = view.boss->GetVictim();
        state.holder = victim ? victim->GetGUID() : ObjectGuid::Empty;
        state.phase = view.boss->GetHealthPct() < FRENZY_HEALTH_PCT ? MaexxnaPhase::Frenzy : MaexxnaPhase::Calm;
        state.opened = state.opened || getMSTimeDiff(state.fightStartMs, now) >= OPENER_MS ||
                       (HoldingTank(bot) && !InArc(StanceOf(view.boss), RANGED_PLACE, LOOKS_AT_RAID_DEGREES));
        UpdateRound(state, bot, now);
        UpdateCrews(state, bot);
        CallHumanTank(bot);
    }

    NoteDuty(bot);
}
}
