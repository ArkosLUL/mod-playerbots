/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include <algorithm>

#include "FactionChampionsBallCyclone.h"
#include "FactionChampionsBallKite.h"
#include "FactionChampionsBallOpener.h"
#include "FactionChampionsBallStateWrite.h"
#include "FactionChampionsTargets.h"
#include "Timer.h"

namespace ToCFactionChampionsFight
{
void TickFactionChampionsBall(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsLive(bot) || !bot->GetInstanceId())
        return;

    BallState& state = ballStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (state.memoValid && state.memoMs == now)
        return;

    state.memoMs = now;
    state.memoValid = true;

    std::vector<Player*> members = Fighters(bot);
    std::ranges::sort(members, {}, [](Player* member) { return member->GetGUID().GetRawValue(); });
    std::vector<Unit*> const champions = ChampionsInCombat(bot);
    UpdateOpener(state, bot, members, champions);
    UpdateCycloneStands(state, bot, members);
    BreakChasedCasts(state, members, champions, now);
}

void ResetFactionChampionsBall(PlayerbotAI* botAI) { ballStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
