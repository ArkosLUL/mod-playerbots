/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingLust.h"
#include "Creature.h"
#include "LichKingClock.h"
#include "LichKingValkyrs.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Timer.h"
#include <algorithm>
#include <iterator>
#include <vector>

namespace IccLichKing
{
namespace
{
enum LkLust : uint8
{
    LUST_AT_THE_PULL,
    LUST_KEPT,
    LUST_LET_GO
};

constexpr uint32 LUST_SPELLS[] = {2825, 32182};
constexpr uint32 LUST_SPENT[] = {57723, 57724};
constexpr uint32 PACE_READ_MS = 90000;
constexpr uint32 LUST_SHAMBLING = 4;
constexpr float CARRY_SECONDS = 21.0f;
constexpr size_t CARRIERS_25 = 3;
constexpr size_t CARRIERS_10 = 1;
constexpr uint8 LUST_WAVE = 2;
constexpr int LATE_WAVE_DEALERS = 14;

bool IsDealer(Player* member) { return !IsLkTankPlayer(member) && !IsLkHealer(member); }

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

bool CanLust(Player* member)
{
    return IsLkDutyBot(member) && member->getClass() == CLASS_SHAMAN && !UnableToAct(member) &&
           std::none_of(std::begin(LUST_SPENT), std::end(LUST_SPENT),
                        [member](uint32 spellId) { return member->HasAura(spellId); }) &&
           std::any_of(std::begin(LUST_SPELLS), std::end(LUST_SPELLS),
                       [member](uint32 spellId) { return KnownReady(member, spellId) != nullptr; });
}

bool WaveLustDue(LkState const& st, Player* bot, std::vector<Player*> const& members)
{
    LateState const* late = LateStateIn(bot->GetInstanceId());
    if (st.lust.Get() == LUST_AT_THE_PULL || st.lustSpent || st.phase != IccLichKingPhaseId::Two || !late ||
        !late->focus.Get() || late->push)
        return false;

    return late->valkyrWave == LUST_WAVE ||
           (late->valkyrWave > LUST_WAVE &&
            std::count_if(members.begin(), members.end(), &IsDealer) >= LATE_WAVE_DEALERS);
}
}

void UpdateLust(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    if (!st.pullMs)
        return;

    if (!st.lustJudged)
    {
        st.lustJudged = true;
        st.lust = static_cast<uint8>(WaveNeedsLust(st, boss, members) ? LUST_KEPT : LUST_AT_THE_PULL);
    }

    st.lustSpent = st.lustSpent || std::any_of(members.begin(), members.end(),
                                               [](Player* member)
                                               {
                                                   return std::any_of(std::begin(LUST_SPELLS), std::end(LUST_SPELLS),
                                                                      [member](uint32 spellId)
                                                                      { return member->HasAura(spellId); });
                                               });
    if (st.phase == IccLichKingPhaseId::One && st.lust.Get() == LUST_KEPT && PaceNeedsLust(st, boss, now))
        st.lust = static_cast<uint8>(LUST_LET_GO);

    Player* best = nullptr;
    if (WaveLustDue(st, bot, members))
        for (Player* member : members)
            if (CanLust(member) && (!best || member->GetGUID() < best->GetGUID()))
                best = member;

    st.lustBy = best ? best->GetGUID() : ObjectGuid::Empty;
}

bool IsLkLustAtThePull(LkState const& st) { return st.lustJudged && st.lust.Get() != LUST_KEPT; }

char const* GetLkWaveLust(PlayerbotAI* botAI)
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
