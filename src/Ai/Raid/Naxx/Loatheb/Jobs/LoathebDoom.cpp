/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LoathebDoom.h"
#include "AreaDefines.h"
#include "EncounterHelpers.h"
#include "LoathebState.h"
#include "NaxxSpellIds.h"
#include "NaxxSupport.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidResistAura.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include <algorithm>
#include <utility>

namespace NaxxLoatheb
{
std::vector<std::string> const DOOM_COVERS = {"aura mastery", "divine sacrifice", "anti magic zone"};
std::vector<std::string> const OTHER_PALADIN_AURAS = {
    "devotion aura",         "retribution aura", "concentration aura", "crusader aura", "sanctity aura",
    "fire resistance aura",  "frost resistance aura"};

namespace
{
constexpr uint32 SPELL_DOOM_10 = 29204;
constexpr uint32 SPELL_DOOM_25 = 55052;
constexpr uint32 SPELL_ICE_BLOCK = 45438;

constexpr uint32 DOOM_LANDS_MS = 10000;
constexpr uint32 DOOM_COVER_MS = 2500;
constexpr uint32 SAME_DOOM_MS = 5000;
constexpr uint32 FAST_DOOM = 7;
constexpr float ESCAPE_PCT = 60.0f;

uint8 WantsShadow(PlayerbotAI* botAI, uint8 /*previous*/)
{
    std::vector<Player*> const raid = Raiders(botAI->GetBot());
    bool const priest =
        std::any_of(raid.begin(), raid.end(), [](Player* member) { return member->getClass() == CLASS_PRIEST; });
    return Fighting(botAI->GetBot()) && !priest ? RAID_RESIST_SHADOW : uint8(0);
}

bool WithMastery(PlayerbotAI* /*botAI*/) { return true; }

constexpr RaidResistAuraConfig SHADOW_AURA{.mapId = MAP_NAXXRAMAS,
                                           .noteKey = "loatheb.aura",
                                           .wantedSchools = &WantsShadow,
                                           .fireWantsMastery = nullptr,
                                           .shadowWantsMastery = &WithMastery};

bool Doomed(Player* player) { return NaxxSpellIds::HasAnyAura(player, {SPELL_DOOM_10, SPELL_DOOM_25}); }

RaidCover CoverOf(Player* member)
{
    if (ReadyRaidCover(member, RaidCover::DivineSacrifice))
        return RaidCover::DivineSacrifice;
    if (ReadyRaidCover(member, RaidCover::AuraMastery) && HoldsShadowAura(member))
        return RaidCover::AuraMastery;

    return ReadyRaidCover(member, RaidCover::AntiMagicZone) ? RaidCover::AntiMagicZone : RaidCover::None;
}
}

bool HoldsShadowAura(Player* bot) { return Fighting(bot) && IsRaidResistPaladinHolding(AiOf(bot), SHADOW_AURA); }

bool ShadowAuraDue(Player* bot) { return Fighting(bot) && RaidResistAuraMissing(AiOf(bot), SHADOW_AURA); }

bool RaiseShadowAura(Player* bot)
{
    char const* aura = RaidResistAuraName(GetRaidResistDuty(AiOf(bot), SHADOW_AURA));
    return aura && AiOf(bot)->DoSpecificAction(aura, Event(), true);
}

uint32 DoomEscape(Player* bot, char const* note)
{
    bool const due = Fighting(bot) && LoathebStateOf(bot).dooms.Get() >= FAST_DOOM && !PlayerbotAI::IsTank(bot) &&
                     bot->GetHealthPct() < ESCAPE_PCT && Doomed(bot);
    uint32 const spellId = due ? EncounterHelpers::GetSelfImmunitySpell(bot) : 0;
    if (!spellId || !AiOf(bot)->CanCastSpell(spellId, bot))
        return 0;

    if (note)
        NoteDerived(bot, note, sSpellMgr->AssertSpellInfo(spellId)->SpellName[0]);
    return spellId;
}

void LeaveIceBlock(Player* bot)
{
    if (LoathebStateOf(bot).dooms.Get() >= FAST_DOOM && bot->HasAura(SPELL_ICE_BLOCK) && !Doomed(bot))
        bot->RemoveAurasDueToSpell(SPELL_ICE_BLOCK);
}

bool DoomSaveDue(Player* bot)
{
    return Fighting(bot) && LoathebStateOf(bot).doomSaver.Get() == bot->GetGUID() && CoverOf(bot) != RaidCover::None;
}

bool CastDoomSave(Player* bot)
{
    RaidCover const cover = DoomSaveDue(bot) ? CoverOf(bot) : RaidCover::None;
    if (cover == RaidCover::None || !AiOf(bot)->CastSpell(RaidCoverSpellId(AiOf(bot), cover), bot))
        return false;

    FinishRaidCover(AiOf(bot), cover);
    return true;
}

void UpdateDoom(LoathebEncounterState& state, Player* bot, uint32 now)
{
    std::vector<Player*> const raid = LivingRaiders(bot);
    for (Player* member : raid)
    {
        std::optional<uint32> const since = AuraSince(member, {SPELL_DOOM_10, SPELL_DOOM_25}, now);
        if (!since)
            continue;
        if (!state.dooms.Get() || getMSTimeDiff(state.doomMs, *since) > SAME_DOOM_MS)
        {
            state.doomMs = *since;
            state.dooms = state.dooms.Get() + 1;
        }
        break;
    }

    uint32 const sinceMs = getMSTimeDiff(state.doomMs, now);
    if (state.dooms.Get() < FAST_DOOM || sinceMs >= DOOM_LANDS_MS)
    {
        state.doomSaver = ObjectGuid::Empty;
        return;
    }
    if (sinceMs + DOOM_COVER_MS < DOOM_LANDS_MS || state.savedDoom == state.dooms.Get())
        return;

    Player* saver = Lowest(raid, [](Player* member) { return CoverOf(member) != RaidCover::None; },
                           [](Player* member) { return std::make_pair(CoverOf(member), member->GetGUID()); });
    if (!saver)
        return;

    state.doomSaver = saver->GetGUID();
    state.savedDoom = state.dooms.Get();
}
}
