/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DogsDefensives.h"

#include <algorithm>

#include "Creature.h"
#include "DogsCommon.h"
#include "ICCSeams.h"
#include "Playerbots.h"
#include "RaidTankDefensive.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccDogs
{
uint32 GetDogsTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    Creature* dog = GetDogsBoss(botAI);
    Player* bot = botAI->GetBot();
    if (!dog || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return 0;

    bool const window =
        bot->GetHealthPct() < DOGS_TANK_DEFENSIVE_PCT || (dog->GetVictim() == bot && CastingDecimate(dog));
    if (!window)
    {
        if (noteKind)
            NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    return NextTankDefensive(botAI, bot, noteKind, true);
}

bool IsDogsTankDefensiveHeld(PlayerbotAI* botAI)
{
    return IsDogsLive(botAI) && botAI->GetBot()->GetHealthPct() >= DOGS_TANK_LAST_RESORT_PCT;
}

bool GetDogsDecimateHit(PlayerbotAI* botAI, RaidPredictedHit& hit)
{
    Creature* dog = GetDogsBoss(botAI);
    Aura const* stun = dog ? dog->GetAura(SPELL_DOGS_DECIMATE) : nullptr;
    if (!stun)
        return false;

    uint32 const now = getMSTime();
    int32 const since = std::max(stun->GetMaxDuration() - stun->GetDuration(), 0);
    hit = RaidPredictedHit();
    hit.startMs = now - static_cast<uint32>(since);
    hit.durationMs = DOGS_DECIMATE_HIT_MS;
    hit.school = SPELL_SCHOOL_MASK_NORMAL;

    if (dog->GetEntry() == NPC_STINKY)
    {
        SpellInfo const* tick =
            sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_DOGS_PLAGUE_STENCH_TICK, dog));
        if (tick)
        {
            SpellEffectInfo const& effect = tick->Effects[EFFECT_0];
            hit.damage = 2 * static_cast<uint32>(std::max(effect.BasePoints + (effect.DieSides + 1) / 2, 0));
            hit.school = SPELL_SCHOOL_MASK_NATURE;
        }
    }

    return true;
}

RaidCover GetDogsDecimateCover(PlayerbotAI* botAI)
{
    if (!IsDogsLive(botAI))
        return RaidCover::None;

    RaidPredictedHit hit;
    bool const hits = GetDogsDecimateHit(botAI, hit);
    RaidCover const cover = GetRaidCover(botAI, ICC_DEFENSIVE_SCOPE, hits ? &hit : nullptr);
    return cover == RaidCover::AntiMagicZone && hit.school == SPELL_SCHOOL_MASK_NORMAL ? RaidCover::None : cover;
}
}
