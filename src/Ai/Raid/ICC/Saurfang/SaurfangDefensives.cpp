/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangDefensives.h"

#include <algorithm>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidTankDefensive.h"
#include "SaurfangState.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccSaurfang
{
namespace
{
constexpr uint32 MARK_HIT_WINDOW_MS = 4000;
constexpr float SWINGS_PER_SECOND = 1.0f;
constexpr float FRENZY_SWING_FACTOR = 1.3f;
}

void UpdatePower(DbsState& state, Creature* boss)
{
    uint32 const power = boss->GetPower(POWER_ENERGY);
    if (power + DBS_BLOOD_POWER_RESET_DROP <= state.powerLast)
        ++state.powerCycle;

    state.powerLast = power;
}

uint32 GetDbsTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    DbsState* state = LiveState(botAI);
    Creature* boss = state ? GetDbsBoss(botAI) : nullptr;
    Player* bot = botAI->GetBot();
    if (!boss || !bot->IsAlive() || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return 0;

    bool window = bot->GetHealthPct() < DBS_TANK_DEFENSIVE_PCT;
    if (boss->GetVictim() == bot || bot->HasAura(SPELL_DBS_MARK))
    {
        auto const spent = state->defensiveCycle.find(bot->GetGUID());
        bool const fresh = spent == state->defensiveCycle.end() || spent->second != state->powerCycle;
        window = window || boss->HasAura(SPELL_DBS_FRENZY) ||
                 (fresh && boss->GetPower(POWER_ENERGY) >= BloodPowerPeakFor(bot));
    }

    if (!window)
    {
        if (noteKind)
            Note(bot, noteKind, "idle");

        return 0;
    }

    return NextTankDefensive(botAI, bot, noteKind, true);
}

bool IsDbsTankDefensiveHeld(PlayerbotAI* botAI)
{
    return IsDbsLive(botAI) && botAI->GetBot()->GetHealthPct() >= DBS_TANK_LAST_RESORT_PCT;
}

void LatchDbsTankDefensive(PlayerbotAI* botAI)
{
    DbsState* state = LiveState(botAI);
    if (state)
        state->defensiveCycle[botAI->GetBot()->GetGUID()] = state->powerCycle;
}

bool GetDbsMarkHit(PlayerbotAI* botAI, RaidPredictedHit& hit)
{
    Player* bot = botAI->GetBot();
    Creature* boss = LiveState(botAI) ? GetDbsBoss(botAI) : nullptr;
    if (!boss || !bot->IsAlive() || !IsDutyBot(bot) || IsTankPlayer(bot) || !bot->HasAura(SPELL_DBS_MARK))
        return false;

    uint32 const power = boss->GetPower(POWER_ENERGY);
    bool const frenzy = boss->HasAura(SPELL_DBS_FRENZY);
    SpellInfo const* splash =
        power >= DBS_BLOOD_POWER_PEAK || frenzy
            ? sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_DBS_MARK_SPLASH, boss))
            : nullptr;
    if (!splash)
        return false;

    SpellEffectInfo const& effect = splash->Effects[EFFECT_0];
    float const perSwing = static_cast<float>(std::max(effect.BasePoints + (effect.DieSides + 1) / 2, 0)) *
                           static_cast<float>(100 + power) / 100.0f;
    float const swings = SWINGS_PER_SECOND * (frenzy ? FRENZY_SWING_FACTOR : 1.0f) *
                         static_cast<float>(MARK_HIT_WINDOW_MS) / 1000.0f;

    hit = RaidPredictedHit();
    hit.startMs = getMSTime();
    hit.durationMs = MARK_HIT_WINDOW_MS;
    hit.damage = static_cast<uint32>(perSwing * swings);
    hit.school = SPELL_SCHOOL_MASK_NORMAL;
    return true;
}
}
