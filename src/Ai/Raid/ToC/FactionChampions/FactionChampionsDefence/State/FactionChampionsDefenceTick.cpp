/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefenceState.h"

#include "FactionChampionsDefenceBattleRes.h"
#include "FactionChampionsDefenceDispels.h"
#include "FactionChampionsDefenceFocus.h"
#include "FactionChampionsDefenceGrip.h"
#include "FactionChampionsDefenceHazards.h"
#include "FactionChampionsDefencePeel.h"
#include "FactionChampionsDefenceProtect.h"
#include "FactionChampionsDefenceSnares.h"
#include "FactionChampionsDefenceStateWrite.h"
#include "FactionChampionsDefenceTargets.h"
#include "FactionChampionsDefenceTotems.h"
#include "FactionChampionsDefenceWalls.h"
#include "FactionChampionsTargets.h"
#include "Timer.h"

namespace ToCFactionChampionsFight
{
void TickFactionChampionsDefence(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsLive(bot) || !bot->GetInstanceId())
        return;

    FactionChampionsDefenceState& state = defenceStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (state.memoValid && state.memoMs == now)
        return;

    state.memoMs = now;
    state.memoValid = true;

    Unit* killTarget = KillTarget(bot);
    std::vector<Member> const members = Members(bot);
    std::vector<Unit*> const champions = ChampionsInCombat(bot);
    UpdatePhysicalLatch(state, bot, champions, killTarget);
    UpdateHazards(state, bot, members, now);
    BreakCastsInAoe(state, members, now);
    UpdateTotemKillers(state, bot, members);
    UpdateCcDispels(state, members);
    UpdateMassDispel(state, bot, members, killTarget);
    UpdatePurge(state, members, champions, killTarget);
    UpdateGrip(state, bot, members, champions, killTarget, now);
    UpdateGuard(state, bot, champions);
    UpdateWalls(state, bot, members, champions, killTarget, now);
    UpdateSnares(state, bot, members, champions);
    UpdatePeel(state, bot, members, champions, killTarget);
    UpdateFocusClock(state, bot, champions, now);
    UpdateProtect(state, members, champions, now);
    UpdateFreedom(state, members, champions);
    UpdateBattleRes(state, bot, members, champions);
    UpdateHealthLog(state, members, now);
}

void ResetFactionChampionsDefence(PlayerbotAI* botAI) { defenceStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
