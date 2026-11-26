/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangTanks.h"

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "SaurfangState.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccSaurfang
{
namespace
{
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;
constexpr float TAUNT_RANGE = 30.0f;
constexpr uint32 SCENT_FROM_MS = 9000;
constexpr uint32 SCENT_UNTIL_MS = 21500;
constexpr int32 TAUNT_SPARE_SLACK_MS = 500;

bool IsHeroic(Player* bot)
{
    Difficulty const difficulty = GetRaidMapDifficulty(bot);
    return difficulty == RAID_DIFFICULTY_10MAN_HEROIC || difficulty == RAID_DIFFICULTY_25MAN_HEROIC;
}

bool HasRune(Unit* unit) { return unit->HasAura(SPELL_DBS_RUNE_OF_BLOOD); }

bool Scented(Player* bot, DbsState const& state, uint32 now)
{
    if (!state.waveSeen || !IsHeroic(bot))
        return false;

    uint32 const age = getMSTimeDiff(state.waveMs, now);
    return age >= SCENT_FROM_MS && age <= SCENT_UNTIL_MS;
}

char const* TauntName(Player* bot)
{
    switch (bot->getClass())
    {
        case CLASS_PALADIN:
            return "hand of reckoning";
        case CLASS_DEATH_KNIGHT:
            return "dark command";
        case CLASS_DRUID:
            return "growl";
        case CLASS_WARRIOR:
            return "taunt";
        default:
            return nullptr;
    }
}

bool TauntUsable(Player* member)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    char const* taunt = memberAI ? TauntName(member) : nullptr;
    uint32 const spellId = taunt ? memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", taunt)->Get() : 0;
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && !member->HasSpellCooldown(spellId) &&
           info->CheckShapeshift(member->GetShapeshiftForm()) == SPELL_CAST_OK;
}

Player* SwapTaunter(Player* bot, Creature* boss)
{
    Unit* victim = boss->GetVictim();
    if (!victim || boss->HasAuraType(SPELL_AURA_MOD_TAUNT))
        return nullptr;

    Player* holder = victim->ToPlayer();
    bool const tankHolds = holder && IsTankPlayer(holder);
    if (tankHolds && !HasRune(holder))
        return nullptr;

    Player* free = nullptr;
    Player* runed = nullptr;
    for (Player* member : MembersOnMap(bot))
    {
        if (member == victim || !IsDutyBot(member) || !IsTankPlayer(member) ||
            member->GetExactDist2d(boss) > TAUNT_RANGE || !TauntUsable(member))
            continue;

        Player*& pick = HasRune(member) ? runed : free;
        if (!pick || member->GetGUID() < pick->GetGUID())
            pick = member;
    }

    if (free)
        return free;

    return tankHolds ? nullptr : runed;
}

bool TauntSpareForBeast(PlayerbotAI* botAI, Creature* boss)
{
    Player* bot = botAI->GetBot();
    if (Aura* rune = bot->GetAura(SPELL_DBS_RUNE_OF_BLOOD))
    {
        char const* taunt = TauntName(bot);
        uint32 const spellId = taunt ? botAI->GetAiObjectContext()->GetValue<uint32>("spell id", taunt)->Get() : 0;
        if (spellId && rune->GetDuration() >= EncounterHelpers::SpellCooldownMs(bot, spellId) + TAUNT_SPARE_SLACK_MS)
            return true;
    }

    Unit* holder = boss->GetVictim();
    for (Player* member : MembersOnMap(bot))
    {
        if (member != bot && member != holder && IsDutyBot(member) && IsTankPlayer(member) && !HasRune(member) &&
            TauntUsable(member))
            return true;
    }

    return false;
}

uint32 TauntSpellId(Player* player)
{
    switch (player->getClass())
    {
        case CLASS_PALADIN:
            return SPELL_TAUNT_PALADIN;
        case CLASS_DEATH_KNIGHT:
            return SPELL_TAUNT_DK;
        case CLASS_DRUID:
            return SPELL_TAUNT_DRUID;
        case CLASS_WARRIOR:
            return SPELL_TAUNT_WARRIOR;
        default:
            return 0;
    }
}
}

