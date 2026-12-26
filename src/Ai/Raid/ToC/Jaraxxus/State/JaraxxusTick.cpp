/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JaraxxusState.h"

#include <algorithm>

#include "JaraxxusCasts.h"
#include "JaraxxusStateWrite.h"
#include "JaraxxusTanks.h"
#include "JaraxxusTargets.h"

namespace ToCJaraxxus
{
namespace
{
constexpr uint32 SCAN_MS = 200;
constexpr float SCAN_RADIUS = 200.0f;
constexpr float ARENA_REACH = 80.0f;
constexpr float JARAXXUS_FINISH_HEALTH_PCT = 12.0f;

void RefreshScan(Player* bot, JaraxxusScan& scan)
{
    uint32 const now = getMSTime();
    if ((scan.valid && getMSTimeDiff(scan.stampMs, now) < SCAN_MS) ||
        bot->GetExactDist(ARENA_CENTER) > SCAN_RADIUS - ARENA_REACH)
        return;

    scan = JaraxxusScan();
    scan.stampMs = now;
    scan.valid = true;

    static ToCEntrySet const scanSet({UNIT_ENTRIES.begin(), UNIT_ENTRIES.end()});
    std::vector<Creature*> creatures;
    GetCreatureListWithEntriesInGrid(bot, creatures, scanSet, SCAN_RADIUS);
    for (Creature* creature : creatures)
    {
        if (!creature->IsAlive())
            continue;

        if (KindOf(creature) == LEGION_FLAME)
            scan.flames.push_back(creature->GetPosition());
        else
            scan.units[KindOf(creature)].push_back(creature->GetGUID());
    }

    for (GuidVector& guids : scan.units)
        std::sort(guids.begin(), guids.end());
}

void TraceAddTank(Player* bot, JaraxxusState& state)
{
    AssistDuty const& duty = AssistDutyOf(bot);
    if (duty.index < 0)
        return;

    if (RaidObs::Active())
    {
        std::vector<Player*> const fighters = ToCFighters(bot);
        GuidVector gone;
        for (auto const& [tank, add] : state.addTank)
            if (std::ranges::none_of(fighters, [&](Player* fighter) { return fighter->GetGUID() == tank; }))
                gone.push_back(tank);

        for (ObjectGuid const& tank : gone)
            state.addTank.erase(tank);
    }

    if (duty.add)
        state.addTank.Set(bot->GetGUID(), duty.add->GetGUID());
    else
        state.addTank.erase(bot->GetGUID());
}
}

void TickJaraxxus(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsInWorld() || bot->GetMapId() != TRIAL_OF_THE_CRUSADER_MAP_ID || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    JaraxxusState& state = jaraxxusStates.For(bot->GetInstanceId());
    RefreshScan(bot, state.scan);

    Unit* boss = JaraxxusOf(bot);
    state.finish =
        boss && boss->IsInCombat() && (state.finish.Get() || boss->GetHealthPct() <= JARAXXUS_FINISH_HEALTH_PCT);
    TraceAddTank(bot, state);
    if (!RaidObs::Active())
        return;

    state.netherPower = NetherPowerStacks(bot);
    state.absorb = AbsorbLeft(IncinerateTarget(bot));
    if (IsToCDpsBot(bot))
    {
        Unit* focus = FocusAdd(bot);
        state.focus = focus ? focus->GetGUID() : ObjectGuid::Empty;
    }
}
}
