/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingLust.h"
#include "Creature.h"
#include "LichKingClock.h"
#include "LichKingInfest.h"
#include "LichKingValkyrs.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "Timer.h"
#include <algorithm>
#include <cmath>
#include <iterator>
#include <vector>

namespace IccLichKing
{
namespace
{
enum LkLust : uint8
{
    LUST_HELD,
    LUST_AT_THE_PULL,
    LUST_IN_PLACE,
    LUST_LAST_CHANCE,
    LUST_KEPT,
    LUST_IN_WAVE,
    LUST_LET_GO
};

constexpr uint32 LUST_SPELLS[] = {2825, 32182};
constexpr uint32 LUST_SPENT[] = {57723, 57724};
constexpr uint32 PULL_LUST_MS = 120000;
constexpr uint32 SECOND_WINTER_MS = 70000;
constexpr uint32 FIRST_TRIP_MS = 7000;
constexpr uint32 TRIP_MS = 48500;
constexpr uint32 AFTER_RETURN_MS = 15000;
constexpr uint32 SPIRIT_WAIT_MS = 22000;
constexpr uint32 CROSSING_MS = 12000;
constexpr uint32 LUST_FITS_MS = 20000;
constexpr float FREE_SHARE = 0.75f;
constexpr uint32 PACE_READ_MS = 90000;
constexpr uint32 LUST_SHAMBLING = 4;
constexpr float CARRY_SECONDS = 21.0f;
constexpr size_t CARRIERS_25 = 3;
constexpr size_t CARRIERS_10 = 1;
constexpr uint8 LUST_WAVE = 2;
constexpr int LATE_WAVE_DEALERS = 14;

uint32 LeftMs(uint32 at, uint32 now) { return static_cast<uint32>(std::max(0, static_cast<int32>(at - now))); }

bool IsDealer(Player* member) { return !IsLkTankPlayer(member) && !IsLkHealer(member); }

bool HasLust(Player* member)
{
    return std::any_of(std::begin(LUST_SPELLS), std::end(LUST_SPELLS),
                       [member](uint32 spellId) { return member->HasAura(spellId); });
}

uint32 SpentLeftMs(Player* member)
{
    uint32 left = 0;
    for (uint32 const spellId : LUST_SPENT)
        if (Aura const* spent = member->GetAura(spellId))
            left = std::max(left, static_cast<uint32>(std::max(0, spent->GetDuration())));

    return left;
}

uint32 RaidSpentLeftMs(std::vector<Player*> const& members)
{
    std::vector<uint32> left;
    for (Player* member : members)
        if (member->IsAlive() && IsDealer(member))
            left.push_back(SpentLeftMs(member));

    if (left.empty())
        return 0;

    std::sort(left.begin(), left.end());
    return left[static_cast<size_t>(std::ceil(static_cast<float>(left.size()) * FREE_SHARE)) - 1];
}

uint32 PlaceOpensInMs(LkState const& st, Player* bot, uint32 now)
{
    uint32 const trip = st.heroic ? FIRST_TRIP_MS + TRIP_MS + AFTER_RETURN_MS : 0;
    if (st.phase == IccLichKingPhaseId::Two)
        return SECOND_WINTER_MS + trip;

    if (st.phase == IccLichKingPhaseId::Winter2)
        return LeftMs(st.winterMs + SECOND_WINTER_MS + trip, now);

    if (st.phase == IccLichKingPhaseId::Frostmourne)
        return LeftMs(st.harvestMs + TRIP_MS + AFTER_RETURN_MS, now);

    bool const away = st.heroic && st.harvestMs && static_cast<int32>(st.returnMs - st.harvestMs) < 0;
    if (away && getMSTimeDiff(st.harvestMs, now) < TRIP_MS)
        return LeftMs(st.harvestMs + TRIP_MS + AFTER_RETURN_MS, now);

    uint32 const harvestAtMs = st.heroic ? LkHarvestAtMs(st) : 0;
    if (harvestAtMs && LeftMs(harvestAtMs, now) < LUST_FITS_MS)
        return LeftMs(harvestAtMs, now) + TRIP_MS + AFTER_RETURN_MS;

    uint32 wait = st.returnMs ? LeftMs(st.returnMs + AFTER_RETURN_MS, now) : 0;
    LateState const* late = LateStateIn(bot->GetInstanceId());
    if (late && late->vileCastMs)
        wait = std::max(wait, LeftMs(late->vileCastMs + CROSSING_MS, now));

    if (!st.spirits.empty())
        wait = std::max(wait, LeftMs((st.returnMs ? st.returnMs : st.quakeMs) + SPIRIT_WAIT_MS, now));

    return wait;
}

float BaseHealth(CreatureTemplate const* info)
{
    CreatureBaseStats const* stats = info ? sObjectMgr->GetCreatureBaseStats(info->maxlevel, info->unit_class) : nullptr;
    return stats ? static_cast<float>(stats->GenerateHealth(info)) : 0.0f;
}

float ValkyrHealth(Creature* boss)
{
    CreatureTemplate const* info = sObjectMgr->GetCreatureTemplate(NPC_LK_VALKYR);
    uint8 const mode = boss->GetMap()->GetSpawnMode();
    if (info && mode && info->DifficultyEntry[mode - 1])
        info = sObjectMgr->GetCreatureTemplate(info->DifficultyEntry[mode - 1]);

    float const his = BaseHealth(boss->GetCreatureTemplate());
    return his > 0.0f ? BaseHealth(info) * static_cast<float>(boss->GetMaxHealth()) / his : 0.0f;
}

bool WaveNeedsLust(LkState const& st, Creature* boss, std::vector<Player*> const& members)
{
    float const carriers = static_cast<float>(boss->GetMap()->Is25ManRaid() ? CARRIERS_25 : CARRIERS_10);
    float const share = st.heroic ? 1.0f - HEROIC_DROP_PCT / 100.0f : 1.0f;
    float const dealers = static_cast<float>(std::count_if(members.begin(), members.end(), &IsDealer));
    return carriers * share * ValkyrHealth(boss) > dealers * DEALER_DPS * CARRY_SECONDS;
}

bool PaceNeedsLust(LkState const& st, Creature* boss, uint32 now)
{
    return getMSTimeDiff(st.pullMs, now) >= PACE_READ_MS &&
           SeventyInMs(st, boss->GetHealthPct(), now) >= ShamblingSeenInMs(st, LUST_SHAMBLING, now);
}

bool WaveLustDue(LkState const& st, Player* bot, std::vector<Player*> const& members)
{
    LateState const* late = LateStateIn(bot->GetInstanceId());
    if (!st.lustForWave || st.lustSpent || st.phase != IccLichKingPhaseId::Two || !late || !late->focus.Get() ||
        late->push)
        return false;

    return late->valkyrWave == LUST_WAVE ||
           (late->valkyrWave > LUST_WAVE &&
            std::count_if(members.begin(), members.end(), &IsDealer) >= LATE_WAVE_DEALERS);
}

LkLust JudgeLust(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    st.lustAtMs = 0;
    uint32 const since = getMSTimeDiff(st.pullMs, now);
    if (st.phase == IccLichKingPhaseId::One)
    {
        if (st.lustSpent)
            return LUST_HELD;

        if (!st.lustForWave)
            return since <= PULL_LUST_MS ? LUST_AT_THE_PULL : LUST_HELD;

        return st.lust.Get() == LUST_LET_GO || PaceNeedsLust(st, boss, now) ? LUST_LET_GO : LUST_KEPT;
    }

    if (st.phase == IccLichKingPhaseId::Winter1 || st.phase == IccLichKingPhaseId::Outro)
        return LUST_HELD;

    if (WaveLustDue(st, bot, members))
        return LUST_IN_WAVE;

    uint32 const spent = RaidSpentLeftMs(members);
    uint32 const opens = PlaceOpensInMs(st, bot, now);
    if (!spent && !opens && st.phase == IccLichKingPhaseId::Three)
        return LUST_IN_PLACE;

    if (!spent && (st.phase == IccLichKingPhaseId::Two || st.phase == IccLichKingPhaseId::Three) &&
        since + opens + LUST_FITS_MS > BERSERK_MS)
        return LUST_LAST_CHANCE;

    if (st.phase != IccLichKingPhaseId::Two)
        st.lustAtMs = now + std::max(spent, opens);

    return LUST_HELD;
}

bool WillLust(Player* member, uint32 inMs)
{
    return IsLkDutyBot(member) && member->getClass() == CLASS_SHAMAN && member->IsAlive() &&
           std::any_of(std::begin(LUST_SPELLS), std::end(LUST_SPELLS),
                       [member, inMs](uint32 spellId)
                       {
                           return member->HasSpell(spellId) &&
                                  member->GetSpellHistory()->GetRemainingCooldown(spellId) <= inMs;
                       });
}

bool CanLust(Player* member)
{
    return IsLkDutyBot(member) && member->getClass() == CLASS_SHAMAN && !UnableToAct(member) &&
           !SpentLeftMs(member) &&
           std::any_of(std::begin(LUST_SPELLS), std::end(LUST_SPELLS),
                       [member](uint32 spellId) { return KnownReady(member, spellId) != nullptr; });
}
}

void UpdateLust(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    if (!st.pullMs)
        return;

    if (!st.lustJudged)
    {
        st.lustJudged = true;
        st.lustForWave = WaveNeedsLust(st, boss, members);
    }

    st.lustSpent = st.lustSpent || std::any_of(members.begin(), members.end(), &HasLust);
    LkLust const place = JudgeLust(st, bot, boss, members, now);
    st.lust = static_cast<uint8>(place);
    if (st.lustAtMs && std::none_of(members.begin(), members.end(), [&st, now](Player* member)
                                    { return WillLust(member, LeftMs(st.lustAtMs, now)); }))
        st.lustAtMs = 0;

    Player* best = nullptr;
    if (place == LUST_IN_PLACE || place == LUST_LAST_CHANCE || place == LUST_IN_WAVE)
        for (Player* member : members)
            if (CanLust(member) && (!best || member->GetGUID() < best->GetGUID()))
                best = member;

    st.lustBy = best ? best->GetGUID() : ObjectGuid::Empty;
}

bool IsLkLustAtThePull(LkState const& st)
{
    return st.lust.Get() == LUST_AT_THE_PULL || st.lust.Get() == LUST_LET_GO;
}

char const* GetLkLateLust(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || st->lustBy.Get() != bot->GetGUID() || !CanLust(bot))
        return nullptr;

    for (char const* name : {"heroism", "bloodlust"})
        if (botAI->CanCastSpell(name, bot))
            return name;

    return nullptr;
}
}
