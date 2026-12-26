/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakHealing.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <string>
#include <tuple>
#include <vector>

#include "AnubarakCommon.h"
#include "AnubarakHands.h"
#include "AnubarakPhases.h"
#include "AnubarakSideTanks.h"
#include "AnubarakSpheres.h"
#include "AnubarakThreat.h"
#include "BossAuraTriggers.h"
#include "Creature.h"
#include "Group.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ToCData.h"
#include "ToCSharedHelpers.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
namespace
{
constexpr float ANUBARAK_SWARM_TANK_URGENT_PCT = 50.0f;
constexpr float ANUBARAK_SWARM_TANK_TOPOFF_PCT = 90.0f;
constexpr float ANUBARAK_SWARM_COLD_TOPOFF_PCT = 50.0f;
constexpr float ANUBARAK_SWARM_COLD_HEALER_TANK_PCT = 35.0f;
constexpr int32 ANUBARAK_SWARM_MIN_DRAIN = 250;
constexpr uint32 ANUBARAK_SWARM_HOT_HP = 1200;
constexpr uint32 ANUBARAK_SWARM_FLOOR_HP = 750;
constexpr int32 ANUBARAK_COLD_RESCUE_MARGIN_MS = 300;
constexpr int32 ANUBARAK_MASTERY_ROUND_MS = 1500;
constexpr uint32 ANUBARAK_MASTERY_MIN_CARRIERS = 2;
constexpr uint32 SPELL_WEAKENED_SOUL = 6788;

constexpr uint32 REBIRTH_RANKS[] = {48477, 26994, 20748, 20747, 20742, 20739, 20484};

bool RebirthReady(Player* player)
{
    if (player->getClass() != CLASS_DRUID)
        return false;

    for (uint32 rank : REBIRTH_RANKS)
        if (player->HasSpell(rank))
            return !player->GetSpellHistory()->HasCooldown(rank);

    return false;
}

bool HealCovered(Unit* member)
{
    return !member->GetAuraEffectsByType(SPELL_AURA_PERIODIC_HEAL).empty() ||
           !member->GetAuraEffectsByType(SPELL_AURA_SCHOOL_ABSORB).empty();
}

char const* const COLD_CARRIER_COVERS[] = {"power word: shield", "renew", "rejuvenation", "lifebloom", "riptide"};

char const* ColdCarrierCover(Player* bot, Player* member)
{
    if (bot->getClass() == CLASS_PALADIN || HealCovered(member) || !HasPenetratingCold(member))
        return nullptr;

    for (char const* cover : COLD_CARRIER_COVERS)
        if ((std::strcmp(cover, "power word: shield") != 0 || !member->HasAura(SPELL_WEAKENED_SOUL)) &&
            AiOf(bot)->CanCastSpell(cover, member))
            return cover;

    return nullptr;
}

char const* const SWARM_HOTS[] = {"riptide", "renew", "rejuvenation"};

char const* SwarmHot(Player* bot, Player* member)
{
    if (member == bot || bot->getClass() == CLASS_PALADIN || IsAnubarakTankPlayer(member) ||
        member->GetHealth() >= ANUBARAK_SWARM_HOT_HP || HasPenetratingCold(member) ||
        !member->GetAuraEffectsByType(SPELL_AURA_PERIODIC_HEAL).empty())
        return nullptr;

    for (char const* hot : SWARM_HOTS)
        if (AiOf(bot)->CanCastSpell(hot, member))
            return hot;

    return nullptr;
}

int64 SwarmHealthLeft(Player* member)
{
    int64 left = member->GetHealth();
    for (AuraEffect const* shield : member->GetAuraEffectsByType(SPELL_AURA_SCHOOL_ABSORB))
        if (shield->GetMiscValue() & SPELL_SCHOOL_MASK_NATURE)
            left += std::max(0, shield->GetAmount());

    return left;
}

bool SwarmFloor(Player* bot)
{
    if (!bot->IsAlive() || !PlayerbotAI::IsHeal(bot) || !SwarmHealing(bot))
        return false;

    int64 const left = SwarmHealthLeft(bot);
    return left < ANUBARAK_SWARM_HOT_HP &&
           (left < ANUBARAK_SWARM_FLOOR_HP || bot->GetAuraEffectsByType(SPELL_AURA_PERIODIC_HEAL).empty());
}

std::vector<ObjectGuid> const& ColdCarriers(Player* bot)
{
    thread_local ToCGroupMemo<std::vector<ObjectGuid>> memo;
    return memo.Get(bot,
                    [bot](std::vector<ObjectGuid>& carriers)
                    {
                        uint32 const cold = sSpellMgr->GetSpellIdForDifficulty(SPELL_PENETRATING_COLD, bot);
                        for (Player* member : MembersOf(bot))
                            if (member->IsAlive() && member->HasAura(cold))
                                carriers.push_back(member->GetGUID());
                    });
}

std::vector<ObjectGuid> const& TankPlayers(Player* bot)
{
    thread_local ToCGroupMemo<std::vector<ObjectGuid>> memo;
    return memo.Get(bot,
                    [bot](std::vector<ObjectGuid>& tanks)
                    {
                        for (Player* member : MembersOf(bot))
                            if (IsAnubarakTankPlayer(member))
                                tanks.push_back(member->GetGUID());
                    });
}

constexpr uint32 SPELL_ANTI_MAGIC_SHELL = 48707;

struct ColdTick
{
    bool due = false;
    int32 inMs = 0;
    int32 damage = 0;
    int64 left = 0;
};

ColdTick NextColdTick(Player* member)
{
    ColdTick tick;
    Aura* cold = member->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PENETRATING_COLD, member));
    AuraEffect* effect = cold ? cold->GetEffect(EFFECT_0) : nullptr;
    if (!effect || effect->GetAuraType() != SPELL_AURA_PERIODIC_DAMAGE ||
        (cold->GetDuration() >= 0 && cold->GetDuration() < effect->GetPeriodicTimer()))
        return tick;

    tick.due = true;
    tick.inMs = std::max(0, effect->GetPeriodicTimer());
    float const taken =
        member->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, SPELL_SCHOOL_MASK_FROST);
    tick.damage = member->IsImmunedToDamage(SPELL_SCHOOL_MASK_FROST)
                      ? 0
                      : static_cast<int32>(static_cast<float>(effect->GetAmount()) * taken);

    int64 health = member->GetHealth();
    int64 absorb = 0;
    int64 shell = 0;
    int64 shellPct = 0;
    for (AuraEffect const* shield : member->GetAuraEffectsByType(SPELL_AURA_SCHOOL_ABSORB))
    {
        if (!(shield->GetMiscValue() & SPELL_SCHOOL_MASK_FROST))
            continue;

        if (shield->GetId() != SPELL_ANTI_MAGIC_SHELL)
        {
            absorb += std::max(0, shield->GetAmount());
            continue;
        }

        int32 const shellLeftMs = shield->GetBase()->GetDuration();
        if (shellLeftMs >= 0 && shellLeftMs < tick.inMs)
            continue;

        shell += std::max(0, shield->GetAmount());
        shellPct = shield->GetSpellInfo()->Effects[EFFECT_0].CalcValue();
    }

    auto const soak = [&absorb, &shell, shellPct](int64 hit)
    {
        int64 const plain = std::min(absorb, hit);
        absorb -= plain;
        int64 const shelled = std::min(shell, (hit - plain) * shellPct / 100);
        shell -= shelled;
        return hit - plain - shelled;
    };

    AuraEffect const* swarm =
        member->GetAuraEffect(sSpellMgr->GetSpellIdForDifficulty(SPELL_LEECHING_SWARM, member), EFFECT_0);
    if (swarm && swarm->GetAmplitude() > 0)
    {
        for (int32 at = swarm->GetPeriodicTimer(); at < tick.inMs && health > 0; at += swarm->GetAmplitude())
        {
            int64 const drain = std::max<int64>(ANUBARAK_SWARM_MIN_DRAIN, health * swarm->GetAmount() / 100);
            health = std::max<int64>(0, health - soak(drain));
        }
    }

    tick.left = health + absorb + std::min(shell, std::max<int64>(0, tick.damage - absorb) * shellPct / 100);
    return tick;
}

