/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ZarithrianDefensives.h"

#include <algorithm>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSMinibossRows.h"
#include "RaidAntiFear.h"
#include "RaidTankDefensive.h"
#include "SpellAuraEffects.h"
#include "Timer.h"
#include "ZarithrianCommon.h"
#include "ZarithrianTanks.h"

using namespace RsMiniboss;

namespace RsZarithrian
{
namespace
{
constexpr uint32 SPELL_BERSERKER_RAGE = 18499;
constexpr uint32 SPELL_TREMOR_TOTEM = 8143;
constexpr uint32 SPELL_DIVINE_SHIELD = 642;
constexpr uint32 SPELL_FORBEARANCE = 25771;

constexpr uint32 FIRST_ROAR_MS = 14000;
constexpr uint32 ROAR_REPEAT_MS = 30000;
constexpr uint32 ROAR_LEAD_MS = 8000;
constexpr uint32 ROAR_OVER_MS = 6000;
constexpr float FEAR_WARD_RANGE = 33.0f;
constexpr float TREMOR_RANGE = 30.0f;

constexpr uint32 LATE_SWAP_MS = 1500;
constexpr uint32 SHIELD_STACKS = 4;
constexpr int32 SHIELD_TAUNT_LEFT_MS = 1500;

bool IsWarded(Player* player) { return player->HasAura(SPELL_FEAR_WARD) || player->HasAura(SPELL_BERSERKER_RAGE); }

char const* DefensiveNeed(ZarithrianState const& state, Player* tank, Creature* boss)
{
    if (boss->GetVictim() == tank)
    {
        if (state.roaring && !IsWarded(tank))
            return "the Roar will catch you";

        if (state.armor.Get() >= ZAR_SWAP_STACKS && getMSTimeDiff(state.wornMs, getMSTime()) >= LATE_SWAP_MS)
            return "your armor is down";
    }

    return tank->GetHealthPct() < RS_TANK_DEFENSIVE_PCT ? "you are low" : nullptr;
}

bool TauntedBy(Creature* boss, Player* tank)
{
    Unit::AuraEffectList const& taunts = boss->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT);
    return std::any_of(taunts.begin(), taunts.end(),
                       [tank](AuraEffect const* taunt)
                       {
                           return taunt->GetCasterGUID() == tank->GetGUID() &&
                                  taunt->GetBase()->GetDuration() >= SHIELD_TAUNT_LEFT_MS;
                       });
}

bool ShieldWanted(PlayerbotAI* botAI, Player*& tank, Creature*& boss)
{
    tank = botAI->GetBot();
    boss = tank->getClass() == CLASS_PALADIN && tank->IsAlive() && IsDutyTank(tank) ? GetZarithrian(botAI) : nullptr;
    ZarithrianState const* state = boss ? StateOf(tank) : nullptr;
    if (!state || !HoldsZarithrianAlone(*state, tank))
        return false;

    return tank->HasAura(SPELL_DIVINE_SHIELD) ||
           (boss->GetVictim() == tank && Stacks(tank, SPELL_ZAR_CLEAVE_ARMOR) >= SHIELD_STACKS &&
            !tank->HasAura(SPELL_FORBEARANCE) && SpellUsable(tank, "divine shield") &&
            (TauntedBy(boss, tank) || TauntUsable(tank)));
}
}

void TrackZarithrianRoar(ZarithrianState& state, Creature* boss, uint32 now)
{
    if (!state.nextRoarMs)
        state.nextRoarMs = now + FIRST_ROAR_MS;

    bool const roaring = Casting(boss, {SPELL_ZAR_ROAR});
    if (roaring && !state.roaring)
    {
        state.roarSeenMs = now;
        state.nextRoarMs = now + ROAR_REPEAT_MS;
    }

    state.roaring = roaring;
    bool const coming = roaring || static_cast<int32>(state.nextRoarMs - now) <= static_cast<int32>(ROAR_LEAD_MS);
    bool const over = state.roarSeenMs && getMSTimeDiff(state.roarSeenMs, now) < ROAR_OVER_MS;
    state.roar = coming ? ZAR_ROAR_COMING : over ? ZAR_ROAR_OVER : ZAR_ROAR_NONE;
}

