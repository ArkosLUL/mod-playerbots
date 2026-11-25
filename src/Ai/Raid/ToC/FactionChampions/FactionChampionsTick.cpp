/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsState.h"

#include <vector>

#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsIce.h"
#include "FactionChampionsTargets.h"
#include "Group.h"
#include "Map.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "Timer.h"
#include "ToCEncounterGate.h"
#include "ToCRaidWide.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCFactionChampionsFight
{
namespace
{
template <typename V>
void EraseAll(RaidObs::ObsGuidMap<V>& map)
{
    std::vector<ObjectGuid> keys;
    for (auto const& held : map.Raw())
        keys.push_back(held.first);

    for (ObjectGuid const& key : keys)
        map.erase(key);
}

void EndPull(FactionChampionsState& state, Player* bot)
{
    state.champions.clear();
    state.suspended.Clear();
    state.skulled.Clear();
    state.outOnce.Clear();
    state.tracks.clear();
    state.gripped.clear();

    if (!state.killTarget.Get().IsEmpty())
    {
        RaidObs::Note(bot, "fc.switch", "reset");
        state.killTarget = ObjectGuid::Empty;
    }

    if (!state.danger.Get().IsEmpty())
        state.danger = ObjectGuid::Empty;

    EraseAll(state.ccTargets);
    EraseAll(state.ccAuras);
    state.ccDuties.clear();
    EraseAll(state.ice);
}

bool IsChampionUnit(Unit* unit) { return unit->IsCreature() && IsFactionChampion(unit->GetEntry()); }

std::vector<Player*> GroupMembers(Player* bot)
{
    Map* map = bot->FindMap();
    std::vector<Player*> members;
    if (Group* group = bot->GetGroup())
    {
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        {
            Player* member = ref->GetSource();
            if (member && member->IsInWorld() && member->IsAlive() && member->FindMap() == map)
                members.push_back(member);
        }
    }

    return members;
}
}

FactionChampionsState* Refresh(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    FactionChampionsState* state = StateFor(bot);
    if (!state)
        return nullptr;

    uint32 const now = getMSTime();
    if (state->memoValid && state->memoMs == now)
        return state;

    state->memoMs = now;
    state->memoValid = true;
    bool const wasLive = state->live;
    state->live = ToCEncounterIsLive(botAI, ToCEncounter::FactionChampions);
    if (!state->live)
    {
        EndPull(*state, bot);
        return state;
    }

    if (!wasLive)
    {
        state->liveSinceMs = now;
        state->packAnchor = GetFactionChampionsLandingCentre(bot);
        state->packCentre = state->packAnchor;
    }

    ScanChampions(*state, bot);
    UpdatePack(*state, now);
    UpdateCcAuras(*state);
    Unit* skull = GetRaidHumanSkull(botAI, &IsChampionUnit);
    state->skulled = skull ? skull->GetGUID() : ObjectGuid::Empty;
    UpdateKillLatch(*state, bot);
    std::vector<Player*> const members = GroupMembers(bot);
    UpdateIce(*state, members);
    UpdateDanger(*state);
    UpdateCcDuties(*state, bot, members, now);
    return state;
}
}