constexpr uint32 SPELL_CLOAK_OF_SHADOWS = 31224;
constexpr uint32 SPELL_DISPERSION = 47585;
constexpr uint32 SPELL_DIVINE_PROTECTION = 498;
constexpr uint32 SPELL_SHAMANISTIC_RAGE = 30823;
constexpr uint32 SPELL_BARKSKIN = 22812;

constexpr std::array<uint32, 8> COLD_SELF_SAVES = {SPELL_CLOAK_OF_SHADOWS, SPELL_ICE_BLOCK,  SPELL_DIVINE_SHIELD,
                                                   SPELL_ANTI_MAGIC_SHELL, SPELL_DISPERSION, SPELL_DIVINE_PROTECTION,
                                                   SPELL_SHAMANISTIC_RAGE, SPELL_BARKSKIN};

bool ColdTickDeadly(ColdTick const& tick) { return tick.due && tick.left - tick.damage <= ANUBARAK_SWARM_MIN_DRAIN; }

AnubarakHealDuty ClassHealDuty(Player* healer)
{
    return healer->getClass() == CLASS_PRIEST || healer->getClass() == CLASS_DRUID ? AnubarakHealDuty::Cold
                                                                                   : AnubarakHealDuty::Tank;
}

AnubarakHealDuty DutyOf(AnubarakState const& state, ObjectGuid const& healer)
{
    AnubarakHealDuty const* duty = Known(state.healDuty, healer);
    return duty ? *duty : AnubarakHealDuty::None;
}

void SetHealDuties(AnubarakState& state, Members healers)
{
    SortByGuid(healers);
    size_t const cold = static_cast<size_t>(std::count_if(healers.begin(), healers.end(), [](Player* healer)
                                                          { return ClassHealDuty(healer) == AnubarakHealDuty::Cold; }));

    bool const oneSided = healers.size() >= 2 && (cold == 0 || cold == healers.size());
    for (Player* healer : healers)
    {
        AnubarakHealDuty duty = ClassHealDuty(healer);
        if (oneSided && healer == healers.front())
            duty = duty == AnubarakHealDuty::Cold ? AnubarakHealDuty::Tank : AnubarakHealDuty::Cold;

        state.healDuty[healer->GetGUID()] = duty;
    }

    state.healDutySet = true;
}

bool HealerReaches(Player* healer, Player* member)
{
    if (healer == member)
        return true;

    PlayerbotAI* healerAI = AiOf(healer);
    return healerAI && healer->IsWithinDistInMap(member, healerAI->GetRange("heal")) &&
           healer->IsWithinLOSInMap(member);
}

struct ColdCarrierAtRisk
{
    Player* member;
    ColdTick tick;
    bool coming;
};

std::vector<ObjectGuid> HealsOnTheWay(Player* healer, bool own = false)
{
    thread_local ToCGroupMemo<std::vector<HealOnTheWay>> memo;
    std::vector<HealOnTheWay> const& heals = memo.Get(
        healer,
        [healer](std::vector<HealOnTheWay>& casts)
        {
            for (Player* member : MembersOf(healer))
                for (CurrentSpellTypes const type : {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL})
                {
                    Spell const* spell = member->IsAlive() ? member->GetCurrentSpell(type) : nullptr;
                    if (spell && spell->GetSpellInfo()->IsPositive() && !spell->m_targets.GetUnitTargetGUID().IsEmpty())
                        casts.push_back({member->GetGUID(), spell->m_targets.GetUnitTargetGUID()});
                }
        });

    std::vector<ObjectGuid> targets;
    for (HealOnTheWay const& heal : heals)
        if (own || heal.caster != healer->GetGUID())
            targets.push_back(heal.target);

    return targets;
}

constexpr uint8 SWARM_HEAL_TIERS = 4;
constexpr uint8 SWARM_HEAL_HOT = 1;
constexpr uint8 SWARM_HEAL_TANK_TOPOFF = 2;
constexpr uint8 SWARM_HEAL_COLD_TOPOFF = 3;

uint8 SwarmHealTier(Player* bot, Player* member, uint32 cold)
{
    float const pct = member->GetHealthPct();
    bool const tank = IsAnubarakTankPlayer(member);
    bool const carrier = member->HasAura(cold);
    if (carrier && ColdCarrierCover(bot, member))
        return 0;
    if (SwarmHot(bot, member))
        return SWARM_HEAL_HOT;
    if (tank && pct < ANUBARAK_SWARM_TANK_TOPOFF_PCT)
        return SWARM_HEAL_TANK_TOPOFF;
    if (carrier && pct < ANUBARAK_SWARM_COLD_TOPOFF_PCT)
        return SWARM_HEAL_COLD_TOPOFF;

    return SWARM_HEAL_TIERS;
}

// has to list everyone SwarmHealTier ranks under SWARM_HEAL_TIERS, so change both together
std::vector<ObjectGuid> const& SwarmHealable(Player* bot)
{
    thread_local ToCGroupMemo<std::vector<ObjectGuid>> memo;
    return memo.Get(
        bot,
        [bot](std::vector<ObjectGuid>& healable)
        {
            uint32 const cold = sSpellMgr->GetSpellIdForDifficulty(SPELL_PENETRATING_COLD, bot);
            for (Player* member : MembersOf(bot))
                if (member->HasAura(cold) ||
                    (IsAnubarakTankPlayer(member) ? member->GetHealthPct() < ANUBARAK_SWARM_TANK_TOPOFF_PCT
                                                  : member->GetHealth() < ANUBARAK_SWARM_HOT_HP &&
                                                        member->GetAuraEffectsByType(SPELL_AURA_PERIODIC_HEAL).empty()))
                    healable.push_back(member->GetGUID());
        });
}

