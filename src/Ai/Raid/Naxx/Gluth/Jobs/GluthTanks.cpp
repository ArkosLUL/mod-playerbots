/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GluthTanks.h"
#include "Creature.h"
#include "GluthKiter.h"
#include "GluthState.h"
#include "NaxxSpellIds.h"
#include "NaxxTanks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidTankDefensive.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include <algorithm>
#include <array>

namespace NaxxGluth
{
namespace
{
constexpr uint32 SPELL_MORTAL_WOUND_10 = 25646;
constexpr uint32 SPELL_MORTAL_WOUND_25 = 54378;
constexpr uint32 SPELL_TRANQUILIZING_SHOT = 19801;

constexpr uint8 SWAP_WOUNDS = 3;
constexpr uint8 SWAP_WOUNDS_FOR_DECIMATE = 2;
constexpr uint32 SWAP_FOR_DECIMATE_MS = 3000;

constexpr float TRANQUILIZING_YARDS = 35.0f;
constexpr uint32 BUTTON_AFTER_ENRAGE_MS = 1500;
constexpr uint32 REDIRECT_MS = 10000;

constexpr float DOOR_Z = 297.755f;
constexpr std::array<Point, 3> DOOR = {{{3331.48f, -3109.06f}, {3331.5f, -3114.0f}, {3326.5f, -3109.0f}}};

uint8 WoundsOn(Player* tank)
{
    Aura* wounds = NaxxSpellIds::GetAnyAura(tank, {SPELL_MORTAL_WOUND_10, SPELL_MORTAL_WOUND_25});
    return wounds ? wounds->GetStackAmount() : 0;
}

std::vector<Player*> BossTanks(Player* bot)
{
    std::vector<Player*> tanks = TanksOf(bot, ViewOf(bot).boss);
    std::erase_if(tanks, &IsKiter);
    return tanks;
}

Player* RescueTank(Player* bot)
{
    Unit* victim = ViewOf(bot).boss->GetVictim();
    if (victim && IsFightUnit(victim))
        return nullptr;

    std::vector<Player*> const tanks = BossTanks(bot);
    auto const unhurt = std::find_if(tanks.begin(), tanks.end(), [](Player* tank) { return !WoundsOn(tank); });
    return unhurt == tanks.end() ? TankAt(tanks, 0) : *unhurt;
}

bool CanTranquilize(Player* member)
{
    SpellInfo const* shot = sSpellMgr->AssertSpellInfo(SPELL_TRANQUILIZING_SHOT);
    return member->getClass() == CLASS_HUNTER && IsDutyBot(member) && member->HasSpell(SPELL_TRANQUILIZING_SHOT) &&
           !member->GetSpellHistory()->HasCooldown(SPELL_TRANQUILIZING_SHOT) &&
           static_cast<int32>(member->GetPower(POWER_MANA)) >= shot->CalcPowerCost(member, shot->GetSchoolMask());
}

Player* Remover(Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    return Lowest(LivingRaiders(bot),
                  [boss](Player* member)
                  { return CanTranquilize(member) && member->IsWithinCombatRange(boss, TRANQUILIZING_YARDS); },
                  [](Player* member) { return member->GetGUID(); });
}
}

bool IsBossTank(Player* bot) { return Fighting(bot) && PlayerbotAI::IsTank(bot) && !IsKiter(bot); }

Player* HolderTank(Player* bot)
{
    Player* holder = Fighting(bot) ? HeldBy(ViewOf(bot).boss) : nullptr;
    return holder && IsBossTank(holder) ? holder : nullptr;
}

std::optional<Stand> TankPlace(Player* bot)
{
    Player* holder = IsBossTank(bot) ? HolderTank(bot) : nullptr;
    if (!holder)
        return std::nullopt;

    std::size_t place = 0;
    for (Player* tank : BossTanks(bot))
    {
        if (tank == bot)
            break;
        if (tank != holder)
            ++place;
    }
    place = holder == bot ? 0 : std::min(place + 1, DOOR.size() - 1);
    return Stand{DOOR[place], STAND_TOLERANCE, false, DOOR_Z};
}

bool TankDue(Player* bot)
{
    if (!IsBossTank(bot))
        return false;

    Player* holder = HolderTank(bot);
    if (!holder)
        return RescueTank(bot) == bot && ReadyTaunt(bot, ViewOf(bot).boss);
    if (holder == bot)
        return false;

    uint8 const needed = MsToDecimate(bot) <= SWAP_FOR_DECIMATE_MS ? SWAP_WOUNDS_FOR_DECIMATE : SWAP_WOUNDS;
    if (WoundsOn(holder) < needed)
        return false;

    std::vector<Player*> const tanks = BossTanks(bot);
    auto const next = std::find_if(tanks.begin(), tanks.end(),
                                   [holder](Player* tank)
                                   { return tank != holder && IsDutyBot(tank) && !WoundsOn(tank); });
    return next != tanks.end() && *next == bot && ReadyTaunt(bot, ViewOf(bot).boss);
}

bool TakeBoss(Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    uint32 const taunt = boss ? ReadyTaunt(bot, boss) : 0;
    return taunt && AiOf(bot)->CastSpell(taunt, boss);
}

bool LeavesTaunts(Player* bot)
{
    return IsBossTank(bot) && (HolderTank(bot) || RescueTank(bot) != bot);
}

Unit* EnragedBoss(Player* bot)
{
    return Fighting(bot) && bot->getClass() == CLASS_HUNTER && Enraged(bot) && Remover(bot) == bot ? ViewOf(bot).boss
                                                                                                  : nullptr;
}

uint32 EnrageButton(Player* bot, char const* note)
{
    uint32 const enraged = GluthStateOf(bot).enragedMs;
    if (HolderTank(bot) != bot || !enraged || getMSTimeDiff(enraged, getMSTime()) < BUTTON_AFTER_ENRAGE_MS ||
        Remover(bot))
        return 0;

    uint32 const button = NextPhysicalDefensive(AiOf(bot), bot, nullptr, 0);
    if (!button || SpellCooldownMs(button) > MsToDecimate(bot))
        return 0;

    return note ? NextPhysicalDefensive(AiOf(bot), bot, note, 0) : button;
}

bool RedirectDue(Player* bot)
{
    bool const redirects = bot->getClass() == CLASS_HUNTER || bot->getClass() == CLASS_ROGUE;
    return redirects && Fighting(bot) && FightMs(bot) < REDIRECT_MS && RedirectTank(bot) &&
           CurrentTargetOf(bot) == ViewOf(bot).boss;
}

Player* RedirectTank(Player* bot)
{
    Player* holder = HolderTank(bot);
    return holder ? holder : TankAt(BossTanks(bot), 0);
}

Unit* RedirectDump(Player* bot) { return ViewOf(bot).boss; }

void UpdateHolder(GluthEncounterState& state, Player* bot)
{
    Unit* victim = ViewOf(bot).boss->GetVictim();
    Player* tank = HolderTank(bot);
    state.holder = victim ? victim->GetGUID() : ObjectGuid::Empty;
    state.wounds = tank ? WoundsOn(tank) : 0;
    std::vector<Player*> free = BossTanks(bot);
    std::erase_if(free, [tank](Player* member) { return member != tank && WoundsOn(member); });
    UpdateLead(state.lead, bot, ViewOf(bot).boss, free, getMSTimeDiff(state.fightStartMs, getMSTime()));

    if (!Enraged(bot))
        state.enragedMs = 0;
    else if (!state.enragedMs)
        state.enragedMs = getMSTime();
}
}
