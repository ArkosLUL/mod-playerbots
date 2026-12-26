/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaState.h"

#include "Creature.h"
#include "SindragosaStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Spell.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
constexpr int32 COLD_LANDING_LEAD_MS = 1500;
constexpr uint32 COLD_LANDING_AFTER_MS = 4000;
constexpr uint32 FIRST_LANDING_MS = 8000;
constexpr float LATER_COLD_COVER_PCT = 50.0f;
}

RaidInstanceState<SgState> sgStates;
RaidInstanceState<std::unordered_set<ObjectGuid>> sgRtiChecked;

SgState const* StateOf(PlayerbotAI* botAI, Creature** boss)
{
    Creature* unit = GetSgBoss(botAI);
    if (boss)
        *boss = unit;

    return unit ? sgStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}

SgState const* LiveStateOf(PlayerbotAI* botAI, Creature** boss)
{
    Creature* unit = nullptr;
    SgState const* st = StateOf(botAI, &unit);
    if (boss)
        *boss = unit;

    return st && unit->IsInCombat() ? st : nullptr;
}

SgBotState const* BotOf(SgState const& st, Player* bot)
{
    auto const itr = st.bots.find(bot->GetGUID());
    return itr != st.bots.end() ? &itr->second : nullptr;
}

TombInfo const* FindTomb(SgState const& st, ObjectGuid const& guid)
{
    for (TombInfo const& tomb : st.tombs)
        if (tomb.guid == guid)
            return &tomb;

    return nullptr;
}

TankRole RoleOf(SgState const& st, Player* bot)
{
    auto const itr = st.tank.find(bot->GetGUID());
    return itr != st.tank.end() ? static_cast<TankRole>(itr->second) : TankRole::None;
}

bool OnFlank(SgState const& st, Player* bot)
{
    bool const swapping = st.swapper == bot->GetGUID() && !st.swapMissed;
    return (st.phase == IccSindragosaPhaseId::Ground || st.phase == IccSindragosaPhaseId::Last) &&
           RoleOf(st, bot) == TankRole::Free && !swapping;
}

Position const& RangedStand(SgState const& st)
{
    return st.phase == IccSindragosaPhaseId::Last ? st.stands.lastRaid : st.stands.ranged;
}

Position const& HealerStand(SgState const& st)
{
    return st.phase == IccSindragosaPhaseId::Last ? st.stands.lastRaid : st.stands.healer;
}

Position const& MeleeStand(SgState const& st)
{
    if (st.phase != IccSindragosaPhaseId::Last)
        return st.stands.melee;

    return st.stands.cleaveOpen ? st.stands.lastCleave : st.stands.lastMelee;
}

Position const& HolderHealerStand(SgState const& st)
{
    return st.phase == IccSindragosaPhaseId::Last ? st.stands.lastHolderHealer : st.stands.holderHealer;
}

bool ColdCoverDue(SgState const& st, Player* holder, Creature* boss, uint32 now)
{
    if (!boss->IsInCombat() || st.phase != IccSindragosaPhaseId::Ground ||
        (st.landings && holder->GetHealthPct() >= LATER_COLD_COVER_PCT))
        return false;

    if (Spell* cold = ColdCast(boss))
        return cold->GetCastTimeRemaining() <= COLD_LANDING_LEAD_MS;

    return st.coldEndMs && getMSTimeDiff(st.coldEndMs, now) < COLD_LANDING_AFTER_MS;
}

bool FirstLanding(SgState const& st, uint32 now)
{
    return st.phase == IccSindragosaPhaseId::Ground && st.landings == 1 &&
           getMSTimeDiff(st.landMs, now) < FIRST_LANDING_MS;
}

namespace
{
SgBotState* MutableBotOf(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    SgState* st = GetSgBoss(botAI) ? sgStates.Find(bot->GetInstanceId()) : nullptr;
    if (!st)
        return nullptr;

    auto const itr = st->bots.find(bot->GetGUID());
    return itr != st->bots.end() ? &itr->second : nullptr;
}
}

void NoteSgSwapTaunt(PlayerbotAI* botAI)
{
    Creature* boss = GetSgBoss(botAI);
    SgState* st = boss && boss->IsInCombat() ? sgStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
    if (!st || st->swapper != botAI->GetBot()->GetGUID())
        return;

    st->swapTaunted = true;
    st->swapTauntMs = getMSTime();
    st->swappedBreath = st->swapBreath;
}

void NoteSgLeapFailed(PlayerbotAI* botAI)
{
    if (SgBotState* bs = MutableBotOf(botAI))
        bs->coldLeapFailed = true;
}

void NoteSgHealAhead(PlayerbotAI* botAI, PredictiveHealing::HealAhead const& plan)
{
    if (SgState* st = sgStates.Find(botAI->GetBot()->GetInstanceId()))
        PredictiveHealing::NoteAheadCast(st->prediction, botAI->GetBot(), plan);
}

void NoteSgSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer const& answer)
{
    if (SgState* st = sgStates.Find(botAI->GetBot()->GetInstanceId()))
        PredictiveHealing::NoteSpikeCast(st->prediction, botAI->GetBot(), answer);
}

void SetSgWalkBooked(PlayerbotAI* botAI, Position const& spot)
{
    if (SgBotState* bs = MutableBotOf(botAI))
        bs->booked = spot;
}

bool GetSgWalkBooked(PlayerbotAI* botAI, Position& spot)
{
    SgState const* st = StateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    if (!bs)
        return false;

    spot = bs->booked;
    return true;
}
}