bool TryCast(Player* bot, char const* spell, Unit* target)
{
    return AiOf(bot)->CanCastSpell(spell, target) && AiOf(bot)->CastSpell(spell, target);
}

char const* const COLD_RESCUE_DEFENSIVES[] = {"divine shield", "divine protection", "barkskin"};
char const* const COLD_RESCUE_INSTANTS[] = {"holy shock", "riptide"};
char const* const COLD_RESCUE_HEALS[] = {"flash of light", "flash heal", "lesser healing wave", "nourish",
                                         "regrowth",       "holy light", "greater heal",        "healing wave"};

constexpr float ANUBARAK_COLD_HEAL_PCT = 90.0f;
constexpr float ANUBARAK_COLD_HEAL_HELD_PCT = 70.0f;
constexpr float ANUBARAK_HELD_TANK_PCT = 90.0f;
constexpr float ANUBARAK_HELD_RAID_PCT = 85.0f;
constexpr uint32 SPELL_PRAYER_OF_MENDING = 33076;

bool LastingHeal(uint32 spellId)
{
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && !info->IsAffectingArea() &&
           (info->HasAura(SPELL_AURA_PERIODIC_HEAL) || info->HasAura(SPELL_AURA_SCHOOL_ABSORB) ||
            info->GetFirstRankSpell()->Id == SPELL_PRAYER_OF_MENDING);
}

constexpr float ANUBARAK_PLEA_MANA_PCT = 80.0f;
constexpr float ANUBARAK_PLEA_SAFE_PCT = 50.0f;
constexpr float ANUBARAK_INNERVATE_MANA_PCT = 70.0f;
constexpr float ANUBARAK_MANA_RETURN_PCT = 70.0f;

bool ManaWindow(Player* bot) { return AnubarakHeroic(bot) && AnubarakEngaged(bot) && !bot->HasAura(SPELL_MARK); }

constexpr uint32 SPELL_SHADOWFIEND = 34433;
constexpr uint32 SPELL_PAIN_SUPPRESSION = 33206;
constexpr uint32 SPELL_GUARDIAN_SPIRIT = 47788;
constexpr char const* TANK_RESCUES[] = {"lay on hands", "pain suppression", "guardian spirit"};

constexpr uint32 SPELL_LUST_EXHAUSTION = 57723;
constexpr uint32 SPELL_LUST_SATED = 57724;

constexpr float ANUBARAK_TOPUP_PCT = 40.0f;
constexpr float ANUBARAK_TOPUP_TAP_MANA_PCT = 95.0f;
constexpr float ANUBARAK_TOPUP_TAP_HEALTH_PCT = 50.0f;
constexpr float ANUBARAK_TOPUP_EVOCATION_MANA_PCT = 60.0f;
constexpr float ANUBARAK_SWARM_TAP_MANA_PCT = 60.0f;
constexpr float ANUBARAK_SWARM_WATER_SHIELD_MANA_PCT = 30.0f;

bool SwarmTapDue(Player* bot)
{
    if (bot->GetPowerPct(POWER_MANA) >= ANUBARAK_SWARM_TAP_MANA_PCT || HasPenetratingCold(bot))
        return false;

    uint32 const spellId = SpellIdOf(bot, "life tap");
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && static_cast<int64>(bot->GetHealth()) >=
                       static_cast<int64>(info->Effects[EFFECT_0].CalcValue(bot)) + ANUBARAK_SWARM_HOT_HP;
}

bool BurrowerOnBot(Player* bot)
{
    AnubarakState const* state = SweepOf(bot);
    AliveCreatures const burrowers = state ? ResolveAlive(bot, state->burrowers) : AliveCreatures();
    return std::any_of(burrowers.begin(), burrowers.end(),
                       [bot](Creature* burrower) { return burrower->GetVictim() == bot; });
}

constexpr uint32 SPELL_JUDGEMENT_OF_LIGHT_CAST = 20271;
constexpr uint32 SPELL_JUDGEMENT_OF_LIGHT = 20185;
constexpr int32 ANUBARAK_LIGHT_REFRESH_MS = 3000;
constexpr float ANUBARAK_LIGHT_HEALER_MANA_HANDICAP = 20.0f;

bool CanJudgeLight(Player* paladin, Creature* boss)
{
    if (paladin->getClass() != CLASS_PALADIN || !paladin->IsAlive() || !AiOf(paladin) || paladin->HasAura(SPELL_MARK) ||
        !ReadyInstant(paladin, SPELL_JUDGEMENT_OF_LIGHT_CAST) || AnubarakThreatCapped(paladin))
        return false;

    SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_JUDGEMENT_OF_LIGHT_CAST);
    return info && paladin->IsWithinCombatRange(boss, info->GetMaxRange(false, paladin)) &&
           paladin->IsWithinLOSInMap(boss);
}

constexpr uint32 SPELL_HEALING_STREAM_FIRST_RANK = 5394;
constexpr uint32 SPELL_MANA_TIDE_FIRST_RANK = 16190;
constexpr uint32 ANUBARAK_COLD_BUBBLE_CANCEL_MS = 3000;

char const* const PENETRATING_COLD_HEALS[] = {
    "greater heal", "flash heal",     "penance",    "healing touch",       "nourish",      "regrowth",
    "holy light",   "flash of light", "holy shock", "lesser healing wave", "healing wave", "riptide",
};

struct SwarmHealPick
{
    Player* target = nullptr;
    bool urgent = false;
    bool rescue = false;
    bool floor = false;
    bool hot = false;
};

struct TankRescue
{
    Player* tank = nullptr;
    char const* spell = nullptr;
};

bool CastColdCarrierCover(Player* bot, Player* member)
{
    char const* cover = ColdCarrierCover(bot, member);
    return cover && AiOf(bot)->CastSpell(cover, member);
}

float ColdHealPct(Player* member)
{
    return AnubarakHeroic(member) && !member->HasAura(SPELL_MARK) ? ANUBARAK_COLD_HEAL_HELD_PCT
                                                                  : ANUBARAK_COLD_HEAL_PCT;
}

