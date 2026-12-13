/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutTanks.h"

#include <algorithm>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "FestergutDefensives.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccFestergut
{
namespace
{
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;
constexpr float TAUNT_RANGE = 30.0f;
constexpr uint32 SPELL_FORBEARANCE = 25771;
constexpr uint32 SPELL_AVENGING_WRATH_MARKER = 61987;

using IcecrownHelpers::TauntName;
using IcecrownHelpers::TauntSpellId;
using IcecrownHelpers::TauntUsable;

bool OnTankSpot(FgState const* state, Player* member)
{
    if (!state)
        return true;

    auto const held = state->slot.find(member->GetGUID());
    return held != state->slot.end() && held->second >= FG_STAND_TANK;
}

Player* SwapTaunter(FgState const* state, Player* bot, Creature* boss)
{
    Unit* victim = boss->GetVictim();
    if (!victim || boss->HasAuraType(SPELL_AURA_MOD_TAUNT))
        return nullptr;

    uint32 const bloat = BloatId(boss);
    Player* holder = victim->ToPlayer();
    if (holder && IsTankPlayer(holder) && Stacks(holder, bloat) < FG_SWAP_STACKS)
        return nullptr;

    Player* pick = nullptr;
    std::tuple<bool, uint32, ObjectGuid> pickRank;
    for (Player* member : MembersOnMap(bot))
    {
        if (member == victim || !IsDutyBot(member) || !IsTankPlayer(member) ||
            member->GetExactDist2d(boss) > TAUNT_RANGE || !TauntUsable(member))
            continue;

        uint32 const stacks = Stacks(member, bloat);
        if (stacks > FG_TAUNTER_MAX_STACKS)
            continue;

        auto const rank = std::make_tuple(!OnTankSpot(state, member), stacks, member->GetGUID());
        if (!pick || rank < pickRank)
        {
            pick = member;
            pickRank = rank;
        }
    }

    return pick;
}

Player* HumanTaunter(Player* sender, Unit* holder, Creature* boss)
{
    uint32 const bloat = BloatId(boss);
    for (Player* member : MembersOnMap(sender))
    {
        uint32 const taunt = IsDutyBot(member) ? 0 : TauntSpellId(member);
        if (taunt && member != holder && IsTankPlayer(member) && Stacks(member, bloat) <= FG_TAUNTER_MAX_STACKS &&
            member->HasSpell(taunt) && !member->GetSpellHistory()->HasCooldown(taunt))
            return member;
    }

    return nullptr;
}

Player* TakingTank(FgState const* state, Player* bot, Creature* boss)
{
    Unit::AuraEffectList const& taunts = boss->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT);
    Unit* taker = taunts.empty() ? SwapTaunter(state, bot, boss) : taunts.back()->GetCaster();
    if (!taker)
        taker = boss->GetVictim();

    Player* tank = taker ? taker->ToPlayer() : nullptr;
    return tank && tank != bot && tank->IsAlive() && IsTankPlayer(tank) && tank->IsInSameRaidWith(bot) ? tank
                                                                                                         : nullptr;
}

bool NobodyTakesHim(FgState const* state, Player* bot, Creature* boss)
{
    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    return holder && IsTankPlayer(holder) && Stacks(holder, BloatId(boss)) >= FG_SWAP_STACKS &&
           !boss->HasAuraType(SPELL_AURA_MOD_TAUNT) && !SwapTaunter(state, bot, boss);
}

float BrakeShare(Player* bot, Creature* boss, bool braked)
{
    if (IsTankPlayer(bot))
        return braked ? FG_BRAKE_RELEASE : FG_BRAKE_CAP;

    float const cap = boss->IsWithinMeleeRange(bot) ? FG_DPS_BRAKE_MELEE : FG_DPS_BRAKE_RANGED;
    return braked ? cap - FG_DPS_BRAKE_SLACK : cap;
}
}

void UpdateBrake(Player* bot, Creature* boss, FgState& state)
{
    bool hold = false;
    Unit* holder = boss->GetVictim();
    if (IsDutyBot(bot) && !PlayerbotAI::IsHeal(bot) && holder && holder != bot)
    {
        float const top = boss->GetThreatMgr().GetThreat(holder);
        float const own = boss->GetThreatMgr().GetThreat(bot);
        float const share = BrakeShare(bot, boss, state.brake.count(bot->GetGUID()) != 0);
        hold = top > 0.0f && own > 0.0f && own >= share * top;
    }

    if (hold)
        state.brake.insert(bot->GetGUID());
    else
        state.brake.erase(bot->GetGUID());
}

