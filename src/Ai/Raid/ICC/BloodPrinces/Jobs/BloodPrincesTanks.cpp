/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesTanks.h"

#include <algorithm>
#include <unordered_map>
#include <utility>
#include <vector>

#include "AiFactory.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"

using namespace EncounterHelpers;

namespace IccBloodPrinces
{
namespace
{
int8 StandInTier(Player* member)
{
    if (!IsDutyBot(member) || IsTankPlayer(member) || !IsRaidDpsBot(member))
        return -1;

    switch (member->getClass())
    {
        case CLASS_DEATH_KNIGHT:
            return 0;
        case CLASS_PALADIN:
            return 1;
        case CLASS_WARLOCK:
            return 2;
        default:
            return PlayerbotAI::IsRanged(member) ? 3 : -1;
    }
}

Player* PickStandIn(BpcState const& st, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    int8 bestTier = 0;
    for (Player* member : members)
    {
        int8 const tier = StandInTier(member);
        if (tier < 0)
            continue;

        if (OwnedBy(st, member) == BPC_PRINCE_KELESETH)
            return member;

        if (!best || tier < bestTier || (tier == bestTier && member->GetGUID() < best->GetGUID()))
        {
            best = member;
            bestTier = tier;
        }
    }

    return best;
}

int8 TaldaramTier(Player* member)
{
    if (!IsDutyBot(member) || IsTankPlayer(member) || !IsRaidDpsBot(member) || member->getClass() != CLASS_WARRIOR)
        return -1;

    return AiFactory::GetPlayerSpecTab(member) == WARRIOR_TAB_FURY ? 0 : 1;
}

Player* PickTaldaramWarrior(BpcState const& st, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    int8 bestTier = 0;
    for (Player* member : members)
    {
        int8 const tier = TaldaramTier(member);
        if (tier < 0)
            continue;

        if (OwnedBy(st, member) == BPC_PRINCE_TALDARAM)
            return member;

        if (!best || tier < bestTier || (tier == bestTier && member->GetGUID() < best->GetGUID()))
        {
            best = member;
            bestTier = tier;
        }
    }

    return best;
}
}

void AssignTanks(BpcState& st, std::vector<Player*> const& members, bool heroic)
{
    size_t const tankPlayers = std::count_if(members.begin(), members.end(), &IsTankPlayer);
    std::vector<std::pair<uint8, Player*>> ranked;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || !IsTankPlayer(member))
            continue;

        uint8 rank = PlayerbotAI::IsMainTank(member) ? 0 : 10;
        for (uint8 index = 0; rank == 10 && index < 4; ++index)
            if (PlayerbotAI::IsAssistTankOfIndex(member, index, true))
                rank = index + 1;

        ranked.emplace_back(rank, member);
    }

    std::sort(ranked.begin(), ranked.end(),
              [](auto const& a, auto const& b)
              { return a.first != b.first ? a.first < b.first : a.second->GetGUID() < b.second->GetGUID(); });

    std::unordered_map<ObjectGuid, uint8> masks;
    if (ranked.size() >= 3)
    {
        masks[ranked[0].second->GetGUID()] = BPC_PRINCE_VALANAR;
        masks[ranked[1].second->GetGUID()] = BPC_PRINCE_KELESETH;
        masks[ranked[2].second->GetGUID()] = BPC_PRINCE_TALDARAM;
    }
    else if (!ranked.empty())
    {
        Player* warrior = heroic ? PickTaldaramWarrior(st, members) : nullptr;
        uint8 const pair = warrior ? BPC_PRINCE_VALANAR : BPC_PRINCE_VALANAR | BPC_PRINCE_TALDARAM;
        if (warrior)
            masks[warrior->GetGUID()] = BPC_PRINCE_TALDARAM;

        if (ranked.size() == 2)
        {
            bool const dkMain = ranked[0].second->getClass() == CLASS_DEATH_KNIGHT &&
                                ranked[1].second->getClass() != CLASS_DEATH_KNIGHT;
            masks[ranked[dkMain ? 0 : 1].second->GetGUID()] = BPC_PRINCE_KELESETH;
            masks[ranked[dkMain ? 1 : 0].second->GetGUID()] = pair;
        }
        else
        {
            masks[ranked[0].second->GetGUID()] = pair;
            if (tankPlayers < 2)
                if (Player* standIn = PickStandIn(st, members))
                    masks[standIn->GetGUID()] = BPC_PRINCE_KELESETH;
        }
    }

    std::vector<ObjectGuid> dropped;
    for (auto const& entry : st.tank)
        if (!masks.count(entry.first))
            dropped.push_back(entry.first);

    for (ObjectGuid const& guid : dropped)
        st.tank.erase(guid);

    for (auto const& [guid, mask] : masks)
        st.tank[guid] = mask;
}

Creature* OwnedPick(PlayerbotAI* botAI, uint8 owned)
{
    Player* bot = botAI->GetBot();
    std::vector<Creature*> mine;
    for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_TALDARAM, BPC_PRINCE_KELESETH})
        if (owned & bit)
            if (Creature* prince = LivePrince(bot, bit))
                mine.push_back(prince);

    if (mine.empty())
        return nullptr;

    for (Creature* prince : mine)
        if (prince->GetVictim() != bot)
            return prince;

    Creature* empowered = EmpoweredPrince(bot);
    if (std::find(mine.begin(), mine.end(), empowered) != mine.end())
        return empowered;

    Unit* current = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    for (Creature* prince : mine)
        if (prince == current)
            return prince;

    return mine.front();
}

Unit* GetBpcPrinceToTaunt(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    uint8 const owned = st ? OwnedBy(*st, bot) : 0;
    if (!owned || !ClassTauntReady(botAI) ||
        (bot->getClass() == CLASS_WARRIOR && bot->GetShapeshiftForm() != FORM_DEFENSIVESTANCE))
        return nullptr;

    for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_TALDARAM, BPC_PRINCE_KELESETH})
    {
        Creature* prince = (owned & bit) ? LivePrince(bot, bit) : nullptr;
        if (!prince || !prince->GetVictim() || prince->GetVictim() == bot)
            continue;

        if (prince->GetDiminishing(DIMINISHING_TAUNT) >= DIMINISHING_LEVEL_3)
            continue;

        if (bot->GetExactDist(prince) <= TAUNT_RANGE && bot->IsWithinLOSInMap(prince))
            return prince;
    }

    return nullptr;
}
}