Player* ColdHealTarget(Player* bot)
{
    if (!AnubarakEngaged(bot) || !PlayerbotAI::IsHeal(bot) || !bot->GetGroup() || SwarmHealing(bot) ||
        !InToCInstance(bot))
        return nullptr;

    std::vector<ObjectGuid> const& carriers = ColdCarriers(bot);
    if (carriers.empty())
        return nullptr;

    uint32 const cold = sSpellMgr->GetSpellIdForDifficulty(SPELL_PENETRATING_COLD, bot);
    float const range = AiOf(bot)->GetRange("heal");
    std::vector<ObjectGuid> const onTheWay = AnubarakHeroic(bot) ? HealsOnTheWay(bot) : std::vector<ObjectGuid>();

    Player* lowest = nullptr;
    for (ObjectGuid const& guid : carriers)
    {
        Player* member = ObjectAccessor::GetPlayer(*bot, guid);
        if (!member || !member->IsInWorld() || !member->IsAlive() || member->GetMapId() != bot->GetMapId())
            continue;

        bool const hurt = member->GetHealthPct() < ColdHealPct(member) &&
                          std::find(onTheWay.begin(), onTheWay.end(), guid) == onTheWay.end();
        if (!member->HasAura(cold) || (!hurt && !ColdCarrierCover(bot, member)))
            continue;

        if (!bot->IsWithinDistInMap(member, range) || !bot->IsWithinLOSInMap(member))
            continue;

        if (!lowest || member->GetHealthPct() < lowest->GetHealthPct())
            lowest = member;
    }

    return lowest;
}

uint32 ColdSelfSave(Player* bot)
{
    if (PlayerbotAI::IsHeal(bot) || PhaseOf(bot) != AnubarakPhase::Swarm || !NextColdTick(bot).due)
        return 0;

    for (uint32 const save : COLD_SELF_SAVES)
        if (bot->HasAura(save))
            return 0;

    bool const tank = PlayerbotAI::IsTank(bot);
    for (uint32 const save : COLD_SELF_SAVES)
    {
        if ((tank && save != SPELL_ANTI_MAGIC_SHELL && save != SPELL_DIVINE_PROTECTION) ||
            AnubarakSideTankKeepsDefensive(bot, save))
            continue;

        if ((save == SPELL_DIVINE_SHIELD || save == SPELL_DIVINE_PROTECTION) && bot->HasAura(SPELL_FORBEARANCE))
            continue;
        if (save == SPELL_ICE_BLOCK && bot->HasAura(SPELL_HYPOTHERMIA))
            continue;

        if (AiOf(bot)->CanCastSpell(save, bot))
        {
            SpellInfo const* info = sSpellMgr->GetSpellInfo(save);
            RaidObs::NoteDerived(bot, "anub.coldself", info ? info->SpellName[0] : "?");
            return save;
        }
    }

    RaidObs::NoteDerived(bot, "anub.coldself", "none");
    return 0;
}

SwarmHealPick PickSwarmHeal(Player* bot)
{
    SwarmHealPick pick;
    AnubarakState const* state = PlayerbotAI::IsHeal(bot) && SwarmHealing(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return pick;

    float const range = AiOf(bot)->GetRange("heal");
    auto const reaches = [&](Player* member)
    {
        return member && member->IsAlive() && member->IsInMap(bot) && bot->IsWithinDistInMap(member, range) &&
               bot->IsWithinLOSInMap(member);
    };
    std::vector<ObjectGuid> const onTheWay = HealsOnTheWay(bot);
    auto const incoming = [&onTheWay](Player* member)
    { return std::find(onTheWay.begin(), onTheWay.end(), member->GetGUID()) != onTheWay.end(); };
    bool spread = false;
    auto const lowestTank = [&](float below)
    {
        Player* lowest = nullptr;
        Player* open = nullptr;
        for (Player* member : Listed(bot, TankPlayers(bot)))
        {
            if (!IsAnubarakTankPlayer(member) || member->GetHealthPct() >= below || !reaches(member))
                continue;

            if (!lowest || member->GetHealthPct() < lowest->GetHealthPct())
                lowest = member;
            if ((!open || member->GetHealthPct() < open->GetHealthPct()) && !incoming(member))
                open = member;
        }

        spread = open && open != lowest;
        return open ? open : lowest;
    };

    char const* label = "none";
    auto const take = [&](Player* target, char const* why, bool rescue)
    {
        pick.target = target;
        pick.urgent = true;
        pick.rescue = rescue;
        label = why;
    };

    uint32 const cold = sSpellMgr->GetSpellIdForDifficulty(SPELL_PENETRATING_COLD, bot);
    auto const tierPick = [&](uint8& bestTier)
    {
        Player* best = nullptr;
        Player* lowestTopOff = nullptr;
        bool bestIncoming = false;
        bestTier = SWARM_HEAL_TIERS;
        for (Player* member : Listed(bot, SwarmHealable(bot)))
        {
            if (!member->IsAlive() || !bot->IsWithinDistInMap(member, range))
                continue;

            uint8 const tier = SwarmHealTier(bot, member, cold);
            if (tier == SWARM_HEAL_TIERS || tier > bestTier)
                continue;

            bool const topOff = tier == SWARM_HEAL_TANK_TOPOFF;
            bool const heading = topOff && incoming(member);
            bool const lower = !best || member->GetHealthPct() < best->GetHealthPct();
            bool const wins = tier < bestTier || (heading != bestIncoming ? !heading : lower);
            bool const lowestOfTopOff =
                topOff && (!lowestTopOff || member->GetHealthPct() < lowestTopOff->GetHealthPct());
            if ((!wins && !lowestOfTopOff) || !bot->IsWithinLOSInMap(member))
                continue;

            if (lowestOfTopOff)
                lowestTopOff = member;
            if (!wins)
                continue;

            bestTier = tier;
            best = member;
            bestIncoming = heading;
        }

        spread = bestTier == SWARM_HEAL_TANK_TOPOFF && best != lowestTopOff;
        return best;
    };

    if (ColdTickDeadly(NextColdTick(bot)))
        take(bot, "self", true);
    else if (SwarmFloorHeal(bot))
    {
        take(bot, "floor", false);
        pick.floor = true;
    }
    else if (DutyOf(*state, bot->GetGUID()) == AnubarakHealDuty::Cold)
    {
        ObjectGuid const* assigned = Known(state->coldOf, bot->GetGUID());
        Player* carrier = assigned ? ObjectAccessor::GetPlayer(*bot, *assigned) : nullptr;
        float const tankLine =
            state->tankHealersAlive ? ANUBARAK_SWARM_COLD_HEALER_TANK_PCT : ANUBARAK_SWARM_TANK_URGENT_PCT;
        if (reaches(carrier))
            take(carrier, "risk", true);
        else if (Player* tank = lowestTank(tankLine))
            take(tank, spread ? "spread" : "tank", false);
        else if (!carrier)
        {
            uint8 tier = SWARM_HEAL_TIERS;
            Player* low = tierPick(tier);
            if (low && tier == SWARM_HEAL_TANK_TOPOFF)
                take(low, spread ? "spread" : "tank", false);
        }
    }
    else if (Player* tank = lowestTank(ANUBARAK_SWARM_TANK_URGENT_PCT))
        take(tank, spread ? "spread" : "tank", false);
    else
    {
        Player* first = nullptr;
        Player* open = nullptr;
        for (ObjectGuid const& guid : state->coldAtRisk)
        {
            Player* carrier = ObjectAccessor::GetPlayer(*bot, guid);
            if (!reaches(carrier))
                continue;

            bool covered = false;
            for (auto const& [healerGuid, carrierGuid] : state->coldOf)
            {
                Player* healer = carrierGuid == guid ? LivingPlayer(bot, healerGuid) : nullptr;
                covered = covered || (healer && HealerReaches(healer, carrier));
            }

            if (covered)
                continue;

            if (!first)
                first = carrier;
            if (!incoming(carrier))
            {
                open = carrier;
                break;
            }
        }

        if (Player* carrier = open ? open : first)
            take(carrier, "risk", true);
    }

    if (!pick.target)
    {
        uint8 bestTier = SWARM_HEAL_TIERS;
        pick.target = tierPick(bestTier);
        char const* const labels[] = {"bare", "hot", "tank", "cold"};
        if (pick.target)
        {
            label = spread ? "spread" : labels[bestTier];
            pick.hot = bestTier == SWARM_HEAL_HOT;
        }
    }

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "anub.swarmheal", label);

    return pick;
}

