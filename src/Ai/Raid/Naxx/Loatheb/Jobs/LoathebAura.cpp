/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LoathebAura.h"
#include "AiObjectContext.h"
#include "Creature.h"
#include "LoathebState.h"
#include "NaxxHold.h"
#include "NaxxSupport.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidHumanTankCall.h"
#include "RaidSplash.h"
#include "RaidTankDefensive.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include <algorithm>
#include <limits>

namespace NaxxLoatheb
{
std::vector<std::string> const WINDOW_ONLY = {"healthstone", "healing potion", "divine hymn", "tranquility"};

namespace
{
constexpr uint32 SPELL_NECROTIC_AURA = 55593;
constexpr uint32 SPELL_WEAKENED_SOUL = 6788;
constexpr uint32 SPELL_LIFEBLOOM = 33763;

constexpr uint32 FIRST_AURA_MS = 10000;
constexpr uint32 AURA_EVERY_MS = 20000;
constexpr uint32 WINDOW_MS = 3000;
constexpr uint32 LAND_MARGIN_MS = 100;
constexpr uint32 SAME_AURA_MS = 5000;

constexpr uint32 LONGEST_HEAL_MS = 3000;
constexpr float TANK_FULL_PCT = 95.0f;
constexpr float TANK_PCT_PER_HEALER = 20.0f;
constexpr float HEALER_HIT_MANA_PCT = 40.0f;

constexpr uint32 FIRST_COVERED_AURA = 1;
constexpr uint32 FIRST_COVERED_AURA_10 = 3;
constexpr uint32 COVER_AURA_LEFT_MS = 12000;
constexpr float KEEP_BUTTONS_PCT = 35.0f;

struct HealerHitRow
{
    uint8 healerClass;
    char const* name;
};

constexpr HealerHitRow HEALER_HITS[] = {{CLASS_PRIEST, "holy fire"},    {CLASS_PRIEST, "smite"},
                                        {CLASS_PALADIN, "exorcism"},    {CLASS_SHAMAN, "flame shock"},
                                        {CLASS_SHAMAN, "lava burst"},   {CLASS_SHAMAN, "lightning bolt"},
                                        {CLASS_DRUID, "moonfire"},      {CLASS_DRUID, "wrath"}};

struct HealWindow
{
    uint32 opensMs = 0;
    uint32 closesMs = std::numeric_limits<uint32>::max();
};

HealWindow WindowOf(Player* bot)
{
    if (Aura const* aura = bot->GetAura(SPELL_NECROTIC_AURA))
    {
        uint32 const leftMs = std::max(0, aura->GetDuration());
        return {leftMs + LAND_MARGIN_MS, leftMs + WINDOW_MS};
    }

    LoathebEncounterState const& state = LoathebStateOf(bot);
    uint32 const passedMs = state.auras.Get() ? getMSTimeDiff(state.auraMs, getMSTime()) : FightMs(bot);
    uint32 const nextMs = state.auras.Get() ? AURA_EVERY_MS : FIRST_AURA_MS;
    return passedMs < nextMs ? HealWindow{0, nextMs - passedMs} : HealWindow{};
}

bool Lands(HealWindow const& window, uint32 inMs) { return inMs >= window.opensMs && inMs < window.closesMs; }

uint32 BloomMs(Player* bot, SpellInfo const* spell)
{
    int32 duration = spell->GetDuration();
    bot->ApplySpellMod(spell->Id, SPELLMOD_DURATION, duration);
    return std::max(0, duration);
}

bool HealLands(Player* bot, SpellInfo const* spell, bool healAction)
{
    if (!healAction && !spell->IsPositive())
        return true;

    HealWindow const window = WindowOf(bot);
    uint32 const castMs = spell->CalcCastTime(bot);
    std::optional<uint32> firstTickMs;
    for (SpellEffectInfo const& effect : spell->Effects)
    {
        bool const direct = effect.IsEffect(SPELL_EFFECT_HEAL) || effect.IsEffect(SPELL_EFFECT_HEAL_PCT) ||
                            effect.IsEffect(SPELL_EFFECT_HEAL_MAX_HEALTH) ||
                            (healAction && effect.IsEffect(SPELL_EFFECT_DUMMY));
        if (direct)
            return Lands(window, castMs);
        if (effect.IsAura(SPELL_AURA_PERIODIC_HEAL))
            firstTickMs = castMs + effect.Amplitude;
    }

    bool const blooms = spell->GetFirstRankSpell()->Id == SPELL_LIFEBLOOM && Lands(window, BloomMs(bot, spell));
    return !firstTickMs || blooms || Lands(window, *firstTickMs);
}

uint32 SpellIdOf(Player* bot, std::string const& name)
{
    return AiOf(bot)->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
}

std::size_t HealerIndex(Player* bot)
{
    std::vector<Player*> const raid = LivingRaiders(bot);
    return std::count_if(raid.begin(), raid.end(),
                         [bot](Player* member)
                         {
                             return IsDutyBot(member) && PlayerbotAI::IsHeal(member) &&
                                    member->GetGUID() < bot->GetGUID();
                         });
}

bool CoverDue(Player* bot)
{
    LoathebEncounterState const& state = LoathebStateOf(bot);
    uint32 const first = TenPlayers(bot) ? FIRST_COVERED_AURA_10 : FIRST_COVERED_AURA;
    return HealsNothing(bot) && WindowOf(bot).opensMs <= COVER_AURA_LEFT_MS && state.auras.Get() >= first &&
           state.coveredAura.Get() != state.auras.Get();
}

uint32 OwnButton(Player* tank) { return ReadyTankDefensiveSpell(tank, true, 0, 0); }
}

bool HealsNothing(Player* bot) { return Fighting(bot) && bot->HasAura(SPELL_NECROTIC_AURA); }

bool VetoLostHeal(Player* bot, Action* action, RaidSplashCache& splash)
{
    SpellInfo const* spell = Fighting(bot) ? SpellOf(bot, action, splash) : nullptr;
    return spell && !HealLands(bot, spell, splash.Of(action).heal && !spell->HasAura(SPELL_AURA_SCHOOL_ABSORB));
}

Player* WindowPatient(Player* bot)
{
    bool const opens = PlayerbotAI::IsHeal(bot) && LoathebStateOf(bot).auras.Get() &&
                       WindowOf(bot).opensMs <= LONGEST_HEAL_MS;
    Player* tank = opens ? HolderTank(bot) : nullptr;
    if (!tank)
        return nullptr;

    float const missing = TANK_FULL_PCT - tank->GetHealthPct();
    return HealerIndex(bot) * TANK_PCT_PER_HEALER < missing ? tank : nullptr;
}

bool HealInWindow(Player* bot)
{
    Player* patient = WindowPatient(bot);
    return patient && CastRaidThroughputHeal(AiOf(bot), patient,
                                             [bot](std::string const& name)
                                             {
                                                 SpellInfo const* spell = sSpellMgr->GetSpellInfo(SpellIdOf(bot, name));
                                                 return !spell || !HealLands(bot, spell, true);
                                             });
}

Player* TankToShield(Player* bot)
{
    bool const shields = bot->getClass() == CLASS_PRIEST && PlayerbotAI::IsHeal(bot) &&
                         (HealsNothing(bot) || !LoathebStateOf(bot).auras.Get());
    Player* tank = shields ? HolderTank(bot) : nullptr;
    return tank && !tank->HasAura(SPELL_WEAKENED_SOUL) && AiOf(bot)->CanCastSpell("power word: shield", tank)
               ? tank
               : nullptr;
}

uint32 HealerHit(Player* bot)
{
    if (!PlayerbotAI::IsHeal(bot) || !HealsNothing(bot) || bot->GetPowerPct(POWER_MANA) < HEALER_HIT_MANA_PCT)
        return 0;

    Creature* boss = ViewOf(bot).boss;
    uint32 const opensMs = WindowOf(bot).opensMs;
    for (HealerHitRow const& row : HEALER_HITS)
    {
        uint32 const spellId = row.healerClass == bot->getClass() ? SpellIdOf(bot, row.name) : 0;
        SpellInfo const* spell = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (spell && !boss->HasAura(spellId, bot->GetGUID()) &&
            spell->CalcCastTime(bot) + LONGEST_HEAL_MS <= opensMs && AiOf(bot)->CanCastSpell(spellId, boss))
            return spellId;
    }
    return 0;
}

bool HitAsHealer(Player* bot)
{
    uint32 const spellId = HealerHit(bot);
    return spellId && AiOf(bot)->CastSpell(spellId, ViewOf(bot).boss);
}

uint32 TankButton(Player* bot, char const* note)
{
    return CoverDue(bot) && HolderTank(bot) == bot ? NextPhysicalDefensive(AiOf(bot), bot, note, 0) : 0;
}

uint32 TankSaveDue(Player* bot)
{
    Player* tank = CoverDue(bot) ? HolderTank(bot) : nullptr;
    return tank && !OwnButton(tank) ? TankSaveBy(bot, tank) : 0;
}

bool SaveTank(Player* bot)
{
    uint32 const save = TankSaveDue(bot);
    return save && AiOf(bot)->CastSpell(save, HolderTank(bot));
}

bool SavesTankButtons(Player* bot) { return HolderTank(bot) == bot && bot->GetHealthPct() > KEEP_BUTTONS_PCT; }

void CallHumanTank(Player* bot)
{
    Player* tank = CoverDue(bot) ? HolderTank(bot) : nullptr;
    if (tank && !IsDutyBot(tank))
        CallHumanTankDefensive(bot, tank, OwnButton(tank), 0, "Necrotic Aura", "loatheb.humancall");
}

void UpdateAura(LoathebEncounterState& state, Player* bot, uint32 now)
{
    std::optional<uint32> const since = AuraSince(bot, {SPELL_NECROTIC_AURA}, now);
    if (since && (!state.auras.Get() || getMSTimeDiff(state.auraMs, *since) > SAME_AURA_MS))
    {
        state.auraMs = *since;
        state.auras = state.auras.Get() + 1;
    }

    Player* tank = since ? HolderTank(bot) : nullptr;
    if (tank && TankCovered(tank))
        state.coveredAura = state.auras.Get();
}
}
