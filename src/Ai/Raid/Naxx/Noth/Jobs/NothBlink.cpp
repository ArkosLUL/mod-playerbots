/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NothBlink.h"
#include "Creature.h"
#include "Map.h"
#include "NaxxHold.h"
#include "NaxxInterrupts.h"
#include "NaxxSpellIds.h"
#include "NaxxTanks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include <algorithm>
#include <tuple>

namespace NaxxNoth
{
namespace
{
constexpr uint32 SPELL_CRIPPLE_10 = 29212;
constexpr uint32 SPELL_CRIPPLE_25 = 54814;

constexpr uint32 FIRST_BLINK_MS = 26000;
constexpr uint32 FIRST_BLINK_40_MS = 35000;
constexpr uint32 BLINK_EVERY_MS = 30000;
constexpr uint32 HOLD_BEFORE_MS = 1500;
constexpr uint32 HOLD_AFTER_MS = 4000;
constexpr uint32 SAME_BLINK_MS = 5000;
constexpr uint32 TANK_HITS_MS = 1000;

constexpr uint32 REDIRECT_MS = 10000;
constexpr uint32 CURE_MS = 12000;

constexpr float MASS_DISPEL_YARDS = 15.0f;
constexpr float MASS_DISPEL_RANGE = 30.0f;
constexpr std::ptrdiff_t WORTH_MASS_DISPEL = 5;
constexpr std::ptrdiff_t TANK_WEIGHT = 3;
constexpr int32 WORTH_CURING_MS = 4000;

bool Blinks(Creature* boss) { return boss->GetMap()->Is25ManRaid() || Is40PlayerBoss(boss); }

std::optional<uint32> CrippledSince(Player* bot, uint32 now)
{
    for (Player* member : LivingRaiders(bot))
        for (uint32 const spellId : {SPELL_CRIPPLE_10, SPELL_CRIPPLE_25})
            if (Aura const* aura = member->GetAura(spellId))
                return now - static_cast<uint32>(std::max(0, aura->GetMaxDuration() - aura->GetDuration()));

    return std::nullopt;
}

bool WorthCuring(Player* member)
{
    Aura const* aura = NaxxSpellIds::GetAnyAura(member, {SPELL_CRIPPLE_10, SPELL_CRIPPLE_25});
    return aura && aura->GetDuration() >= WORTH_CURING_MS;
}

bool AfterBlink(Player* bot, uint32 ms) { return Fighting(bot) && !ViewOf(bot).balcony && BlinkAgeMs(bot) < ms; }

bool MassDispels(Player* member)
{
    return IsDutyBot(member) && member->getClass() == CLASS_PRIEST && member->HasSpell(SPELL_MASS_DISPEL) &&
           CanPay(member, SPELL_MASS_DISPEL) &&
           sSpellMgr->AssertSpellInfo(SPELL_MASS_DISPEL)->CheckShapeshift(member->GetShapeshiftForm()) ==
               SPELL_CAST_OK;
}

std::vector<Player*> MassDispellers(Player* bot)
{
    std::vector<Player*> priests = LivingRaiders(bot);
    std::erase_if(priests, [](Player* member) { return !MassDispels(member); });
    auto const healsLast = [](Player* member)
    { return std::make_pair(PlayerbotAI::IsHeal(member), member->GetGUID()); };
    std::sort(priests.begin(), priests.end(),
              [&](Player* lhs, Player* rhs) { return healsLast(lhs) < healsLast(rhs); });
    return priests;
}

bool Cleanses(Player* member, Player* tank)
{
    return IsDutyBot(member) && member->getClass() == CLASS_PALADIN && !PlayerbotAI::IsTank(member) &&
           member->HasSpell(SPELL_CLEANSE) && AiOf(member)->CanCastSpell(SPELL_CLEANSE, tank);
}
}

bool HoldsFire(Player* bot) { return Fighting(bot) && NothStateOf(bot).blinkHold.Get() && !PlayerbotAI::IsTank(bot); }

bool VetoBossHit(Player* bot, Action* action, RaidSplashCache& splash)
{
    return HoldsFire(bot) && DamagesHeld(bot, action, splash, ViewOf(bot).boss);
}

uint32 BlinkTaunt(Player* bot)
{
    bool const loose = AfterBlink(bot, HOLD_AFTER_MS) && BossTank(bot) == bot && HeldBy(ViewOf(bot).boss) != bot;
    return loose ? ReadyTaunt(bot, ViewOf(bot).boss) : 0;
}

bool TauntBack(Player* bot)
{
    uint32 const taunt = BlinkTaunt(bot);
    return taunt && AiOf(bot)->CastSpell(taunt, ViewOf(bot).boss);
}

bool RedirectDue(Player* bot)
{
    bool const redirects = bot->getClass() == CLASS_HUNTER || (bot->getClass() == CLASS_ROGUE && !HoldsFire(bot));
    return redirects && Fighting(bot) && !ViewOf(bot).balcony && BossTank(bot) &&
           (FightMs(bot) < REDIRECT_MS || BlinkAgeMs(bot) < REDIRECT_MS);
}

Unit* RedirectDump(Player* bot) { return ViewOf(bot).boss; }

bool Crippled(Player* player) { return NaxxSpellIds::HasAnyAura(player, {SPELL_CRIPPLE_10, SPELL_CRIPPLE_25}); }

Player* MassDispelCenter(Player* bot)
{
    if (!AfterBlink(bot, CURE_MS) || !MassDispels(bot))
        return nullptr;

    std::vector<Player*> const priests = MassDispellers(bot);
    std::ptrdiff_t const place = std::find(priests.begin(), priests.end(), bot) - priests.begin();
    if (place > 1)
        return nullptr;

    std::vector<Player*> patients = LivingRaiders(bot);
    std::erase_if(patients, [place](Player* member)
                  { return !WorthCuring(member) || StandsOff(member) != (place == 1); });

    Player* const tank = BossTank(bot);
    auto const cured = [&](Player* center)
    {
        std::ptrdiff_t count = 0;
        for (Player* member : patients)
            if (member->GetExactDist(center) <= MASS_DISPEL_YARDS)
                count += member == tank ? TANK_WEIGHT : 1;
        return count;
    };
    return Lowest(patients,
                  [&](Player* center)
                  {
                      return cured(center) >= WORTH_MASS_DISPEL && bot->IsWithinDist3d(center, MASS_DISPEL_RANGE) &&
                             bot->IsWithinLOSInMap(center);
                  },
                  [&](Player* center) { return std::make_pair(-cured(center), center->GetGUID()); });
}

Player* TankToCleanse(Player* bot)
{
    Player* tank = bot->getClass() == CLASS_PALADIN && AfterBlink(bot, CURE_MS) ? BossTank(bot) : nullptr;
    if (!tank || !WorthCuring(tank))
        return nullptr;

    Player* first = Lowest(LivingRaiders(bot), [tank](Player* member) { return Cleanses(member, tank); },
                           [](Player* member) { return member->GetGUID(); });
    return first == bot ? tank : nullptr;
}

void StartBlinkClock(NothEncounterState& state, Creature* boss, uint32 now)
{
    state.blinkMs = 0;
    state.blinkDueMs = now + (Is40PlayerBoss(boss) ? FIRST_BLINK_40_MS : FIRST_BLINK_MS);
}

void UpdateBlink(NothEncounterState& state, Player* bot, uint32 now)
{
    FightView const& view = ViewOf(bot);
    if (view.balcony || !Blinks(view.boss))
    {
        state.blinkHold = false;
        return;
    }

    std::optional<uint32> const since = CrippledSince(bot, now);
    if (since && (!state.blinkMs || getMSTimeDiff(state.blinkMs, *since) > SAME_BLINK_MS))
    {
        state.blinks = state.blinks.Get() + 1;
        state.blinkMs = *since;
        state.blinkDueMs = *since + BLINK_EVERY_MS;
        state.tankHitsMs = 0;
        state.settled = false;
        for (Player* member : MassDispellers(bot))
            if (MassDispelCenter(member))
                CutCast(member);
    }

    Player* const tank = BossTank(bot);
    bool const hits = tank && HeldBy(view.boss) == tank && view.boss->IsWithinMeleeRange(tank);
    if (!hits)
        state.tankHitsMs = 0;
    else if (!state.tankHitsMs)
        state.tankHitsMs = now;
    if (hits && getMSTimeDiff(state.tankHitsMs, now) >= TANK_HITS_MS)
        state.settled = true;

    int32 const untilNextMs = static_cast<int32>(state.blinkDueMs - now);
    bool const missed = untilNextMs <= -static_cast<int32>(HOLD_AFTER_MS);
    if (missed)
        state.blinkDueMs += BLINK_EVERY_MS;

    bool const comes = !missed && untilNextMs <= static_cast<int32>(HOLD_BEFORE_MS);
    bool const came = state.blinkMs && getMSTimeDiff(state.blinkMs, now) < HOLD_AFTER_MS && !state.settled;
    state.blinkHold = comes || came;
}
}
