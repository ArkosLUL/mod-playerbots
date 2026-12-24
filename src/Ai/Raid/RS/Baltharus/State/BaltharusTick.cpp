/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BaltharusState.h"

#include "BaltharusCommon.h"
#include "BaltharusDefensives.h"
#include "BaltharusPlaces.h"
#include "BaltharusStateWrite.h"
#include "BaltharusTanks.h"
#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "Timer.h"

using namespace RsMiniboss;

namespace RsBaltharus
{
namespace
{
constexpr uint32 SCAN_MS = 500;
constexpr uint32 RUN_MS = 200;
constexpr float CLONE_SCAN_RANGE = 100.0f;

uint32 PhaseOf(Creature* boss)
{
    if (!boss->GetMap()->Is25ManRaid())
        return boss->HealthAbovePct(50) ? 1 : 2;

    return boss->HealthAbovePct(66) ? 1 : boss->HealthAbovePct(33) ? 2 : 3;
}

void Refresh(BaltharusState& state, PlayerbotAI* botAI, Creature* boss, uint32 now)
{
    if (state.refreshedMs == now)
        return;

    state.refreshedMs = now;
    state.phase = PhaseOf(boss);
    state.holder = boss->GetVictim() ? boss->GetVictim()->GetGUID() : ObjectGuid::Empty;
    state.siphon = Stacks(boss, SPELL_BAL_SIPHONED_MIGHT);

    Player* bot = botAI->GetBot();
    bool const scan = Due(state.scanMs, now, SCAN_MS);
    bool const run = Due(state.runMs, now, RUN_MS);
    if (!scan && !run)
        return;

    std::vector<Player*> const members = MembersOnMap(bot);
    if (scan)
    {
        state.clones.clear();
        for (Creature* clone : CreaturesNear(boss, {NPC_BALTHARUS_THE_WARBORN_CLONE}, CLONE_SCAN_RANGE))
            state.clones.push_back(clone->GetGUID());

        Creature* stray = EngagedCharscale(botAI);
        state.stray = stray ? stray->GetGUID() : ObjectGuid::Empty;
        SeatBaltharusTanks(state, bot, boss, members, now);
        DealBaltharusPlaces(state, members);
        CallBaltharusHumanTank(state, bot, boss);
    }

    if (run)
        DealBaltharusRuns(state, bot, boss, members);
}
}

void TickBaltharus(PlayerbotAI* botAI)
{
    Creature* boss = GetBaltharus(botAI);
    if (!boss)
        return;

    Player* bot = botAI->GetBot();
    BaltharusState& state = baltharusStates.For(bot->GetInstanceId());
    Refresh(state, botAI, boss, getMSTime());
    UpdateBaltharusYield(state, bot, boss);
    UpdateBaltharusStand(state, bot, boss);
}
}
