/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenTanks.h"

#include <algorithm>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"

using namespace EncounterHelpers;

namespace IccBloodQueen
{
namespace
{
constexpr float TAUNT_RANGE = 30.0f;

int8 MirrorTier(Player* member)
{
    if (!IsDutyBot(member) || IsTankPlayer(member) || !IsRaidDpsBot(member) || IsMindControlled(member))
        return -1;

    if (PlayerbotAI::IsRanged(member))
        return 2;

    switch (member->getClass())
    {
        case CLASS_DEATH_KNIGHT:
        case CLASS_WARRIOR:
        case CLASS_PALADIN:
            return 0;
        default:
            return 1;
    }
}

Player* PickMirror(BqlState const& st, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    int8 bestTier = 0;
    for (Player* member : members)
    {
        int8 const tier = MirrorTier(member);
        if (tier < 0)
            continue;

        if (RoleOf(st, member) == TankRole::Mirror)
            return member;

        bool better = !best || tier < bestTier;
        if (!better && tier == bestTier)
            better = member->GetMaxHealth() != best->GetMaxHealth() ? member->GetMaxHealth() > best->GetMaxHealth()
                                                                   : member->GetGUID() < best->GetGUID();

        if (better)
        {
            best = member;
            bestTier = tier;
        }
    }

    return best;
}
}

void AssignTanks(BqlState& st, Player* bot, std::vector<Player*> const& members)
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

    Player* groupMain = GetGroupMainTank(bot);
    bool const humanMain = groupMain && groupMain->IsAlive() && !IsDutyBot(groupMain) &&
                           IccSameInstance(bot, groupMain) && IsTankPlayer(groupMain);

    std::unordered_map<ObjectGuid, TankRole> roles;
    for (size_t i = 0; i < ranked.size(); ++i)
    {
        size_t const place = humanMain ? i + 1 : i;
        roles[ranked[i].second->GetGUID()] = place == 0   ? TankRole::Main
                                             : place == 1 ? TankRole::Mirror
                                                          : TankRole::Spare;
    }

    st.mainTank = humanMain ? groupMain->GetGUID() : (ranked.empty() ? ObjectGuid::Empty : ranked[0].second->GetGUID());
    if (tankPlayers == 1 && st.mainTank)
        if (Player* mirror = PickMirror(st, members))
            roles[mirror->GetGUID()] = TankRole::Mirror;

    std::vector<ObjectGuid> dropped;
    for (auto const& entry : st.tank)
        if (!roles.count(entry.first))
            dropped.push_back(entry.first);

    for (ObjectGuid const& guid : dropped)
        st.tank.erase(guid);

    for (auto const& [guid, role] : roles)
        st.tank[guid] = static_cast<uint8>(role);
}

Unit* GetBqlTauntTarget(PlayerbotAI* botAI)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    Player* bot = botAI->GetBot();
    if (!st || RoleOf(*st, bot) != TankRole::Main || PhaseOf(queen) != IccBqlPhase::Ground)
        return nullptr;

    Unit* victim = queen->GetVictim();
    if (!victim || victim == bot || !ClassTauntReady(botAI))
        return nullptr;

    if (queen->GetDiminishing(DIMINISHING_TAUNT) >= DIMINISHING_LEVEL_3)
        return nullptr;

    return bot->GetExactDist(queen) <= TAUNT_RANGE && bot->IsWithinLOSInMap(queen) ? queen : nullptr;
}
}