bool RuneYields(Player* bot, Creature* boss)
{
    if (!IsDutyBot(bot) || !IsTankPlayer(bot) || !HasRune(bot))
        return false;

    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    return holder && holder != bot && IsTankPlayer(holder);
}

void CallHumanTank(DbsState& state, Player* sender, Creature* boss, uint32 now)
{
    if (state.humanCallRan && getMSTimeDiff(state.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    state.humanCallRan = true;
    state.humanCallMs = now;

    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    if (!holder || !holder->IsAlive())
        return;

    if (IsDutyBot(holder))
    {
        if (!IsTankPlayer(holder) || !HasRune(holder) || boss->HasAuraType(SPELL_AURA_MOD_TAUNT) ||
            SwapTaunter(sender, boss))
            return;

        for (Player* member : MembersOnMap(sender))
        {
            uint32 const taunt = IsDutyBot(member) ? 0 : TauntSpellId(member);
            if (taunt && member != holder && IsTankPlayer(member) && !HasRune(member) && member->HasSpell(taunt) &&
                !member->HasSpellCooldown(taunt))
            {
                CallHumanTankDefensive(sender, member, taunt, 0, "Rune of Blood is on your partner", "dbs.humancall");
                return;
            }
        }

        return;
    }

    if (!IsTankPlayer(holder))
        return;

    uint32 const power = boss->GetPower(POWER_ENERGY);
    bool const frenzy = boss->HasAura(SPELL_DBS_FRENZY);
    bool const peak = power >= BloodPowerPeakFor(holder) && state.humanPeakCall != state.powerCycle + 1;
    bool const unspentFrenzy = frenzy && !state.humanFrenzyCalled;
    bool const low = holder->GetHealthPct() < DBS_TANK_DEFENSIVE_PCT;
    if (!peak && !unspentFrenzy && !low)
        return;

    uint32 const spellId = ReadyTankDefensiveSpell(holder, true, 0, 0);
    char const* why = low ? "you are low" : (unspentFrenzy ? "Frenzy" : "Blood Power is high");
    if (!CallHumanTankDefensive(sender, holder, spellId, 0, why, "dbs.humancall"))
        return;

    if (peak)
        state.humanPeakCall = state.powerCycle + 1;

    if (unspentFrenzy)
        state.humanFrenzyCalled = true;
}

bool IsDbsSwapTaunter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetDbsBoss(botAI);
    if (!boss || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return false;

    bool const elected = SwapTaunter(bot, boss) == bot;
    Note(bot, "dbs.swap", elected ? "1" : "0");
    return elected;
}

bool IsDbsRuneYielding(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetDbsBoss(botAI);
    if (!boss || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return false;

    bool const yielding = RuneYields(bot, boss);
    Note(bot, "dbs.yield", yielding ? "1" : "0");
    return yielding;
}

Unit* GetDbsBeastToTaunt(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    DbsState const* state = LiveState(botAI);
    Creature* boss = state ? GetDbsBoss(botAI) : nullptr;
    if (!boss || !IsDutyBot(bot) || !IsTankPlayer(bot) || boss->GetVictim() == bot || !TauntUsable(bot))
        return nullptr;

    Creature* best = nullptr;
    float bestGap = 0.0f;
    for (Creature* beast : LiveBeasts(bot, *state))
    {
        Player* victim = LooseVictim(beast);
        if (!victim || beast->HasUnitState(UNIT_STATE_STUNNED) || beast->HasAuraType(SPELL_AURA_MOD_TAUNT) ||
            bot->GetExactDist2d(beast) > TAUNT_RANGE)
            continue;

        float const gap = beast->GetExactDist2d(victim);
        if (!best || gap < bestGap || (gap == bestGap && beast->GetGUID() < best->GetGUID()))
        {
            best = beast;
            bestGap = gap;
        }
    }

    if (best && !Scented(bot, *state, getMSTime()) && !TauntSpareForBeast(botAI, boss))
        return nullptr;

    return best;
}
}
