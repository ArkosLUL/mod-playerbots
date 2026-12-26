/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HeiganSupport.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "HeiganClock.h"
#include "NaxxInterrupts.h"
#include "NaxxSpellIds.h"
#include "NaxxSupport.h"
#include "NaxxTanks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidSplash.h"
#include "RaidTankDefensive.h"
#include "SpellAuras.h"
#include "Timer.h"
#include <algorithm>

namespace NaxxHeigan
{
namespace
{
constexpr uint32 SPELL_DECREPIT_FEVER_10 = 29998;
constexpr uint32 SPELL_DECREPIT_FEVER_25 = 55011;

constexpr int32 FEVER_BUTTON_MS = 2000;
constexpr uint32 PULL_TAUNT_MS = 3000;
constexpr uint32 BURST_AFTER_HOLD_MS = 3000;
constexpr uint32 BURST_LATEST_MS = 15000;
constexpr uint32 BURST_NEEDS_MS = 15000;
}

Player* FeverPatient(Player* bot)
{
    return Fighting(bot) && HeiganStateOf(bot).fevered.Get()
               ? DiseasedFor(bot, {SPELL_DECREPIT_FEVER_10, SPELL_DECREPIT_FEVER_25})
               : nullptr;
}

void UpdateFever(HeiganEncounterState& state, Player* bot)
{
    std::vector<Player*> const raid = LivingRaiders(bot);
    bool const wasClean = !state.fevered.Get();
    state.fevered = std::count_if(
        raid.begin(), raid.end(), [](Player* member)
        { return NaxxSpellIds::HasAnyAura(member, {SPELL_DECREPIT_FEVER_10, SPELL_DECREPIT_FEVER_25}); });
    if (!wasClean || !state.fevered.Get())
        return;

    for (Player* member : raid)
        if (Player* patient = IsDutyBot(member) ? FeverPatient(member) : nullptr;
            patient && patient == BossTank(bot))
            CutCast(member);
}

uint32 TankButton(Player* bot, char const* note)
{
    if (!Fighting(bot) || bot != BossTank(bot) || HeldBy(ViewOf(bot).boss) != bot)
        return 0;

    Aura const* fever = NaxxSpellIds::GetAnyAura(bot, {SPELL_DECREPIT_FEVER_10, SPELL_DECREPIT_FEVER_25});
    bool const stays = fever && fever->GetMaxDuration() - fever->GetDuration() >= FEVER_BUTTON_MS;
    return stays ? NextPhysicalDefensive(AiOf(bot), bot, note, 0) : 0;
}

uint32 TauntDue(Player* bot)
{
    bool const loose = Fighting(bot) && bot == BossTank(bot) && !BeatOf(bot).Fast() && FightMs(bot) >= PULL_TAUNT_MS &&
                       HeldBy(ViewOf(bot).boss) != bot;
    return loose ? ReadyTaunt(bot, ViewOf(bot).boss) : 0;
}

bool TauntBack(Player* bot)
{
    uint32 const taunt = TauntDue(bot);
    return taunt && AiOf(bot)->CastSpell(taunt, ViewOf(bot).boss);
}

bool LeavesTaunts(Player* bot)
{
    Player* holder = Fighting(bot) && bot != BossTank(bot) ? HeldBy(ViewOf(bot).boss) : nullptr;
    return holder && PlayerbotAI::IsTank(holder);
}

bool HoldsRedirect(Player* bot)
{
    Beat const beat = BeatOf(bot);
    return Fighting(bot) && beat.Fast() && !LastErupted(beat);
}

void UpdateBurst(HeiganEncounterState& state, Player* bot, uint32 now)
{
    Beat const beat = BeatAt(state, now);
    bool const opened = (state.tankHeldMs && getMSTimeDiff(state.tankHeldMs, now) >= BURST_AFTER_HOLD_MS) ||
                        getMSTimeDiff(state.fightStartMs, now) >= BURST_LATEST_MS;
    bool const burns = ViewOf(bot).boss->GetHealthPct() <= EncounterHelpers::BOSS_BURN_HEALTH_PCT;
    auto const held = [&](uint32 leftMs) { return !opened || (leftMs < BURST_NEEDS_MS && !burns); };
    state.meleeBurstHeld = held(SlowLeftMs(beat));
    state.rangedBurstHeld = held(beat.Fast() ? 0 : LedgeLeaveInMs(beat));
}

bool VetoBurst(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    HeiganEncounterState const& state = HeiganStateOf(bot);
    bool const held = StandsOff(bot) ? state.rangedBurstHeld.Get() : state.meleeBurstHeld.Get();
    return held && Fighting(bot) && EncounterHelpers::IsDpsCooldownAction(bot, action);
}
}
