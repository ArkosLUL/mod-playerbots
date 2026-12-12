/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCSharedHelpers.h"
#include "SaurfangTanks.h"

#include <vector>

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
constexpr int32 TAUNT_SPARE_SLACK_MS = 500;

bool HasRune(Unit* unit) { return unit->HasAura(SPELL_DBS_RUNE_OF_BLOOD); }

char const* SecondTauntName(Player* bot)
{
    switch (bot->getClass())
    {
        case CLASS_PALADIN:
            return "righteous defense";
        case CLASS_DEATH_KNIGHT:
            return "death grip";
        case CLASS_WARRIOR:
            return "mocking blow";
        default:
            return nullptr;
    }
}

using IcecrownHelpers::TauntName;
using IcecrownHelpers::TauntUsable;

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

using IcecrownHelpers::TauntSpellId;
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
                !member->GetSpellHistory()->HasCooldown(taunt))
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
    NoteDerived(bot, "dbs.swap", elected ? "1" : "0");
    return elected;
}

bool IsDbsRuneYielding(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetDbsBoss(botAI);
    if (!boss || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return false;

    bool const yielding = RuneYields(bot, boss);
    NoteDerived(bot, "dbs.yield", yielding ? "1" : "0");
    return yielding;
}

bool GetDbsBeastTaunt(PlayerbotAI* botAI, DbsBeastTaunt& taunt)
{
    taunt = DbsBeastTaunt();
    Player* bot = botAI->GetBot();
    DbsState const* state = LiveState(botAI);
    Creature* boss = state ? GetDbsBoss(botAI) : nullptr;
    if (!boss || !IsDutyBot(bot) || !IsTankPlayer(bot) || boss->GetVictim() == bot)
        return false;

    std::vector<Creature*> loose;
    for (Creature* beast : LiveBeasts(bot, *state))
        if (LooseVictim(beast) && !beast->HasUnitState(UNIT_STATE_STUNNED) &&
            !beast->HasAuraType(SPELL_AURA_MOD_TAUNT))
            loose.push_back(beast);
    if (loose.empty())
        return false;

    bool const main = TauntUsable(bot) && TauntSpareForBeast(botAI, boss);
    char const* secondName = main ? nullptr : SecondTauntName(bot);
    uint32 const second = secondName ? botAI->GetAiObjectContext()->GetValue<uint32>("spell id", secondName)->Get() : 0;
    if (!main && !second)
        return false;

    EncounterHelpers::SpellReach const reach =
        second ? EncounterHelpers::GetSpellReach(bot, second) : EncounterHelpers::SpellReach();
    bool const onVictim = second && bot->getClass() == CLASS_PALADIN;
    float bestGap = 0.0f;
    for (Creature* beast : loose)
    {
        Player* victim = LooseVictim(beast);
        Unit* target = onVictim ? static_cast<Unit*>(victim) : beast;
        bool const reached = main ? bot->GetExactDist2d(beast) <= TAUNT_RANGE
                                  : (!onVictim || boss->GetVictim() != victim) &&
                                        EncounterHelpers::IsInSpellReach(bot, target, reach) &&
                                        botAI->CanCastSpell(second, target);
        if (!reached)
            continue;

        float const gap = beast->GetExactDist2d(victim);
        if (!taunt.beast || gap < bestGap || (gap == bestGap && beast->GetGUID() < taunt.beast->GetGUID()))
        {
            taunt.beast = beast;
            taunt.target = target;
            taunt.second = second;
            bestGap = gap;
        }
    }

    return taunt.beast != nullptr;
}
}
