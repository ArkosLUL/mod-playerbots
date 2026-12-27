/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxSupport.h"

#include "Creature.h"
#include "Map.h"
#include "NaxxInterrupts.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidTankDefensive.h"
#include "ShamanActions.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

#include <algorithm>
#include <initializer_list>
#include <tuple>
#include <utility>

namespace Naxxramas
{
std::vector<std::string> const OTHER_WATER_TOTEMS = {"mana spring totem", "set mana spring totem",
                                                     "healing stream totem", "set healing stream totem"};
std::vector<std::string> const CLASS_POISON_CURES = {
    "abolish poison", "abolish poison on party", "cure poison", "cure poison on party", "cleanse poison",
    "cleanse poison on party", "cleanse spirit poison on party", "cure toxins poison on party"};
std::vector<std::string> const CLASS_CURSE_CURES = {
    "remove curse", "remove curse on party", "remove lesser curse", "remove lesser curse on party", "cleanse spirit",
    "cleanse spirit curse on party"};
std::vector<std::string> const CLASS_DISEASE_CURES = {
    "abolish disease", "abolish disease on party", "cure disease", "cure disease on party", "cleanse disease",
    "cleanse disease on party", "purify disease", "purify disease on party", "cleanse spirit",
    "cleanse spirit disease on party", "cure toxins disease on party"};
std::vector<std::string> const CLASS_REDIRECTS = {"tricks of the trade", "misdirection on main tank"};

namespace
{
constexpr uint32 SPELL_CLEANSING_TOTEM = 8170;
constexpr uint32 SPELL_MANA_TIDE_TOTEM = 16190;
constexpr float TOTEM_YARDS = 30.0f;

constexpr uint32 SPELL_ABOLISH_POISON = 2893;
constexpr uint32 SPELL_CURE_POISON = 8946;
constexpr uint32 SPELL_CLEANSE = 4987;
constexpr uint32 SPELL_PURIFY = 1152;
constexpr uint32 SPELL_CLEANSE_SPIRIT = 51886;
constexpr uint32 SPELL_CURE_TOXINS = 526;
constexpr uint32 SPELL_CURE_DISEASE = 528;
constexpr uint32 SPELL_REMOVE_CURSE_MAGE = 475;
constexpr uint32 SPELL_REMOVE_CURSE_DRUID = 2782;
constexpr int32 WORTH_CURING_MS = 2000;
constexpr float HEAL_TANK_FIRST_PCT = 40.0f;

constexpr uint32 SPELL_PAIN_SUPPRESSION = 33206;
constexpr uint32 SPELL_HAND_OF_SACRIFICE = 6940;
constexpr uint32 SPELL_GUARDIAN_SPIRIT = 47788;
constexpr float SACRIFICE_MIN_PCT = 60.0f;

constexpr float RAID_LOW_PCT = 40.0f;
constexpr std::ptrdiff_t RAID_LOW_MEMBERS = 3;

constexpr float NOVA_REACH = 9.0f;
constexpr std::ptrdiff_t NOVA_ADDS = 3;

bool TotemCures(std::vector<Player*> const& raid, Player* patient)
{
    return std::any_of(raid.begin(), raid.end(),
                       [patient](Player* shaman)
                       {
                           return shaman->getClass() == CLASS_SHAMAN && shaman->IsInPartyWith(patient) &&
                                  KeepsTotem(shaman, SUMMON_SLOT_TOTEM_WATER, SPELL_CLEANSING_TOTEM, patient);
                       });
}

using CureOf = uint32 (*)(Player*);

uint32 FirstCastable(Player* bot, std::initializer_list<uint32> cures)
{
    for (uint32 const spellId : cures)
        if (bot->HasSpell(spellId) && FormAllows(bot, spellId))
            return spellId;

    return 0;
}

uint32 PoisonCureOf(Player* bot)
{
    return FirstCastable(bot, {SPELL_ABOLISH_POISON, SPELL_CURE_POISON, SPELL_CLEANSE, SPELL_PURIFY,
                               SPELL_CLEANSE_SPIRIT, SPELL_CURE_TOXINS});
}

uint32 DiseaseCureOf(Player* bot)
{
    return FirstCastable(bot, {SPELL_CURE_DISEASE, SPELL_CLEANSE, SPELL_PURIFY, SPELL_CLEANSE_SPIRIT,
                               SPELL_CURE_TOXINS});
}

uint32 CurseCureOf(Player* bot)
{
    return FirstCastable(bot, {SPELL_REMOVE_CURSE_MAGE, SPELL_REMOVE_CURSE_DRUID, SPELL_CLEANSE_SPIRIT});
}

bool ReachesFriend(Player* bot, Player* target, uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    return info && bot->IsWithinCombatRange(target, info->GetMaxRange(true, bot)) && bot->IsWithinLOSInMap(target);
}

bool WorthCuring(Player* member, std::vector<uint32> const& auras)
{
    return std::any_of(auras.begin(), auras.end(),
                       [member](uint32 spellId)
                       {
                           Aura const* aura = member->GetAura(spellId);
                           return aura && aura->GetDuration() >= WORTH_CURING_MS;
                       });
}

std::vector<Player*> RaidByGuid(Player* bot)
{
    std::vector<Player*> raid = LivingRaiders(bot);
    std::sort(raid.begin(), raid.end(), [](Player* lhs, Player* rhs) { return lhs->GetGUID() < rhs->GetGUID(); });
    return raid;
}

Player* DealtPatient(Player* bot, std::vector<Player*> const& raid, std::vector<Player*> patients, CureOf cureOf,
                     bool healersBusy, bool healersNext = false)
{
    auto const urgency = [healersNext](Player* member)
    {
        return std::make_tuple(!PlayerbotAI::IsTank(member), healersNext && !PlayerbotAI::IsHeal(member),
                               member->GetHealthPct());
    };
    std::stable_sort(patients.begin(), patients.end(),
                     [&urgency](Player* lhs, Player* rhs) { return urgency(lhs) < urgency(rhs); });

    for (Player* curer : raid)
    {
        bool const cures = IsDutyBot(curer) && !PlayerbotAI::IsTank(curer) && !curer->HasUnitState(UNIT_STATE_STUNNED);
        uint32 const cure = cures ? cureOf(curer) : 0;
        if (!cure || (healersBusy && PlayerbotAI::IsHeal(curer)))
            continue;

        auto const patient = std::find_if(patients.begin(), patients.end(),
                                          [=](Player* member) { return ReachesFriend(curer, member, cure); });
        if (curer == bot)
            return patient == patients.end() ? nullptr : *patient;

        if (patient != patients.end())
            patients.erase(patient);
    }

    return nullptr;
}

Player* AfflictedFor(Player* bot, std::vector<uint32> const& auras, CureOf cureOf, bool healersNext)
{
    if (!cureOf(bot) || PlayerbotAI::IsTank(bot))
        return nullptr;

    std::vector<Player*> const raid = RaidByGuid(bot);
    std::vector<Player*> patients = raid;
    std::erase_if(patients, [&auras](Player* member) { return !WorthCuring(member, auras); });
    return DealtPatient(bot, raid, std::move(patients), cureOf, false, healersNext);
}

uint32 SaveOf(Player* helper, Player* tank)
{
    std::vector<uint32> saves;
    if (helper->getClass() == CLASS_PRIEST)
        saves = {SPELL_PAIN_SUPPRESSION, SPELL_GUARDIAN_SPIRIT};
    else if (helper->getClass() == CLASS_PALADIN && helper->GetHealthPct() >= SACRIFICE_MIN_PCT)
        saves = {SPELL_HAND_OF_SACRIFICE};

    auto const ready = std::find_if(saves.begin(), saves.end(),
                                    [=](uint32 spellId) {
                                        return helper->HasSpell(spellId) && ReachesFriend(helper, tank, spellId) &&
                                               AiOf(helper)->CanCastSpell(spellId, tank);
                                    });
    return ready == saves.end() ? 0 : *ready;
}

RaidCover CoverOf(Player* helper)
{
    for (RaidCover const cover :
         {RaidCover::DivineHymn, RaidCover::Tranquility, RaidCover::DivineSacrifice, RaidCover::AuraMastery})
        if (ReadyRaidCover(helper, cover))
            return cover;

    return RaidCover::None;
}

bool RaidCoverRuns(Player* member)
{
    for (RaidCover const cover :
         {RaidCover::DivineHymn, RaidCover::Tranquility, RaidCover::DivineSacrifice, RaidCover::AuraMastery})
        if (uint32 const spellId = RaidCoverSpellId(AiOf(member), cover); spellId && member->HasAura(spellId))
            return true;

    return false;
}
}

bool KeepsTotem(Player* shaman, uint8 summonSlot, uint32 spellId, Unit* patient)
{
    Creature* totem = shaman->GetMap()->GetCreature(shaman->m_SummonSlot[summonSlot]);
    return totem && totem->IsAlive() && totem->GetUInt32Value(UNIT_CREATED_BY_SPELL) == spellId &&
           totem->GetExactDist(patient) <= TOTEM_YARDS;
}

bool DropTotem(Player* bot, uint8 barSlot, uint32 spellId)
{
    ActionButton const* button = bot->GetActionButton(barSlot);
    if (!button || button->GetAction() != spellId)
        bot->addActionButton(barSlot, spellId, ACTION_BUTTON_SPELL);

    return AiOf(bot)->CastSpell(spellId, bot);
}

bool CleansingTotemDue(Player* bot, Unit* patient)
{
    return bot->getClass() == CLASS_SHAMAN && bot->HasSpell(SPELL_CLEANSING_TOTEM) &&
           !KeepsTotem(bot, SUMMON_SLOT_TOTEM_WATER, SPELL_CLEANSING_TOTEM, patient) &&
           !KeepsTotem(bot, SUMMON_SLOT_TOTEM_WATER, SPELL_MANA_TIDE_TOTEM, bot);
}

bool DropCleansingTotem(Player* bot) { return DropTotem(bot, TOTEM_BAR_SLOT_WATER, SPELL_CLEANSING_TOTEM); }

Player* PoisonedFor(Player* bot, std::vector<uint32> const& poisons, bool healLowTankFirst)
{
    if (!PoisonCureOf(bot) || PlayerbotAI::IsTank(bot))
        return nullptr;

    std::vector<Player*> const raid = RaidByGuid(bot);
    bool const tankLow = std::any_of(raid.begin(), raid.end(),
                                     [healLowTankFirst](Player* member)
                                     {
                                         return healLowTankFirst && PlayerbotAI::IsTank(member) &&
                                                member->GetHealthPct() < HEAL_TANK_FIRST_PCT;
                                     });

    std::vector<Player*> patients;
    for (Player* member : raid)
        if (WorthCuring(member, poisons) && !member->HasAura(SPELL_ABOLISH_POISON) && !TotemCures(raid, member))
            patients.push_back(member);

    return DealtPatient(bot, raid, std::move(patients), &PoisonCureOf, tankLow);
}

bool CurePoison(Player* bot, Unit* patient) { return patient && AiOf(bot)->CastSpell(PoisonCureOf(bot), patient); }

uint32 DiseaseCure(Player* bot, Player* patient)
{
    uint32 const cure = DiseaseCureOf(bot);
    return cure && ReachesFriend(bot, patient, cure) && AiOf(bot)->CanCastSpell(cure, patient) ? cure : 0;
}

Player* DiseasedFor(Player* bot, std::vector<uint32> const& diseases)
{
    return AfflictedFor(bot, diseases, &DiseaseCureOf, false);
}

bool CureDisease(Player* bot, Unit* patient) { return patient && AiOf(bot)->CastSpell(DiseaseCureOf(bot), patient); }

Player* CursedFor(Player* bot, std::vector<uint32> const& curses, bool healersNext)
{
    return AfflictedFor(bot, curses, &CurseCureOf, healersNext);
}

bool CureCurse(Player* bot, Unit* patient) { return patient && AiOf(bot)->CastSpell(CurseCureOf(bot), patient); }

bool HasOutsideSave(Player* tank)
{
    return tank->HasAura(SPELL_PAIN_SUPPRESSION) || tank->HasAura(SPELL_GUARDIAN_SPIRIT) ||
           tank->HasAura(SPELL_HAND_OF_SACRIFICE);
}

bool TankCovered(Player* tank) { return RunningTankDefensive(tank, true, 0) || HasOutsideSave(tank); }

uint32 TankSaveBy(Player* bot, Player* tank)
{
    if (!tank || HasOutsideSave(tank))
        return 0;

    for (Player* member : LivingRaiders(bot))
        if (uint32 const save = member != tank && IsDutyBot(member) && !PlayerbotAI::IsTank(member) ? SaveOf(member, tank)
                                                                                                    : 0)
            return member == bot ? save : 0;

    return 0;
}

RaidCover LowRaidCover(Player* bot)
{
    std::vector<Player*> const raid = LivingRaiders(bot);
    auto const low = [](Player* member) { return member->GetHealthPct() < RAID_LOW_PCT; };
    if (std::count_if(raid.begin(), raid.end(), low) < RAID_LOW_MEMBERS)
        return RaidCover::None;

    std::vector<Player*> helpers = raid;
    std::erase_if(helpers, [](Player* member) { return !IsDutyBot(member) || PlayerbotAI::IsTank(member); });
    if (std::any_of(helpers.begin(), helpers.end(), &RaidCoverRuns))
        return RaidCover::None;

    auto const owner = std::find_if(helpers.begin(), helpers.end(),
                                    [](Player* member) { return CoverOf(member) != RaidCover::None; });
    return owner != helpers.end() && *owner == bot ? CoverOf(bot) : RaidCover::None;
}

bool CastLowRaidCover(Player* bot)
{
    RaidCover const cover = LowRaidCover(bot);
    if (cover == RaidCover::None || !AiOf(bot)->CastSpell(RaidCoverSpellId(AiOf(bot), cover), bot))
        return false;

    FinishRaidCover(AiOf(bot), cover);
    return true;
}

uint32 ReadyRaidCover(Player* member, RaidCover cover)
{
    if (!IsDutyBot(member) || (cover == RaidCover::DivineSacrifice && !RaidHasDivineGuardian(member)))
        return 0;

    uint32 const spellId = RaidCoverSpellId(AiOf(member), cover);
    bool const ready = spellId && FormAllows(member, spellId) && CanPay(member, spellId) &&
                       AiOf(member)->CanCastSpell(spellId, member);
    return ready ? spellId : 0;
}

bool FormAllows(Player* member, uint32 spellId)
{
    return sSpellMgr->AssertSpellInfo(spellId)->CheckShapeshift(member->GetShapeshiftForm()) == SPELL_CAST_OK;
}

Unit* NovaTarget(Player* bot, std::vector<Creature*> const& adds)
{
    if (bot->getClass() != CLASS_MAGE)
        return nullptr;

    auto const loose = [bot](Creature* add)
    { return bot->GetExactDist2d(add) <= NOVA_REACH && !add->HasUnitState(UNIT_STATE_ROOT); };
    return std::count_if(adds.begin(), adds.end(), loose) >= NOVA_ADDS ? NearestTo(bot, adds, loose) : nullptr;
}
}