void CallHumanTank(FgState& state, Player* sender, Creature* boss, uint32 now)
{
    if (state.humanCallRan && getMSTimeDiff(state.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    state.humanCallRan = true;
    state.humanCallMs = now;

    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    if (!holder || !holder->IsAlive() || !IsTankPlayer(holder))
        return;

    if (IsDutyBot(holder))
    {
        Player* human = NobodyTakesHim(&state, sender, boss) ? HumanTaunter(sender, holder, boss) : nullptr;
        if (human)
            CallHumanTankDefensive(sender, human, TauntSpellId(human), 0, "Gastric Bloat is at 9 on your partner",
                                   "fg.humancall");

        return;
    }

    if (holder->getClass() == CLASS_PALADIN && holder->HasSpell(SPELL_FG_DIVINE_SHIELD) &&
        !holder->GetSpellHistory()->HasCooldown(SPELL_FG_DIVINE_SHIELD) && !holder->HasAura(SPELL_FORBEARANCE) &&
        !holder->HasAura(SPELL_AVENGING_WRATH_MARKER) && NobodyTakesHim(&state, sender, boss) &&
        CallHumanTankDefensive(sender, holder, SPELL_FG_DIVINE_SHIELD, 0,
                               "Gastric Bloat is at 9 and nobody can take him: bubble, then cancel it", "fg.humancall"))
        return;

    uint32 const stacks = BlightStacks(boss);
    bool const minor = stacks >= FG_BLIGHT_MINOR && stacks < FG_BLIGHT_MAJOR &&
                       state.humanMinorCall != state.blightCycle + 1;
    bool const major = stacks >= FG_BLIGHT_MAJOR;
    bool const low = holder->GetHealthPct() < FG_TANK_DEFENSIVE_PCT;
    if ((!minor && !major && !low) || KeepsLastButton(holder, stacks))
        return;

    uint32 const spellId = ReadyTankDefensiveSpell(holder, true, 0, 0);
    char const* why = low ? "you are low" : "Inhaled Blight is stacking";
    if (CallHumanTankDefensive(sender, holder, spellId, 0, why, "fg.humancall") && minor)
        state.humanMinorCall = state.blightCycle + 1;
}

bool IsFgSwapTaunter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetFgBoss(botAI);
    if (!boss || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return false;

    bool const elected = SwapTaunter(LiveState(botAI), bot, boss) == bot;
    NoteDerived(bot, "fg.swap", elected ? "1" : "0");
    return elected;
}

bool IsFgRedirecter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return (bot->getClass() == CLASS_HUNTER || bot->getClass() == CLASS_ROGUE) && IsDutyBot(bot) && IsFgFight(botAI);
}

Player* GetFgRedirectTank(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = IsFgRedirecter(botAI) ? GetFgBoss(botAI) : nullptr;
    Player* tank = boss ? TakingTank(LiveState(botAI), bot, boss) : nullptr;
    if (tank && bot->getClass() == CLASS_ROGUE && !bot->IsWithinDistInMap(tank, FG_TRICKS_RANGE))
        return nullptr;

    return tank;
}

bool IsFgRedirectDue(PlayerbotAI* botAI)
{
    Player* tank = GetFgRedirectTank(botAI);
    char const* spell = botAI->GetBot()->getClass() == CLASS_ROGUE ? "tricks of the trade" : "misdirection";
    return tank && botAI->CanCastSpell(spell, tank);
}

bool IsFgBraked(PlayerbotAI* botAI)
{
    FgState const* state = LiveState(botAI);
    if (!state)
        return false;

    Player* bot = botAI->GetBot();
    return state->brake.count(bot->GetGUID()) || (!state->petsFree.Get() && IsDutyBot(bot) && IsHealer(bot));
}

bool IsFgHealHeld(PlayerbotAI* botAI)
{
    FgState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* boss = state && !state->petsFree.Get() && IsDutyBot(bot) && IsHealer(bot) ? GetFgBoss(botAI) : nullptr;
    return boss && InFgReach(boss, bot, bot->GetPosition());
}

bool IsFgBloatClear(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetFgBoss(botAI);
    if (!boss || !IsDutyBot(bot) || !IsTankPlayer(bot) || bot->getClass() != CLASS_PALADIN)
        return false;

    bool clear = false;
    Aura const* bloat = boss->GetVictim() == bot ? bot->GetAura(BloatId(boss)) : nullptr;
    if (bloat && NobodyTakesHim(LiveState(botAI), bot, boss))
    {
        std::vector<Player*> const members = MembersOnMap(bot);
        bool const partner = std::any_of(members.begin(), members.end(), [bot](Player* member)
                                         { return member != bot && IsTankPlayer(member); });
        int32 const since = std::max(bloat->GetMaxDuration() - bloat->GetDuration(), 0);
        clear = (!partner || static_cast<uint32>(since) >= FG_BLOAT_CLEAR_GRACE_MS) &&
                botAI->CanCastSpell(SPELL_FG_DIVINE_SHIELD, bot);
    }

    NoteDerived(bot, "fg.bloatclear", clear ? "1" : "0");
    return clear;
}

char const* GetFgTankStance(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsDutyBot(bot) || !IsTankPlayer(bot) || !GetFgBoss(botAI))
        return nullptr;

    ShapeshiftForm const form = bot->GetShapeshiftForm();
    if (bot->getClass() == CLASS_WARRIOR)
        return form != FORM_DEFENSIVESTANCE && botAI->CanCastSpell("defensive stance", bot) ? "defensive stance"
                                                                                             : nullptr;

    if (bot->getClass() != CLASS_DRUID || form == FORM_BEAR || form == FORM_DIREBEAR)
        return nullptr;

    for (char const* spell : {"dire bear form", "bear form"})
        if (botAI->CanCastSpell(spell, bot))
            return spell;

    return nullptr;
}
}
