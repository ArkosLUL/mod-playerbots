/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JaraxxusDefensives.h"

#include <algorithm>

#include "JaraxxusCasts.h"
#include "JaraxxusWalks.h"
#include "ObjectAccessor.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace ToCJaraxxus
{
namespace
{
constexpr uint32 SPELL_BURNING_INFERNO = 66242;

constexpr uint32 INFERNO_TICKS = 5;
constexpr int32 INFERNO_LEAD_MS = 2000;
constexpr float NETHER_POWER_PER_STACK = 0.2f;
constexpr float CARRIER_DEFENSIVE_PCT = 50.0f;

struct Inferno
{
    bool running = false;
    std::optional<RaidPredictedHit> hit;
};

uint32 MsLeft(Aura const* aura) { return static_cast<uint32>(std::max(aura->GetDuration(), 0)); }

uint32 DamageLeft(Aura const* aura)
{
    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
    {
        AuraEffect const* effect = aura->GetEffect(i);
        if (effect && effect->GetAuraType() == SPELL_AURA_PERIODIC_DAMAGE)
            return static_cast<uint32>(
                std::max(effect->GetAmount(), 0) *
                std::max(effect->GetTotalTicks() - static_cast<int32>(effect->GetTickNumber()), 0));
    }

    return 0;
}

uint32 TickDamageOf(uint32 spellId)
{
    if (SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId))
        for (SpellEffectInfo const& effect : info->Effects)
            if (effect.ApplyAuraName == SPELL_AURA_PERIODIC_DAMAGE)
                return static_cast<uint32>(std::max(effect.BasePoints + (effect.DieSides + 1) / 2, 0));

    return 0;
}

bool CannotChannel(Player* player) { return IsKissed(player) || FlameRoleOf(player) != FlameRole::None; }

RaidPredictedHit FireHit(uint32 startMs, uint32 durationMs, uint32 damage)
{
    RaidPredictedHit hit;
    hit.startMs = startMs;
    hit.durationMs = durationMs;
    hit.damage = damage;
    hit.school = SPELL_SCHOOL_MASK_FIRE;
    return hit;
}

RaidPredictedHit InfernoHit(uint32 castMs, uint32 damage)
{
    RaidPredictedHit hit = FireHit(castMs + IN_MILLISECONDS, (INFERNO_TICKS - 1) * IN_MILLISECONDS, damage);
    hit.noChannel = &CannotChannel;
    return hit;
}

RaidPredictedHit RunningHit(Aura const* inferno)
{
    uint32 const elapsed = static_cast<uint32>(std::max(inferno->GetMaxDuration() - inferno->GetDuration(), 0));
    return InfernoHit(getMSTime() - elapsed, DamageLeft(inferno));
}

Inferno InfernoOf(Player* bot)
{
    thread_local ToCGroupMemo<Inferno> memo;
    return memo.Get(
        bot,
        [bot](Inferno& inferno)
        {
            for (Player* member : ToCFighters(bot))
                if (Aura const* running = ToCAura(member, SPELL_BURNING_INFERNO))
                {
                    inferno = {true, RunningHit(running)};
                    return;
                }

            Player* target = IncinerateTarget(bot);
            Aura const* incinerate = ToCAura(target, SPELL_INCINERATE_FLESH);
            if (!incinerate || incinerate->GetDuration() > INFERNO_LEAD_MS || !AbsorbLeft(target))
                return;

            uint32 const tick = TickDamageOf(sSpellMgr->GetSpellIdForDifficulty(SPELL_BURNING_INFERNO, bot));
            float const power = 1.0f + NETHER_POWER_PER_STACK * static_cast<float>(NetherPowerStacks(bot));
            inferno.hit = InfernoHit(getMSTime() + MsLeft(incinerate),
                                     static_cast<uint32>(tick * INFERNO_TICKS * power));
        });
}

std::optional<RaidPredictedHit> PersonalHit(Player* bot)
{
    if (!bot->IsAlive())
        return std::nullopt;

    if (Aura const* own = ToCAura(bot, SPELL_BURNING_INFERNO))
        return RunningHit(own);

    Inferno const inferno = InfernoOf(bot);
    if (inferno.hit && !inferno.running)
        return inferno.hit;

    if (bot->GetHealthPct() >= CARRIER_DEFENSIVE_PCT)
        return std::nullopt;

    if (Aura const* trail = ToCAura(bot, SPELL_LEGION_FLAME_TRAIL))
        return FireHit(getMSTime(), MsLeft(trail), DamageLeft(trail));

    Aura const* warning = ToCAura(bot, SPELL_LEGION_FLAME);
    if (!warning)
        return std::nullopt;

    uint32 const trailId = sSpellMgr->GetSpellIdForDifficulty(SPELL_LEGION_FLAME_TRAIL, bot);
    SpellInfo const* info = sSpellMgr->GetSpellInfo(trailId);
    uint32 const ticks = info ? static_cast<uint32>(std::max(info->GetMaxDuration(), 0)) / IN_MILLISECONDS : 0;
    return FireHit(getMSTime() + MsLeft(warning) + IN_MILLISECONDS, ticks > 1 ? (ticks - 1) * IN_MILLISECONDS : 0,
                   TickDamageOf(trailId) * ticks);
}

bool IsPinned(Player* member)
{
    if (!member->HasUnitState(UNIT_STATE_CASTING) || !AiOf(member))
        return false;

    return IsKissed(member) || IsFlameCarrier(member) ||
           (InfernoOf(member).hit && DueRaidCover(member) != RaidCover::None);
}

GuidVector const& PinnedCasters(Player* bot)
{
    thread_local ToCGroupMemo<GuidVector> memo;
    return memo.Get(bot,
                    [bot](GuidVector& pinned)
                    {
                        for (Player* member : ToCFighters(bot))
                            if (IsPinned(member))
                                pinned.push_back(member->GetGUID());
                    });
}
}

