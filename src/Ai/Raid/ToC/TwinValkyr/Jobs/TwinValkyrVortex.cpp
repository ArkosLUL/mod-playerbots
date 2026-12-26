/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrVortex.h"

#include <algorithm>

#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace ToCTwinValkyr
{
namespace
{
constexpr uint32 VORTEX_SPARE_MS = 1500;

Spell* RunningVortex(Player* bot)
{
    TwinColour const colour = FightOf(bot).vortex;
    return RunningSpell(TwinOf(bot, colour), KitOf(colour).vortex);
}

std::optional<RaidPredictedHit> VortexHit(Player* bot)
{
    TwinView const& view = ViewOf(bot);
    Spell* spell = view.held != view.fight->vortex ? RunningVortex(bot) : nullptr;
    if (!spell)
        return std::nullopt;

    SpellInfo const* info = spell->GetSpellInfo();
    SpellEffectInfo const& periodic = info->Effects[EFFECT_0];
    int32 const period = periodic.Amplitude;
    int32 const channelMs = info->GetDuration();
    SpellInfo const* tick =
        sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(periodic.TriggerSpell, spell->GetCaster()));
    if (period <= 0 || channelMs < period || !tick)
        return std::nullopt;

    uint32 const ticks = static_cast<uint32>(channelMs / period);
    uint32 const perTick = static_cast<uint32>(
        std::max(tick->Effects[EFFECT_0].BasePoints + (tick->Effects[EFFECT_0].DieSides + 1) / 2, 0));

    uint32 const now = getMSTime();
    int32 const left = std::max(spell->GetCastTimeRemaining(), 0);
    uint32 channelStart = now + static_cast<uint32>(left);
    uint32 ticksLeft = ticks;
    if (spell->getState() != SPELL_STATE_PREPARING)
    {
        int32 const elapsed = std::max(channelMs - left, 0);
        channelStart = now - static_cast<uint32>(elapsed);
        ticksLeft -= std::min(ticks, static_cast<uint32>(elapsed / period));
    }

    RaidPredictedHit hit;
    hit.startMs = channelStart + static_cast<uint32>(period);
    hit.durationMs = (ticks - 1) * static_cast<uint32>(period);
    hit.damage = perTick * ticksLeft;
    hit.school = info->GetSchoolMask();
    return hit;
}
}

Spell* RunningSpell(Creature* twin, uint32 spellId)
{
    return twin ? twin->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(spellId, twin)) : nullptr;
}

bool VortexWalkFits(Player* bot, float walk)
{
    Spell* spell = RunningVortex(bot);
    if (!spell || spell->getState() != SPELL_STATE_PREPARING)
        return false;

    uint32 const walkMs = static_cast<uint32>(walk / std::max(bot->GetSpeed(MOVE_RUN), 1.0f) * IN_MILLISECONDS);
    return walkMs + VORTEX_SPARE_MS <= static_cast<uint32>(std::max(spell->GetCastTimeRemaining(), 0));
}

RaidPersonalPick VortexDefensive(Player* bot)
{
    std::optional<RaidPredictedHit> const hit = VortexHit(bot);
    return GetRaidPersonalDefensive(AiOf(bot), TOC_DEFENSIVE_SCOPE, hit ? &*hit : nullptr);
}

bool CastVortexDefensive(Player* bot) { return PressToCDefensive(bot, VortexDefensive(bot)); }
}
