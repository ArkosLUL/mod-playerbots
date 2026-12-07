/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MarrowgarDefensives.h"

#include <algorithm>
#include <cmath>

#include "Creature.h"
#include "MarrowgarState.h"
#include "ICCSeams.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "RaidTankDefensive.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccMarrowgar
{
namespace
{
bool HoldsAnchor(Player* player)
{
    LmState const* state = LmStateOf(player);
    return state && AnchorOf(*state, player->GetGUID()) != 0;
}

LmState const* TankDutyState(Player* bot, PlayerbotAI* botAI)
{
    if (!bot || !bot->IsAlive())
        return nullptr;

    Creature* boss = GetLmBoss(botAI);
    LmState const* state = boss ? LiveState(botAI) : nullptr;
    if (!state)
        return nullptr;

    uint8 const duty = DutyOf(*state, bot->GetGUID());
    return duty == static_cast<uint8>(IccLmDuty::MainTank) || duty == static_cast<uint8>(IccLmDuty::OffTank)
               ? state
               : nullptr;
}
}

bool IsLmTankStanceDue(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return bot && bot->getClass() == CLASS_WARRIOR && bot->GetShapeshiftForm() != FORM_DEFENSIVESTANCE &&
           TankDutyState(bot, botAI) && botAI->CanCastSpell("defensive stance", bot);
}

uint32 GetLmTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    LmState const* state = TankDutyState(bot, botAI);
    if (!state)
        return 0;

    uint32 const now = getMSTime();
    auto const spent = state->defensiveWindow.find(bot->GetGUID());
    bool const windowOpen =
        InSliceWindow(*state, now) && (spent == state->defensiveWindow.end() || spent->second != state->sliceWindow);
    bool const emergency = SlicingNow(*state, now) && bot->GetHealthPct() < LM_TANK_DEFENSIVE_PCT;
    if (!windowOpen && !emergency)
    {
        if (noteKind && RaidObs::Active())
            RaidObs::NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    return NextTankDefensive(botAI, bot, noteKind, true);
}

bool IsLmTankDefensiveHeld(PlayerbotAI* botAI)
{
    return IsLmLive(botAI) && botAI->GetBot()->GetHealthPct() >= LM_TANK_LAST_RESORT_PCT;
}

bool GetLmStormHit(PlayerbotAI* botAI, RaidPredictedHit& hit)
{
    Creature* boss = GetLmBoss(botAI);
    LmState const* state = boss ? LiveState(botAI) : nullptr;
    Aura const* storm = state && state->stormArmed ? boss->GetAura(SPELL_LM_BONE_STORM) : nullptr;
    SpellInfo const* tick =
        storm ? sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_LM_BONE_STORM_HIT, boss)) : nullptr;
    if (!tick || storm->GetDuration() < 0)
        return false;

    uint32 const windowMs = LM_STORM_TICK_MS * LM_STORM_WINDOW_TICKS;
    uint32 const now = getMSTime();
    uint32 const firstTick = state->stormStartMs + LM_STORM_TICK_MS;
    int32 const past = static_cast<int32>(now - firstTick) - static_cast<int32>(RAID_COVER_WINDOW_LATE_MS);
    uint32 const index = past <= 0 ? 0 : (static_cast<uint32>(past) + windowMs - 1) / windowMs;
    uint32 const start = firstTick + index * windowMs;
    if (UntilMs(start, now) > static_cast<int32>(2 * RAID_COVER_WINDOW_LEAD_MS))
        return false;

    uint32 const end = now + static_cast<uint32>(storm->GetDuration());
    uint32 ticks = 0;
    while (ticks < LM_STORM_WINDOW_TICKS && UntilMs(end, start + ticks * LM_STORM_TICK_MS) > 0)
        ++ticks;

    if (!ticks)
        return false;

    SpellEffectInfo const& effect = tick->Effects[EFFECT_0];
    int32 const perTick = std::max(effect.BasePoints + (effect.DieSides + 1) / 2, 0);
    float const divisor = std::max(std::sqrt(std::max(LM_STORM_RAID_DISTANCE - 9.0f, 0.0f)), 1.0f);

    hit = RaidPredictedHit();
    hit.startMs = start;
    hit.durationMs = (ticks - 1) * LM_STORM_TICK_MS;
    hit.damage = static_cast<uint32>(static_cast<float>(perTick * static_cast<int32>(ticks)) / divisor);
    hit.school = SPELL_SCHOOL_MASK_NORMAL;
    hit.noChannel = &HoldsAnchor;
    return true;
}

RaidCover GetLmStormCover(PlayerbotAI* botAI)
{
    RaidPredictedHit hit;
    RaidCover const cover = GetRaidCover(botAI, ICC_DEFENSIVE_SCOPE, GetLmStormHit(botAI, hit) ? &hit : nullptr);
    return cover == RaidCover::AntiMagicZone ? RaidCover::None : cover;
}

bool IsLmStormCoverHeld(PlayerbotAI* botAI)
{
    RaidPredictedHit hit;
    return GetLmStormHit(botAI, hit) && RaidHitLeadIn(hit);
}
}
