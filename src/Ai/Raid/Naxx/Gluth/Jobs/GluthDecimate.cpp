/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GluthDecimate.h"
#include "EncounterHelpers.h"
#include "GluthState.h"
#include "GluthTanks.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidPredictiveHealing.h"
#include "Timer.h"
#include <array>

namespace NaxxGluth
{
namespace
{
constexpr uint32 DECIMATE_EVERY_MS = 110000;
constexpr uint32 DECIMATE_EVERY_25_MS = 90000;
constexpr uint32 DECIMATE_LATE_MS = 5000;

constexpr uint32 HE_MOVES_MS = 3000;
constexpr uint32 CUT_FROM_MS = 2000;
constexpr uint32 TANK_IN_DANGER_MS = 10000;
constexpr uint32 NO_HEALTHSTONE_MS = 15000;
constexpr float TANK_SAFE_PCT = 60.0f;
constexpr float KEEP_BUTTONS_PCT = 35.0f;
constexpr uint32 HOLD_BURST_MS = 15000;

constexpr uint32 SPELL_LAST_STAND = 12975;
constexpr uint32 SPELL_SURVIVAL_INSTINCTS = 61336;
constexpr uint32 SPELL_VAMPIRIC_BLOOD = 55233;
constexpr uint32 SPELL_LAY_ON_HANDS = 48788;
constexpr uint32 SPELL_FRENZIED_REGENERATION = 22842;
constexpr std::array<uint32, 5> HEALTH_BUTTONS = {SPELL_LAST_STAND, SPELL_SURVIVAL_INSTINCTS, SPELL_VAMPIRIC_BLOOD,
                                                  SPELL_LAY_ON_HANDS, SPELL_FRENZIED_REGENERATION};

constexpr uint32 SPELL_SHIELD_WALL = 871;
constexpr uint32 SPELL_ICEBOUND_FORTITUDE = 48792;
constexpr uint32 SPELL_DIVINE_PROTECTION = 498;
constexpr uint32 SPELL_BARKSKIN = 22812;
constexpr std::array<uint32, 4> CUT_BUTTONS = {SPELL_SHIELD_WALL, SPELL_ICEBOUND_FORTITUDE, SPELL_DIVINE_PROTECTION,
                                               SPELL_BARKSKIN};

constexpr uint32 SPELL_WEAKENED_SOUL = 6788;

template <std::size_t Count>
uint32 FirstReady(Player* bot, std::array<uint32, Count> const& buttons)
{
    for (uint32 const button : buttons)
        if (bot->HasSpell(button) && AiOf(bot)->CanCastSpell(button, bot))
            return button;

    return 0;
}

template <std::size_t Count>
bool RunsOne(Player* bot, std::array<uint32, Count> const& buttons)
{
    for (uint32 const button : buttons)
        if (bot->HasAura(button))
            return true;

    return false;
}
}

uint32 DecimateButton(Player* bot)
{
    if (!Fighting(bot) || HolderTank(bot) != bot || !DecimatedWithin(bot, 0, TANK_IN_DANGER_MS))
        return 0;

    if (bot->GetHealthPct() < TANK_SAFE_PCT && !RunsOne(bot, HEALTH_BUTTONS))
        if (uint32 const button = FirstReady(bot, HEALTH_BUTTONS))
            return button;

    bool const beforeHeMoves = DecimatedWithin(bot, CUT_FROM_MS, TANK_IN_DANGER_MS);
    return beforeHeMoves && !RunsOne(bot, CUT_BUTTONS) ? FirstReady(bot, CUT_BUTTONS) : 0;
}

bool PressDecimateButton(Player* bot)
{
    uint32 const button = DecimateButton(bot);
    return button && AiOf(bot)->CastSpell(button, bot);
}

bool SavesButtons(Player* bot) { return IsBossTank(bot) && bot->GetHealthPct() > KEEP_BUTTONS_PCT; }

Player* DecimatedTank(Player* bot)
{
    Player* tank = PlayerbotAI::IsHeal(bot) && DecimatedWithin(bot, 0, TANK_IN_DANGER_MS) ? HolderTank(bot) : nullptr;
    return tank && tank->GetHealthPct() < TANK_SAFE_PCT && PredictiveHealing::InHealReach(bot, tank) ? tank : nullptr;
}

bool HealDecimatedTank(Player* bot)
{
    Player* tank = DecimatedTank(bot);
    return tank && CastRaidThroughputHeal(AiOf(bot), tank);
}

Player* TankToShield(Player* bot)
{
    Player* tank = bot->getClass() == CLASS_PRIEST && DecimatedWithin(bot, 0, HE_MOVES_MS) ? HolderTank(bot) : nullptr;
    return tank && !tank->HasAura(SPELL_WEAKENED_SOUL) && PredictiveHealing::InHealReach(bot, tank) ? tank : nullptr;
}

bool LeavesHealthstone(Player* bot) { return Fighting(bot) && DecimatedWithin(bot, 0, NO_HEALTHSTONE_MS); }

bool VetoBurst(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    return Fighting(bot) && GluthStateOf(bot).burstHeld.Get() && EncounterHelpers::IsDpsCooldownAction(bot, action);
}

void UpdateDecimate(GluthEncounterState& state, Player* bot)
{
    uint32 const now = getMSTime();
    uint32 const fightMs = getMSTimeDiff(state.fightStartMs, now);
    uint32 const every =
        bot->GetMap()->GetDifficulty() == RAID_DIFFICULTY_25MAN_NORMAL ? DECIMATE_EVERY_25_MS : DECIMATE_EVERY_MS;
    if (!state.decimateDueMs || fightMs > state.decimateDueMs + DECIMATE_LATE_MS)
        state.decimateDueMs += every;

    bool const decimates = Decimating(bot);
    if (decimates && state.phase.Get() != Phase::Decimate)
    {
        state.decimatedMs = now;
        state.decimateDueMs = fightMs + every;
    }
    state.phase = decimates ? Phase::Decimate : Phase::Fight;
    state.burstHeld = !AlmostDown(bot) && MsToDecimate(bot) <= HOLD_BURST_MS;
}
}
