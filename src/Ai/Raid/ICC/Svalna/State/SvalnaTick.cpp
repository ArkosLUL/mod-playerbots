/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaState.h"

#include <vector>

#include "Creature.h"
#include "ICCData.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "SvalnaKicks.h"
#include "SvalnaSpears.h"
#include "SvalnaStateWrite.h"
#include "SvalnaTargets.h"
#include "Timer.h"

namespace IccSvalna
{
namespace
{
constexpr float SHIELD_NOTE_RANGE = 30.0f;

void CallHumanTank(SsState& st, Player* sender, uint32 now)
{
    if (st.humanCallRan && getMSTimeDiff(st.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    st.humanCallRan = true;
    st.humanCallMs = now;
    for (Player* member : MembersOnMap(sender))
    {
        if (IsDutyBot(member) || !IsTankPlayer(member) || member->GetHealthPct() >= SS_TANK_DEFENSIVE_PCT ||
            !CaptainHits(sender, member))
            continue;

        if (uint32 const spellId = ReadyTankDefensiveSpell(member, true, 0, 0))
            CallHumanTankDefensive(sender, member, spellId, 0, "you are low", "ss.humancall");
    }
}
}

void TickSsEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    Creature* slot = SlotCreature(bot, SS_DATA_SVALNA_GUID);
    if (!slot || !slot->IsAlive() || (!slot->IsInCombat() && !AnyCaptainFighting(bot)))
    {
        if (ssStates.Find(bot->GetInstanceId()))
            ssStates.Reset(bot->GetInstanceId());
        return;
    }

    if (!IsSsLive(botAI))
        return;

    SsState& st = ssStates.For(bot->GetInstanceId());
    if (Creature* svalna = GetSsSvalna(botAI))
        if (bot->GetExactDist2d(svalna) <= SHIELD_NOTE_RANGE)
            IsSsShielded(botAI, svalna);

    uint32 const now = getMSTime();
    CallHumanTank(st, bot, now);
    if (st.scanned && getMSTimeDiff(st.scanMs, now) < SCAN_MS)
        return;

    st.scanned = true;
    st.scanMs = now;
    Scan(st, bot);
    std::vector<Player*> const members = MembersOnMap(bot);
    AssignSpears(st, bot, members);
    AssignCaptainTanks(st, bot, members);
    AssignArnathKicks(st, bot, members);
}
}