void PickZarithrianFearKeepers(ZarithrianState& state, Player* bot, std::vector<Player*> const& members)
{
    Player* holder = state.roar.Get() == ZAR_ROAR_NONE ? nullptr : PlayerOf(bot, state.seat.tank);
    if (!holder)
    {
        state.warder = ObjectGuid::Empty;
        state.totem = ObjectGuid::Empty;
        return;
    }

    Player* warder = nullptr;
    Player* shaman = nullptr;
    for (Player* member : members)
    {
        if (!IsDutyBot(member))
            continue;

        if (!warder && member->getClass() == CLASS_PRIEST && !holder->HasAura(SPELL_FEAR_WARD) &&
            member->GetExactDist2d(holder) <= FEAR_WARD_RANGE && SpellUsable(member, "fear ward"))
            warder = member;

        if (!shaman && member->getClass() == CLASS_SHAMAN && member->GetSubGroup() == holder->GetSubGroup() &&
            member->GetExactDist2d(holder) <= TREMOR_RANGE && member->HasSpell(SPELL_TREMOR_TOTEM))
            shaman = member;
    }

    state.warder = warder ? warder->GetGUID() : ObjectGuid::Empty;
    state.totem = shaman ? shaman->GetGUID() : ObjectGuid::Empty;
}

void CallZarithrianHumanTank(ZarithrianState const& state, Player* sender, Creature* boss)
{
    Player* holder = TankHolding(boss);
    char const* why = holder && !IsDutyBot(holder) ? DefensiveNeed(state, holder, boss) : nullptr;
    if (why)
        CallHumanTank(sender, holder, ReadyTankDefensiveSpell(holder, true, 0, 0), why, "zar.humancall");
}

bool GetZarithrianFearAnswer(PlayerbotAI* botAI, RsCast& cast)
{
    Player* bot = botAI->GetBot();
    ZarithrianState const* state = bot->IsAlive() ? StateOf(bot) : nullptr;
    if (!state)
        return false;

    if (state->roar.Get() != ZAR_ROAR_COMING)
    {
        NoteDerived(bot, "zar.fear", "none");
        return false;
    }

    char const* why = nullptr;
    if (state->warder.Get() == bot->GetGUID())
    {
        cast.target = PlayerOf(bot, state->seat.tank);
        cast.spell = "fear ward";
        why = "ward";
    }
    else if (state->totem.Get() == bot->GetGUID() && ShouldDropTremorTotem(botAI, bot))
    {
        cast.target = bot;
        cast.spell = "tremor totem";
        why = "totem";
    }
    else if (state->roaring && bot->getClass() == CLASS_WARRIOR && state->seat.tank == bot->GetGUID() &&
             !IsWarded(bot) && SpellUsable(bot, "berserker rage"))
    {
        cast.target = bot;
        cast.spell = "berserker rage";
        why = "rage";
    }

    if (!cast.target)
        return false;

    NoteDerived(bot, "zar.fear", why);
    return true;
}

bool KeepsZarithrianTotem(PlayerbotAI* botAI)
{
    ZarithrianState const* state = StateOf(botAI->GetBot());
    return state && state->totem.Get() == botAI->GetBot()->GetGUID();
}

bool GetZarithrianDefensive(PlayerbotAI* botAI, RsCast& cast)
{
    Player* bot = botAI->GetBot();
    Creature* boss = bot->IsAlive() && IsDutyTank(bot) ? GetZarithrian(botAI) : nullptr;
    ZarithrianState const* state = boss ? StateOf(bot) : nullptr;
    if (!state)
        return false;

    if (!DefensiveNeed(*state, bot, boss))
    {
        NoteDerived(bot, "zar.defensive", "idle");
        return false;
    }

    cast.spellId = NextTankDefensive(botAI, bot, "zar.defensive", true);
    cast.target = bot;
    return cast.spellId != 0;
}

bool IsZarithrianDefensiveHeld(PlayerbotAI* botAI)
{
    return IsZarithrianLive(botAI) && botAI->GetBot()->GetHealthPct() >= RS_TANK_LAST_RESORT_PCT;
}

bool IsZarithrianShieldDue(PlayerbotAI* botAI)
{
    Player* tank = nullptr;
    Creature* boss = nullptr;
    return ShieldWanted(botAI, tank, boss);
}

bool WorkZarithrianShield(PlayerbotAI* botAI)
{
    Player* tank = nullptr;
    Creature* boss = nullptr;
    if (!ShieldWanted(botAI, tank, boss))
        return false;

    if (tank->HasAura(SPELL_DIVINE_SHIELD))
    {
        tank->RemoveOwnedAura(SPELL_DIVINE_SHIELD, ObjectGuid::Empty, 0, AURA_REMOVE_BY_CANCEL);
        NoteDerived(tank, "zar.shield", "off");
        return true;
    }

    if (!TauntedBy(boss, tank))
    {
        NoteDerived(tank, "zar.shield", "taunt");
        return botAI->CastSpell(TauntName(tank), boss);
    }

    NoteDerived(tank, "zar.shield", "on");
    return botAI->CastSpell("divine shield", tank);
}

RaidBurstWindow ZarithrianBurst(PlayerbotAI* /*botAI*/)
{
    RaidBurstWindow window;
    window.allowLust = false;
    return window;
}
}
