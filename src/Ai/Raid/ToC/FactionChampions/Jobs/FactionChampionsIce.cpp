/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsIce.h"

#include <algorithm>
#include <utility>

#include "Creature.h"
#include "FactionChampionsChain.h"
#include "FactionChampionsCrowdControl.h"
#include "Pet.h"
#include "Player.h"
#include "PlayerbotAI.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr ChampionKind ICE_ORDER[] = {ChampionKind::RetributionPaladin, ChampionKind::EnhancementShaman,
                                      ChampionKind::Rogue, ChampionKind::DeathKnight, ChampionKind::Warrior};

bool MayTakeIceDuty(FactionChampionsState const& state, Player* member)
{
    return member->getClass() == CLASS_DEATH_KNIGHT && state.ice.find(member->GetGUID()) == state.ice.end() &&
           !member->HasUnitState(UNIT_STATE_LOST_CONTROL) && member->HasSpell(SPELL_CHAINS_OF_ICE) && AiOf(member) &&
           !HasChainLink(member);
}
}

void UpdateIce(FactionChampionsState& state, std::vector<Player*> const& members)
{
    ObjectGuid const kill = state.killTarget.Get();
    auto const free = [&state](Champion const& champion)
    {
        return champion.inCombat && IsMelee(champion.kind) &&
               std::none_of(state.ice.begin(), state.ice.end(),
                            [&champion](auto const& duty) { return duty.second == champion.guid; });
    };

    std::vector<std::pair<ObjectGuid, char const*>> released;
    for (auto const& [dk, guid] : state.ice)
    {
        auto const member =
            std::ranges::find_if(members, [dk = dk](Player* player) { return player->GetGUID() == dk; });
        Champion const* champion = state.First([guid = guid](Champion const& alive) { return alive.guid == guid; });
        char const* reason = nullptr;
        if (member == members.end() || !AiOf(*member))
            reason = "dk gone";
        else if (HasChainLink(*member))
            reason = "chain link";
        else if (!champion)
            reason = "champion dead";
        else if (!champion->inCombat)
            reason = "out of combat";
        else if (guid == kill && state.First([&](Champion const& other) { return other.guid != kill && free(other); }))
            reason = "kill target";

        if (reason)
            released.emplace_back(dk, reason);
    }

    for (auto const& [dk, reason] : released)
    {
        state.ice.erase(dk);
        if (RaidObs::Active())
            RaidObs::NoteAssignment(dk, "fc.iceoff", reason);
    }

    auto const deal = [&](Champion const& champion)
    {
        if (!free(champion))
            return;

        if (Player* dk = Lowest(
                members, [&state](Player* member) { return MayTakeIceDuty(state, member); },
                [&champion](Player* member) { return Distance(At(member), champion.at); }))
            state.ice.Set(dk->GetGUID(), champion.guid);
    };

    for (ChampionKind kind : ICE_ORDER)
        for (Champion const& champion : state.champions)
            if (champion.kind == kind && champion.guid != kill)
                deal(champion);

    if (Champion const* killed = state.Fighting(kill))
        deal(*killed);
}

ObjectGuid IceDutyOf(Player* member)
{
    FactionChampionsState const* state = ChampionsOf(member);
    if (!state)
        return ObjectGuid::Empty;

    auto const duty = state->ice.find(member->GetGUID());
    return duty != state->ice.end() ? duty->second : ObjectGuid::Empty;
}

Unit* IceTarget(Player* bot) { return IsLive(bot) ? AliveCreature(bot, IceDutyOf(bot)) : nullptr; }

bool IceTargetDue(Player* bot)
{
    Unit* champion = IceTarget(bot);
    if (!champion)
        return false;

    if (!IsCcProtected(bot, champion))
        return CurrentTargetOf(bot) != champion || RaidPetOffPick(AiOf(bot), champion);

    Pet* pet = bot->GetPet();
    return bot->GetVictim() || !bot->GetTarget().IsEmpty() || CurrentTargetOf(bot) || (pet && pet->GetVictim());
}
}