bool CastColdRescue(Player* bot, Player* member)
{
    ColdTick const tick = NextColdTick(member);
    if (!ColdTickDeadly(tick))
        return false;

    bool const shieldable = !member->HasAura(SPELL_WEAKENED_SOUL);
    if (member == bot)
    {
        for (char const* defensive : COLD_RESCUE_DEFENSIVES)
            if (TryCast(bot, defensive, bot))
                return true;

        if (!shieldable && TryCast(bot, "pain suppression", bot))
            return true;
    }

    if (shieldable && TryCast(bot, "power word: shield", member))
        return true;

    for (char const* instant : COLD_RESCUE_INSTANTS)
        if (TryCast(bot, instant, member))
            return true;

    if (member->HasAuraState(AURA_STATE_SWIFTMEND) && TryCast(bot, "swiftmend", member))
        return true;

    for (char const* heal : COLD_RESCUE_HEALS)
    {
        uint32 const spellId = SpellIdOf(bot, heal);
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (info && static_cast<int32>(info->CalcCastTime(bot)) + ANUBARAK_COLD_RESCUE_MARGIN_MS < tick.inMs &&
            TryCast(bot, heal, member))
            return true;
    }

    return CastColdCarrierCover(bot, member);
}

TankRescue PickTankRescue(Player* bot)
{
    TankRescue out;
    if ((bot->getClass() != CLASS_PALADIN && bot->getClass() != CLASS_PRIEST) || !bot->IsAlive() ||
        bot->HasAura(SPELL_MARK) || !AnubarakHeroic(bot) || PhaseOf(bot) != AnubarakPhase::Swarm)
        return out;

    for (Player* member : Listed(bot, TankPlayers(bot)))
    {
        if (!IsAnubarakTankPlayer(member) || !member->IsAlive() || member->GetHealthPct() >= ANUBARAK_TANK_RESCUE_PCT ||
            (out.tank && member->GetHealthPct() >= out.tank->GetHealthPct()) ||
            member->HasAura(SPELL_PAIN_SUPPRESSION) || member->HasAura(SPELL_GUARDIAN_SPIRIT) ||
            !bot->IsWithinLOSInMap(member))
            continue;

        for (char const* spell : TANK_RESCUES)
            if (AiOf(bot)->CanCastSpell(spell, member))
            {
                out = {member, spell};
                break;
            }
    }

    return out;
}

char const* Lust(Player* bot)
{
    if (bot->getClass() != CLASS_SHAMAN || !bot->IsAlive() || bot->HasAura(SPELL_MARK) ||
        bot->HasAura(SPELL_LUST_SATED) || bot->HasAura(SPELL_LUST_EXHAUSTION) || !AnubarakEngaged(bot) ||
        !AnubarakLustOpen(bot))
        return nullptr;

    for (char const* lust : {"heroism", "bloodlust"})
        if (AiOf(bot)->CanCastSpell(lust, bot))
            return lust;

    return nullptr;
}

char const* ManaTopUp(Player* bot)
{
    uint8 const cls = bot->getClass();
    if ((cls != CLASS_WARLOCK && cls != CLASS_MAGE) || !bot->IsAlive())
        return nullptr;

    AnubarakState const* state = StateOf(bot);
    Creature* boss = state ? GetAnubarak(bot) : nullptr;
    bool const swarm = state && state->phaseValue == AnubarakPhase::Swarm;
    if (!boss || (!swarm && boss->GetHealthPct() > ANUBARAK_TOPUP_PCT))
        return nullptr;

    char const* spell = nullptr;
    if (!bot->HasAura(SPELL_MARK) && !IsAnubarakEscort(bot) && !GetAnubarakDutySphere(bot))
    {
        float const mana = bot->GetPowerPct(POWER_MANA);
        bool const tap = cls == CLASS_WARLOCK && (swarm ? SwarmTapDue(bot)
                                                        : mana < ANUBARAK_TOPUP_TAP_MANA_PCT &&
                                                              bot->GetHealthPct() > ANUBARAK_TOPUP_TAP_HEALTH_PCT);
        if (tap && AiOf(bot)->CanCastSpell("life tap", bot))
            spell = "life tap";
        else if (cls == CLASS_MAGE && state->phaseValue == AnubarakPhase::Submerged &&
                 mana < ANUBARAK_TOPUP_EVOCATION_MANA_PCT && AiOf(bot)->CanCastSpell("evocation", bot))
            spell = "evocation";
    }

    RaidObs::NoteDerived(bot, "anub.topup", !spell ? "none" : cls == CLASS_WARLOCK ? "tap" : "evocation");
    return spell;
}

bool ManaReturnDue(Player* bot, uint32 spellId)
{
    return ManaWindow(bot) && PlayerbotAI::IsHeal(bot) && bot->GetPowerPct(POWER_MANA) <= ANUBARAK_MANA_RETURN_PCT &&
           ReadyInstant(bot, spellId);
}
}