RaidCover DueRaidCover(Player* bot)
{
    Inferno const inferno = InfernoOf(bot);
    return GetRaidCover(AiOf(bot), TOC_DEFENSIVE_SCOPE, inferno.hit ? &*inferno.hit : nullptr);
}

bool CastRaidCover(Player* bot)
{
    PlayerbotAI* botAI = AiOf(bot);
    RaidCover const cover = DueRaidCover(bot);
    uint32 const spellId = RaidCoverSpellId(botAI, cover);
    if (!spellId)
        return false;

    bot->InterruptNonMeleeSpells(false);
    if (IsRaidCoverChannel(cover) && bot->isMoving())
        bot->StopMoving();

    if (!botAI->CastSpell(spellId, bot))
        return false;

    FinishRaidCover(botAI, cover);
    return true;
}

RaidPersonalPick DuePersonal(Player* bot)
{
    std::optional<RaidPredictedHit> const hit = PersonalHit(bot);
    return GetRaidPersonalDefensive(AiOf(bot), TOC_DEFENSIVE_SCOPE, hit ? &*hit : nullptr);
}

bool CastPersonal(Player* bot) { return PressToCDefensive(bot, DuePersonal(bot)); }

bool AnyPinnedCaster(Player* bot) { return !PinnedCasters(bot).empty(); }

bool ReleasePinnedCasters(Player* bot)
{
    for (ObjectGuid const& guid : PinnedCasters(bot))
        if (Player* caster = ObjectAccessor::GetPlayer(*bot, guid))
            AiOf(caster)->RequestSpellInterrupt();

    return false;
}

bool SavesRaidCover(Player* bot)
{
    Inferno const inferno = InfernoOf(bot);
    return inferno.hit && RaidHitLeadIn(*inferno.hit);
}

bool TakesMagicHit(Player* bot) { return IsFlameCarrier(bot) || InfernoOf(bot).hit; }
}
