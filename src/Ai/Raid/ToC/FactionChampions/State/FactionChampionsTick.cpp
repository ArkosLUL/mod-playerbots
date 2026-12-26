/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsState.h"

#include <vector>

#include "Creature.h"
#include "FactionChampionsChain.h"
#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsIce.h"
#include "FactionChampionsStateWrite.h"
#include "FactionChampionsTargets.h"
#include "Group.h"
#include "Map.h"
#include "Pet.h"
#include "Player.h"
#include "Playerbots.h"
#include "PositionValue.h"
#include "PullStrategy.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "RaidPrePull.h"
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

constexpr int32 COUNT_CALL_MS = 500;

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

Creature* OpenChain(Player* bot, GripChainState*& chain)
{
    chain = ChainFor(bot);
    if (!chain || chain->target.Get().IsEmpty())
        return nullptr;

    Map* map = bot->FindMap();
    Creature* target = map ? map->GetCreature(chain->target.Get()) : nullptr;
    if (target && target->IsAlive())
        AdvanceChain(bot, *chain, getMSTime());

    if (!target || !target->IsAlive() || FactionChampionsGripChain::Closed(chain->turns))
    {
        CloseChain(*chain);
        return nullptr;
    }

    chain->target = chain->target.Get();
    return target;
}
}

void TickFactionChampions(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GripChainState* chain = nullptr;
    OpenChain(bot, chain);
    if (chain)
    {
        chain->tickMs = getMSTime();
        chain->ticked = true;
    }

    Refresh(botAI);
}

void FactionChampionsTakePullCount(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    std::optional<RaidPrePullClock> const clock = bot ? GetRaidPrePullClock(bot) : std::nullopt;
    if (!clock || clock->untilZeroMs > 0 || clock->untilZeroMs < -COUNT_CALL_MS)
        return;

    Unit* target = botAI->GetUnit(clock->selected);
    GripChainState* chain = nullptr;
    OpenChain(bot, chain);
    if (chain && target && target->IsAlive() && IsChampionUnit(target) &&
        chain->target.Get() != target->GetGUID() && FactionChampionsChainReady(bot))
        StartChain(bot, *chain, target);
}

void FactionChampionsTakePullRequest(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    PullStrategy* strategy = bot ? PullStrategy::Get(botAI) : nullptr;
    if (!strategy || (!strategy->IsPullPendingToStart() && !strategy->HasPullStarted()))
        return;

    Unit* target = strategy->GetTarget();
    GripChainState* chain = nullptr;
    OpenChain(bot, chain);
    if (!chain || !target || !target->IsCreature() || !IsFactionChampion(target->GetEntry()))
        return;

    if (chain->target.Get() != target->GetGUID())
        StartChain(bot, *chain, target);

    if (!strategy->IsPullPendingToStart())
        if (Pet* pet = bot->GetPet())
            pet->SetReactState(strategy->GetPetReactState());

    AiObjectContext* context = botAI->GetAiObjectContext();
    context->GetValue<PositionMap&>("position")->Get().erase("pull");
    Value<Unit*>* current = context->GetValue<Unit*>("current target");
    if (current->Get() == target)
        current->Set(nullptr);

    strategy->OnPullEnded();
}
}