Player* GetAnubarakBattleResTarget(Player* bot)
{
    AnubarakState const* state = StateOf(bot);
    if (!state || !RebirthReady(bot) || bot->HasAura(SPELL_MARK))
        return nullptr;

    bool const surfaced = IsAnubarakSurfaced(state->phaseValue);
    ObjectGuid const pickup =
        surfaced || BurrowerOn(bot, *state, state->mainTank) ? PickupGuid(bot, *state) : ObjectGuid::Empty;
    thread_local ToCGroupMemo<ObjectGuid> druidMemo;
    ObjectGuid const druid = druidMemo.Get(
        bot,
        [bot, &pickup](ObjectGuid& first)
        {
            bool firstTank = false;
            for (Player* member : BotsOf(bot))
            {
                if (member->HasAura(SPELL_MARK) || !RebirthReady(member) || member->GetGUID() == pickup)
                    continue;

                bool const tank = IsAnubarakTankPlayer(member);
                if (first.IsEmpty() || (firstTank && !tank) || (firstTank == tank && member->GetGUID() < first))
                {
                    first = member->GetGUID();
                    firstTank = tank;
                }
            }
        },
        pickup);

    if (druid != bot->GetGUID())
        return nullptr;

    auto const resable = [](Player* dead)
    {
        return dead && !dead->IsAlive() && dead->getDeathState() == DeathState::Corpse &&
               !dead->isResurrectRequested() &&
               (dead->HasPlayerFlag(PLAYER_FLAGS_GHOST) || !dead->GetUInt32Value(PLAYER_SELF_RES_SPELL));
    };

    for (ObjectGuid const& guid : state->deadSideTanks)
        if (Player* tank = ObjectAccessor::GetPlayer(*bot, guid); resable(tank))
            return tank;

    thread_local ToCGroupMemo<ObjectGuid> healerMemo;
    ObjectGuid const healer =
        healerMemo.Get(bot,
                       [bot, &resable](ObjectGuid& lowest)
                       {
                           for (Player* member : MembersOf(bot))
                               if (AiOf(member) && PlayerbotAI::IsHeal(member) && resable(member) &&
                                   (lowest.IsEmpty() || member->GetGUID() < lowest))
                                   lowest = member->GetGUID();
                       });

    return healer.IsEmpty() ? nullptr : ObjectAccessor::GetPlayer(*bot, healer);
}

bool AnubarakSwarmSavesHeld(Player* bot)
{
    return bot->IsAlive() && !IsAnubarakTankPlayer(bot) && AnubarakLeechingSwarmActive(bot) &&
           !HasPenetratingCold(bot) && !BurrowerOnBot(bot);
}

bool AnubarakSwarmDeterrenceHeld(Player* bot)
{
    return bot->IsAlive() && bot->getClass() == CLASS_HUNTER && AnubarakLeechingSwarmActive(bot) && !BurrowerOnBot(bot);
}

bool AnubarakSwarmWaterShieldHeld(Player* bot)
{
    return bot->getClass() == CLASS_SHAMAN && IsToCDpsBot(bot) && AnubarakLeechingSwarmActive(bot) &&
           bot->GetPowerPct(POWER_MANA) >= ANUBARAK_SWARM_WATER_SHIELD_MANA_PCT;
}

bool AnubarakManaHeld(Player* bot)
{
    if (!PlayerbotAI::IsHeal(bot) || !AnubarakHeroic(bot))
        return false;

    AnubarakPhase const phase = PhaseOf(bot);
    return phase == AnubarakPhase::Surface || phase == AnubarakPhase::Submerged;
}

bool AnubarakHealWaits(Player* target, uint32 spellId)
{
    if (!target || !target->IsAlive() || target->HasAura(SPELL_MARK))
        return false;

    float const pct = target->GetHealthPct();
    if (IsAnubarakTankPlayer(target))
        return pct >= ANUBARAK_HELD_TANK_PCT && !LastingHeal(spellId);

    if (HasPenetratingCold(target))
        return pct >= ANUBARAK_COLD_HEAL_HELD_PCT && !LastingHeal(spellId);

    return pct >= ANUBARAK_HELD_RAID_PCT;
}

bool AnubarakColdHealDue(Player* bot) { return ColdHealTarget(bot) != nullptr; }

bool HealAnubarakPenetratingCold(Player* bot)
{
    Player* target = ColdHealTarget(bot);
    if (!target)
        return false;

    if (CastColdCarrierCover(bot, target))
        return true;

    if (target->GetHealthPct() >= ColdHealPct(target))
        return false;

    for (char const* heal : PENETRATING_COLD_HEALS)
        if (AiOf(bot)->CanCastSpell(heal, target))
            return AiOf(bot)->CastSpell(heal, target);

    return false;
}

bool AnubarakColdSelfSaveDue(Player* bot)
{
    return ColdSelfSave(bot) ||
           (AnubarakLeechingSwarmActive(bot) && (bot->HasAura(SPELL_ICE_BLOCK) || bot->HasAura(SPELL_DIVINE_SHIELD)));
}

bool SaveAnubarakColdCarrier(Player* bot)
{
    AnubarakMine* mine = Mine(bot);
    if (mine && mine->bubbleSpell && bot->HasAura(mine->bubbleSpell) &&
        getMSTimeDiff(mine->bubbleMs, getMSTime()) < ANUBARAK_COLD_BUBBLE_CANCEL_MS)
    {
        bot->RemoveAurasDueToSpell(mine->bubbleSpell);
        mine->bubbleSpell = 0;
        return true;
    }

    uint32 const save = ColdSelfSave(bot);
    if (!save || !AiOf(bot)->CastSpell(save, bot))
        return false;

    if (mine)
    {
        mine->bubbleSpell = save == SPELL_ICE_BLOCK || save == SPELL_DIVINE_SHIELD ? save : 0;
        mine->bubbleMs = getMSTime();
    }

    return true;
}

char const* SwarmFloorHeal(Player* bot)
{
    if (!SwarmFloor(bot))
        return nullptr;

    PlayerbotAI* botAI = AiOf(bot);
    int64 const left = SwarmHealthLeft(bot);
    if (!bot->HasAura(SPELL_WEAKENED_SOUL) && botAI->CanCastSpell("power word: shield", bot))
        return "power word: shield";

    if (left >= ANUBARAK_SWARM_FLOOR_HP)
        for (char const* hot : SWARM_HOTS)
            if (botAI->CanCastSpell(hot, bot))
                return hot;

    for (char const* instant : COLD_RESCUE_INSTANTS)
        if (botAI->CanCastSpell(instant, bot))
            return instant;

    if (bot->HasAuraState(AURA_STATE_SWIFTMEND) && botAI->CanCastSpell("swiftmend", bot))
        return "swiftmend";

    int64 const leftMs = left / ANUBARAK_SWARM_MIN_DRAIN * IN_MILLISECONDS;
    for (char const* heal : COLD_RESCUE_HEALS)
    {
        uint32 const spellId = SpellIdOf(bot, heal);
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (info && static_cast<int64>(info->CalcCastTime(bot)) + ANUBARAK_COLD_RESCUE_MARGIN_MS < leftMs &&
            botAI->CanCastSpell(heal, bot))
            return heal;
    }

    return nullptr;
}

bool AnubarakSwarmHealUrgent(Player* bot)
{
    SwarmHealPick const pick = PickSwarmHeal(bot);
    return pick.target && pick.urgent;
}

bool AnubarakSwarmHealDue(Player* bot)
{
    SwarmHealPick const pick = PickSwarmHeal(bot);
    return pick.target && !pick.urgent;
}

