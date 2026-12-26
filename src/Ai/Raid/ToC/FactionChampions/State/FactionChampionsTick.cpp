/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsState.h"

#include <optional>
#include <vector>

#include "Creature.h"
#include "FactionChampionsChain.h"
#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsIce.h"
#include "FactionChampionsStateWrite.h"
#include "FactionChampionsTargets.h"
#include "Pet.h"
#include "Player.h"
#include "Playerbots.h"
#include "PositionValue.h"
#include "PullStrategy.h"
#include "RaidDirectTargeting.h"
#include "RaidPrePull.h"
#include "Timer.h"
#include "ToCRaidWide.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr int32 COUNT_CALL_MS = 500;

void EndPull(FactionChampionsState& state, Player* bot)
{
    state.champions.clear();
    state.suspended.Clear();
    state.skulled.Clear();
    state.outOnce.Clear();
    state.tracks.clear();
    state.gripped.clear();
    state.ccDuties.clear();

    if (!state.killTarget.Get().IsEmpty())
    {
        RaidObs::Note(bot, "fc.switch", "reset");
        state.killTarget = ObjectGuid::Empty;
    }

    if (!state.danger.Get().IsEmpty())
        state.danger = ObjectGuid::Empty;

    auto const all = [](auto const&...) { return true; };
    Release(state.ccTargets, all);
    Release(state.ccAuras, all);
    Release(state.ice, all);
}

void Refresh(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    FactionChampionsState* state = StateFor(bot);
    uint32 const now = getMSTime();
    if (!state || (state->memoValid && state->memoMs == now))
        return;

    state->memoMs = now;
    state->memoValid = true;
    bool const wasLive = state->live;
    state->live = IsLive(bot);
    if (!state->live)
    {
        EndPull(*state, bot);
        return;
    }

    if (!wasLive)
    {
        state->liveSinceMs = now;
        state->packCentre = GetFactionChampionsLandingCentre(bot);
    }

    ScanChampions(*state, bot);
    UpdatePack(*state, now);
    UpdateCcAuras(*state);
    Unit* skull = GetRaidHumanSkull(botAI, [](Unit* unit) { return IsChampion(unit); });
    state->skulled = skull ? skull->GetGUID() : ObjectGuid::Empty;
    UpdateKillLatch(*state, bot);
    std::vector<Player*> const members = LivingRaiders(bot);
    UpdateIce(*state, members);
    UpdateDanger(*state);
    UpdateCcDuties(*state, bot, members, now);
}

GripChainState* OpenChain(Player* bot)
{
    GripChainState* chain = ChainFor(bot);
    if (!chain || chain->target.Get().IsEmpty())
        return chain;

    Creature* target = AliveCreature(bot, chain->target.Get());
    if (target)
        AdvanceChain(bot, *chain, getMSTime());

    if (!target || FactionChampionsGripChain::Closed(chain->turns))
        CloseChain(*chain);
    else
        chain->target = chain->target.Get();

    return chain;
}
}

void TickFactionChampions(PlayerbotAI* botAI)
{
    if (GripChainState* chain = OpenChain(botAI->GetBot()))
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
    GripChainState* chain = OpenChain(bot);
    if (chain && IsChampion(target) && target->IsAlive() && chain->target.Get() != target->GetGUID() &&
        FactionChampionsChainReady(bot))
        StartChain(bot, *chain, target);
}

void FactionChampionsTakePullRequest(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    PullStrategy* strategy = bot ? PullStrategy::Get(botAI) : nullptr;
    if (!strategy || (!strategy->IsPullPendingToStart() && !strategy->HasPullStarted()))
        return;

    Unit* target = strategy->GetTarget();
    GripChainState* chain = OpenChain(bot);
    if (!chain || !IsChampion(target))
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
