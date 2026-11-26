/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaGauntletState.h"

#include <algorithm>
#include <list>
#include <tuple>
#include <utility>
#include <vector>

#include "Creature.h"
#include "ICCData.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "SvalnaGauntletCommon.h"
#include "SvalnaGauntletHazards.h"
#include "SvalnaGauntletKicks.h"
#include "SvalnaGauntletStateWrite.h"
#include "Timer.h"

namespace IccSvalna
{
namespace
{
constexpr float GAUNTLET_SCAN_RANGE = 60.0f;

void ScanGauntlet(GauntletState& st, Creature* source, Player* bot, uint32 now)
{
    if (st.scanned && getMSTimeDiff(st.scanMs, now) < SCAN_MS)
        return;

    st.scanned = true;
    st.scanMs = now;
    st.adds.clear();
    static std::vector<uint32> const entries = {NPC_SS_BATTLE_MAIDEN,     NPC_SS_DEATHBRINGER, NPC_SS_FROSTBINDER,
                                                NPC_SS_HUNTRESS,          NPC_SS_WARLORD,
                                                NPC_SS_CORRUPTED_YMIRJAR, NPC_SS_WARHAWK};
    std::list<Creature*> found;
    source->GetCreatureListWithEntryInGrid(found, entries, GAUNTLET_SCAN_RANGE);
    for (Creature* add : found)
        if (add->IsAlive() && add->IsInCombat())
            st.adds.push_back(add->GetGUID());

    TrackOrbs(st, bot, now);

    std::vector<std::pair<CastToStop, Creature*>> casting;
    for (ObjectGuid const& guid : st.adds)
    {
        CastToStop cast;
        Creature* add = source->GetMap()->GetCreature(guid);
        if (CastToStopOf(add, cast))
            casting.emplace_back(cast, add);
    }
    std::sort(casting.begin(), casting.end(),
              [](auto const& a, auto const& b)
              {
                  return std::make_tuple(a.first.order, a.second->GetGUID()) <
                         std::make_tuple(b.first.order, b.second->GetGUID());
              });

    std::vector<std::pair<Creature*, Stop>> casters;
    for (auto const& [cast, add] : casting)
        casters.emplace_back(add, cast.stop);
    AssignKicks(st.kicks, casters, MembersOnMap(bot));
}

void CallGauntletHumanTank(GauntletState& st, Player* sender, uint32 now)
{
    if (st.humanCallRan && getMSTimeDiff(st.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    st.humanCallRan = true;
    st.humanCallMs = now;
    std::vector<Creature*> const adds = EngagedAdds(st, sender);
    for (Player* member : MembersOnMap(sender))
    {
        if (IsDutyBot(member) || !IsTankPlayer(member) || member->GetHealthPct() >= SS_TANK_DEFENSIVE_PCT ||
            std::none_of(adds.begin(), adds.end(), [member](Creature* add) { return add->GetVictim() == member; }))
            continue;

        if (uint32 const spellId = ReadyTankDefensiveSpell(member, true, 0, 0))
            CallHumanTankDefensive(sender, member, spellId, 0, "you are low", "ss.gauntlet.humancall");
    }
}
}

void TickSsGauntletEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    Creature* unit = GauntletLiveUnit(botAI);
    if (!unit)
    {
        if (gauntletStates.Find(bot->GetInstanceId()))
            gauntletStates.Reset(bot->GetInstanceId());
        return;
    }

    IccMarkPull(bot, unit, "svalna-gauntlet");
    if (!bot->IsAlive())
        return;

    GauntletState& st = gauntletStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    ScanGauntlet(st, unit, bot, now);
    CallGauntletHumanTank(st, bot, now);
}
}