bool HealAnubarakSwarm(Player* bot)
{
    SwarmHealPick const pick = PickSwarmHeal(bot);
    PlayerbotAI* botAI = AiOf(bot);
    if (!pick.target)
        return false;

    if (pick.floor)
    {
        char const* heal = SwarmFloorHeal(bot);
        return heal && botAI->CastSpell(heal, bot);
    }

    if (pick.rescue && CastColdRescue(bot, pick.target))
        return true;

    if (pick.hot)
    {
        char const* hot = SwarmHot(bot, pick.target);
        return hot && botAI->CastSpell(hot, pick.target);
    }

    if (bot->getClass() == CLASS_PRIEST && IsAnubarakTankPlayer(pick.target) &&
        !pick.target->HasAura(SPELL_WEAKENED_SOUL) && botAI->CanCastSpell("power word: shield", pick.target))
        return botAI->CastSpell("power word: shield", pick.target);

    return CastColdCarrierCover(bot, pick.target) ||
           CastRaidThroughputHeal(botAI, pick.target, [](std::string const& heal) { return heal == "wild growth"; });
}

bool AnubarakAuraMasteryReserved(Player* bot) { return AnubarakHeroic(bot) && AnubarakEngaged(bot); }

bool AnubarakAuraMasteryDue(Player* bot)
{
    if (bot->getClass() != CLASS_PALADIN || !SwarmHealing(bot))
        return false;

    std::string verdict = "none";
    bool due = false;
    if (bot->GetAuraOfRankedSpell(SPELL_FROST_RESISTANCE_AURA_RANK_1, bot->GetGUID()) &&
        AiOf(bot)->CanCastSpell("aura mastery", bot) && InToCInstance(bot))
    {
        uint32 const coldId = sSpellMgr->GetSpellIdForDifficulty(SPELL_PENETRATING_COLD, bot);
        bool fresh = false;
        uint32 under = 0;
        for (Player* member : Listed(bot, ColdCarriers(bot)))
        {
            Aura* cold = member->IsAlive() ? member->GetAura(coldId) : nullptr;
            AuraEffect* effect = cold ? cold->GetEffect(EFFECT_0) : nullptr;
            if (!effect || cold->GetMaxDuration() - cold->GetDuration() >= ANUBARAK_MASTERY_ROUND_MS)
                continue;

            fresh = true;
            under += static_cast<int64>(member->GetHealth()) < effect->GetAmount() ? 1 : 0;
        }

        due = under >= ANUBARAK_MASTERY_MIN_CARRIERS;
        if (fresh)
            verdict = due ? "cast" : "hold " + std::to_string(under);
    }

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "anub.mastery", verdict);

    return due;
}

bool CastAnubarakAuraMastery(Player* bot)
{
    return AnubarakAuraMasteryDue(bot) && AiOf(bot)->CastSpell("aura mastery", bot);
}

bool AnubarakDivinePleaDue(Player* bot)
{
    if (!ManaWindow(bot) || PhaseOf(bot) == AnubarakPhase::Swarm || bot->getClass() != CLASS_PALADIN ||
        !PlayerbotAI::IsHeal(bot) || bot->GetPowerPct(POWER_MANA) >= ANUBARAK_PLEA_MANA_PCT ||
        !AiOf(bot)->CanCastSpell("divine plea", bot) || !InToCInstance(bot))
        return false;

    uint32 const cold = sSpellMgr->GetSpellIdForDifficulty(SPELL_PENETRATING_COLD, bot);
    auto const anyHurt = [&](std::vector<ObjectGuid> const& guids)
    {
        Members const members = Listed(bot, guids);
        return std::any_of(members.begin(), members.end(),
                           [&](Player* member)
                           {
                               return member->IsAlive() && member->GetHealthPct() < ANUBARAK_PLEA_SAFE_PCT &&
                                      (IsAnubarakTankPlayer(member) || member->HasAura(cold));
                           });
    };
    return !anyHurt(TankPlayers(bot)) && !anyHurt(ColdCarriers(bot));
}

Player* GetAnubarakInnervateTarget(Player* bot)
{
    if (!ManaWindow(bot) || bot->getClass() != CLASS_DRUID || IsAnubarakTankPlayer(bot))
        return nullptr;

    PlayerbotAI* botAI = AiOf(bot);
    Unit* low = botAI->GetAiObjectContext()->GetValue<Unit*>("healer low mana")->Get();
    Player* healer = low ? low->ToPlayer() : nullptr;
    if (!healer || healer->GetPowerPct(POWER_MANA) >= ANUBARAK_INNERVATE_MANA_PCT ||
        healer->GetPowerPct(POWER_MANA) >= bot->GetPowerPct(POWER_MANA) || botAI->HasAura("innervate", healer) ||
        !bot->IsWithinDistInMap(healer, botAI->GetRange("spell")) || !bot->IsWithinLOSInMap(healer))
        return nullptr;

    uint32 const spell = SpellIdOf(bot, "innervate");
    return spell && !bot->GetSpellHistory()->HasCooldown(spell) ? healer : nullptr;
}

bool AnubarakSelfInnervateHeld(Player* bot)
{
    if (!ManaWindow(bot) || bot->getClass() != CLASS_DRUID)
        return false;

    if (IsAnubarakTankPlayer(bot))
        return true;

    Unit* low = AiOf(bot)->GetAiObjectContext()->GetValue<Unit*>("healer low mana")->Get();
    return low && low->GetPowerPct(POWER_MANA) < bot->GetPowerPct(POWER_MANA);
}

bool AnubarakShadowfiendDue(Player* bot) { return ManaReturnDue(bot, SPELL_SHADOWFIEND); }

bool AnubarakManaTideDue(Player* bot) { return ManaReturnDue(bot, SPELL_MANA_TIDE_FIRST_RANK); }

bool AnubarakSwarmHealWasted(Player* target)
{
    return target && !IsAnubarakTankPlayer(target) && !HasPenetratingCold(target);
}

bool AnubarakTankRescueDue(Player* bot) { return PickTankRescue(bot).tank != nullptr; }

bool CastAnubarakTankRescue(Player* bot)
{
    TankRescue const rescue = PickTankRescue(bot);
    return rescue.tank && AiOf(bot)->CastSpell(rescue.spell, rescue.tank);
}

bool AnubarakLustDue(Player* bot) { return Lust(bot) != nullptr; }

bool CastAnubarakLust(Player* bot)
{
    char const* lust = Lust(bot);
    return lust && AiOf(bot)->CastSpell(lust, bot);
}

bool AnubarakManaTopUpDue(Player* bot) { return ManaTopUp(bot) != nullptr; }

bool CastAnubarakManaTopUp(Player* bot)
{
    char const* spell = ManaTopUp(bot);
    return spell && AiOf(bot)->CastSpell(spell, bot);
}

