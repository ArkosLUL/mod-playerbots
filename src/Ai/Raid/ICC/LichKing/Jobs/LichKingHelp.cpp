/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingHelp.h"

#include <algorithm>

#include "Creature.h"
#include "LichKingClock.h"
#include "LichKingTanks.h"
#include "LichKingTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr float HELP_PCT = 50.0f;
constexpr uint32 HELP_LEAD_MS = 20000;
constexpr uint8 HELP_BEFORE = 2;
constexpr int HELP_CROWD = 3;
constexpr float HELP_COST_MS = 250.0f;
constexpr int32 HELP_SPARE_MS = 4000;
constexpr int32 HELP_KEEP_MS = 2000;
constexpr int32 SUMMON_GRACE_MS = 8000;

bool FitsBeforeSummon(LkState const& st, float bossPct, float addPct, int32 spare, uint32 now)
{
    int32 const seventy = static_cast<int32>(SeventyInMs(st, bossPct, now));
    int32 summon = static_cast<int32>(NextShamblingInMs(st, now));
    while (summon < seventy - SUMMON_GRACE_MS)
        summon += static_cast<int32>(SHAMBLING_PERIOD_MS);

    return summon >= seventy + static_cast<int32>(addPct * HELP_COST_MS) + spare;
}
}

void UpdateHelp(LkState& st, Creature* boss, uint32 now)
{
    int up = 0;
    AddInfo const* latched = nullptr;
    AddInfo const* weakest = nullptr;
    for (AddInfo const& add : st.adds)
    {
        if (add.entry != NPC_LK_SHAMBLING_HORROR)
            continue;

        ++up;
        if (add.guid == st.help.Get())
            latched = &add;

        if (KillableShambling(add) && add.healthPct <= HELP_PCT && (!weakest || add.healthPct < weakest->healthPct))
            weakest = &add;
    }

    bool const due = up >= HELP_CROWD ||
                     (st.shamblings == HELP_BEFORE && NextShamblingInMs(st, now) <= HELP_LEAD_MS);
    AddInfo const* pick = latched ? latched : due ? weakest : nullptr;
    if (pick && (st.phase != IccLichKingPhaseId::One || !boss->IsInCombat() ||
                 !FitsBeforeSummon(st, boss->GetHealthPct(), pick->healthPct, latched ? HELP_KEEP_MS : HELP_SPARE_MS,
                                   now)))
        pick = nullptr;

    st.help = pick ? pick->guid : ObjectGuid::Empty;
}

Unit* HelpTarget(LkState const& st, LkBotState const* bs, Player* bot)
{
    ObjectGuid const guid = st.help.Get();
    if (!guid || !IsRaidDpsBot(bot) || !PlayerbotAI::IsRanged(bot) || (bs && bs->brakedAdds.count(guid)))
        return nullptr;

    auto const add =
        std::find_if(st.adds.begin(), st.adds.end(), [&](AddInfo const& info) { return info.guid == guid; });
    if (add == st.adds.end() || !KillableShambling(*add) || bot->GetExactDist2d(add->pos) > RANGED_REACH)
        return nullptr;

    Unit* unit = FoeOf(bot, guid);
    return unit && bot->IsWithinLOSInMap(unit) ? unit : nullptr;
}

bool IsLkHelping(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    if (!st || !st->help.Get())
        return false;

    Unit* pick = GetLkTarget(botAI);
    return pick && pick->GetGUID() == st->help.Get();
}
}
