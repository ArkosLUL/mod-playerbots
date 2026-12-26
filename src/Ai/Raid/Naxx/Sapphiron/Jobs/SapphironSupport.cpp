/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SapphironSupport.h"
#include "AreaDefines.h"
#include "BossAuraTriggers.h"
#include "Creature.h"
#include "NaxxSupport.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDefensive.h"
#include "RaidResistAura.h"
#include "SapphironState.h"
#include "ShamanActions.h"
#include <algorithm>
#include <utility>

namespace NaxxSapphiron
{
std::vector<std::string> const OTHER_PALADIN_AURAS = {
    "devotion aura", "retribution aura", "concentration aura", "crusader aura", "sanctity aura",
    "fire resistance aura", "frost resistance aura", "shadow resistance aura"};
std::vector<std::string> const OTHER_FIRE_TOTEMS = {
    "searing totem", "set searing totem", "magma totem", "set magma totem", "flametongue totem",
    "set flametongue totem", "totem of wrath", "set totem of wrath", "fire elemental totem",
    "fire elemental totem melee"};

namespace
{
constexpr uint32 SPELL_LIFE_DRAIN_10 = 28542;
constexpr uint32 SPELL_LIFE_DRAIN_25 = 55665;
constexpr uint32 SPELL_FROST_RESISTANCE_TOTEM = 58745;

uint8 WantsFrost(PlayerbotAI* botAI, uint8 /*previous*/)
{
    return Fighting(botAI->GetBot()) ? RAID_RESIST_FROST : uint8(0);
}

bool WithMastery(PlayerbotAI* /*botAI*/) { return true; }

constexpr RaidResistAuraConfig FROST_AURA{.mapId = MAP_NAXXRAMAS,
                                          .noteKey = "sapphiron.aura",
                                          .wantedSchools = &WantsFrost,
                                          .fireWantsMastery = nullptr,
                                          .frostWantsMastery = &WithMastery};

bool RunsFrostAura(Player* member)
{
    return member->GetAuraOfRankedSpell(SPELL_FROST_RESISTANCE_AURA_RANK_1, member->GetGUID());
}

uint32 RaidSaveOf(Player* member)
{
    if (member->getClass() != CLASS_PALADIN || !IsDutyBot(member))
        return 0;

    PlayerbotAI* memberAI = AiOf(member);
    uint32 const mastery = RunsFrostAura(member) ? RaidCoverSpellId(memberAI, RaidCover::AuraMastery) : 0;
    if (mastery && memberAI->CanCastSpell(mastery, member))
        return mastery;

    uint32 const sacrifice =
        RaidHasDivineGuardian(member) ? RaidCoverSpellId(memberAI, RaidCover::DivineSacrifice) : 0;
    return sacrifice && memberAI->CanCastSpell(sacrifice, member) ? sacrifice : 0;
}
}

Unit* DrainedPatient(Player* bot)
{
    return Fighting(bot) ? CursedFor(bot, {SPELL_LIFE_DRAIN_10, SPELL_LIFE_DRAIN_25}) : nullptr;
}

bool HoldsFrostAura(Player* bot) { return Fighting(bot) && IsRaidResistPaladinHolding(AiOf(bot), FROST_AURA); }

bool FrostAuraDue(Player* bot) { return Fighting(bot) && RaidResistAuraMissing(AiOf(bot), FROST_AURA); }

bool RaiseFrostAura(Player* bot)
{
    char const* aura = RaidResistAuraName(GetRaidResistDuty(AiOf(bot), FROST_AURA));
    return aura && AiOf(bot)->DoSpecificAction(aura, Event(), true);
}

bool IsTotemShaman(Player* bot)
{
    if (!Fighting(bot) || bot->getClass() != CLASS_SHAMAN)
        return false;

    std::vector<Player*> const raid = LivingRaiders(bot);
    if (std::any_of(raid.begin(), raid.end(), [](Player* member)
                    { return member->getClass() == CLASS_PALADIN && (IsDutyBot(member) || RunsFrostAura(member)); }))
        return false;

    return bot == Lowest(
                      raid,
                      [](Player* member)
                      {
                          return member->getClass() == CLASS_SHAMAN && IsDutyBot(member) &&
                                 member->HasSpell(SPELL_FROST_RESISTANCE_TOTEM);
                      },
                      [](Player* member) { return std::make_pair(!PlayerbotAI::IsHeal(member), member->GetGUID()); });
}

bool FrostTotemDue(Player* bot)
{
    return IsTotemShaman(bot) && !KeepsTotem(bot, SUMMON_SLOT_TOTEM_FIRE, SPELL_FROST_RESISTANCE_TOTEM, bot);
}

bool DropFrostTotem(Player* bot) { return DropTotem(bot, TOTEM_BAR_SLOT_FIRE, SPELL_FROST_RESISTANCE_TOTEM); }

uint32 RaidSaveDue(Player* bot)
{
    return Fighting(bot) && SapphironStateOf(bot).raidSaver.Get() == bot->GetGUID() ? RaidSaveOf(bot) : 0;
}

bool CastRaidSave(Player* bot)
{
    uint32 const spellId = RaidSaveDue(bot);
    if (!spellId || !AiOf(bot)->CastSpell(spellId, bot))
        return false;

    FinishRaidCover(AiOf(bot), RaidCover::DivineSacrifice);
    return true;
}

void UpdateRaidSaver(SapphironEncounterState& state, Player* bot)
{
    if (state.phase != SapphironPhase::Bolts || state.blocks.empty() || state.raidSaver.Get())
        return;

    Player* saver = Lowest(LivingRaiders(bot), [](Player* member) { return RaidSaveOf(member) != 0; },
                           [](Player* member) { return std::make_pair(!RunsFrostAura(member), member->GetGUID()); });
    if (saver)
        state.raidSaver = saver->GetGUID();
}
}