void RefreshLightJudge(Player* bot, AnubarakState& state)
{
    Creature* boss = state.phaseValue == AnubarakPhase::Swarm ? GetAnubarak(bot) : nullptr;
    if (!boss || !state.lightMemo.Begin(getMSTime()))
        return;

    Aura const* light = boss->GetAura(SPELL_JUDGEMENT_OF_LIGHT);
    bool const kept = state.lightDue;
    state.lightDue = !light || light->GetDuration() < ANUBARAK_LIGHT_REFRESH_MS;
    Player* holder = ObjectAccessor::GetPlayer(*bot, state.lightJudge);
    if (!state.lightDue || (kept && holder && CanJudgeLight(holder, boss)))
        return;

    Player* best = nullptr;
    float bestMana = 0.0f;
    for (Player* member : MembersOf(bot))
    {
        float const mana = member->GetPowerPct(POWER_MANA) -
                           (PlayerbotAI::IsHeal(member) ? ANUBARAK_LIGHT_HEALER_MANA_HANDICAP : 0.0f);
        if (CanJudgeLight(member, boss) && (!best || mana > bestMana))
        {
            best = member;
            bestMana = mana;
        }
    }

    ObjectGuid const picked = best ? best->GetGUID() : ObjectGuid::Empty;
    if (best && picked != state.lightJudge && RaidObs::Active())
        RaidObs::NoteDerived(bot, "anub.judge",
                             best->GetName() + ':' + std::to_string(std::lround(best->GetPowerPct(POWER_MANA))));

    state.lightJudge = picked;
}

bool AnubarakLightJudgeDue(Player* bot)
{
    AnubarakState const* state = StateOf(bot);
    return state && state->phaseValue == AnubarakPhase::Swarm && state->lightDue &&
           state->lightJudge == bot->GetGUID() && GetAnubarak(bot);
}

bool JudgeAnubarakLight(Player* bot)
{
    return AnubarakLightJudgeDue(bot) && AiOf(bot)->CastSpell("judgement of light", GetAnubarak(bot));
}

bool AnubarakSwarmLightHeld(Player* bot)
{
    return bot->getClass() == CLASS_PALADIN && AnubarakLeechingSwarmActive(bot);
}

bool AnubarakSwarmJudgementHeld(Player* bot)
{
    Creature* boss = AnubarakSwarmLightHeld(bot) ? GetAnubarak(bot) : nullptr;
    return boss && boss->HasAura(SPELL_JUDGEMENT_OF_LIGHT, bot->GetGUID());
}

bool AnubarakHealingStreamDue(Player* bot)
{
    if (bot->getClass() != CLASS_SHAMAN || !bot->IsAlive() || bot->HasAura(SPELL_MARK) ||
        !AnubarakLeechingSwarmActive(bot))
        return false;

    Creature* totem = bot->GetMap()->GetCreature(bot->m_SummonSlot[SUMMON_SLOT_TOTEM_WATER]);
    if (!totem || !totem->IsAlive())
        return true;

    uint32 const spell = totem->GetUInt32Value(UNIT_CREATED_BY_SPELL);
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
    uint32 const first = info ? info->GetFirstRankSpell()->Id : 0;
    return first != SPELL_HEALING_STREAM_FIRST_RANK && first != SPELL_MANA_TIDE_FIRST_RANK;
}

void RefreshSwarmHeals(Player* bot, AnubarakState& state)
{
    if (!SwarmHealing(bot) || !state.coldMemo.Begin(getMSTime()))
        return;

    Members healers;
    std::vector<ColdCarrierAtRisk> atRisk;
    std::vector<ObjectGuid> const onTheWay = HealsOnTheWay(bot, true);
    for (Player* member : MembersOf(bot))
    {
        if (!member->IsAlive())
            continue;

        if (PlayerbotAI::IsHeal(member) && AiOf(member))
            healers.push_back(member);

        ColdTick const tick = NextColdTick(member);
        if (ColdTickDeadly(tick))
            atRisk.push_back(
                {member, tick, std::find(onTheWay.begin(), onTheWay.end(), member->GetGUID()) != onTheWay.end()});
    }

    if (!state.healDutySet)
        SetHealDuties(state, healers);

    state.coldHealersAlive = 0;
    state.tankHealersAlive = 0;
    for (Player* healer : healers)
    {
        state.healDuty.try_emplace(healer->GetGUID(), ClassHealDuty(healer));
        ++(DutyOf(state, healer->GetGUID()) == AnubarakHealDuty::Cold ? state.coldHealersAlive
                                                                      : state.tankHealersAlive);
    }

    auto const living = [&healers](ObjectGuid const& guid)
    {
        return std::any_of(healers.begin(), healers.end(),
                           [&guid](Player* healer) { return healer->GetGUID() == guid; });
    };
    auto const risky = [&atRisk](ObjectGuid const& guid)
    {
        return std::any_of(atRisk.begin(), atRisk.end(),
                           [&guid](ColdCarrierAtRisk const& carrier) { return carrier.member->GetGUID() == guid; });
    };

    std::vector<ObjectGuid> ended;
    for (auto const& [healer, carrier] : state.coldOf)
        if (!living(healer) || !risky(carrier))
            ended.push_back(healer);

    for (ObjectGuid const& healer : ended)
        state.coldOf.erase(healer);

    for (ColdCarrierAtRisk const& carrier : atRisk)
        if (living(carrier.member->GetGUID()))
            state.coldOf[carrier.member->GetGUID()] = carrier.member->GetGUID();

    std::sort(atRisk.begin(), atRisk.end(),
              [](ColdCarrierAtRisk const& lhs, ColdCarrierAtRisk const& rhs)
              {
                  return std::make_tuple(lhs.tick.inMs, lhs.coming, lhs.tick.left, lhs.member->GetGUID()) <
                         std::make_tuple(rhs.tick.inMs, rhs.coming, rhs.tick.left, rhs.member->GetGUID());
              });

    state.coldAtRisk.clear();
    for (ColdCarrierAtRisk const& carrier : atRisk)
    {
        ObjectGuid const guid = carrier.member->GetGUID();
        state.coldAtRisk.push_back(guid);
        if (std::any_of(state.coldOf.begin(), state.coldOf.end(),
                        [&guid](auto const& duty) { return duty.second == guid; }))
            continue;

        Player* nearest = nullptr;
        float nearestDist = 0.0f;
        for (Player* healer : healers)
        {
            if (DutyOf(state, healer->GetGUID()) != AnubarakHealDuty::Cold || state.coldOf.count(healer->GetGUID()) ||
                !HealerReaches(healer, carrier.member))
                continue;

            float const dist = healer->GetExactDist(carrier.member);
            if (!nearest || dist < nearestDist || (!(nearestDist < dist) && healer->GetGUID() < nearest->GetGUID()))
            {
                nearest = healer;
                nearestDist = dist;
            }
        }

        if (nearest)
            state.coldOf[nearest->GetGUID()] = guid;
    }
}
}
