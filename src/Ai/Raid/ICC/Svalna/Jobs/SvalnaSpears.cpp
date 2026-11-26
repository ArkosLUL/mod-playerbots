/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaSpears.h"

#include <list>
#include <tuple>

#include "Creature.h"
#include "ICCData.h"
#include "ICCSharedHelpers.h"
#include "Item.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"

namespace IccSvalna
{
namespace
{
constexpr float HURL_RANGE = 24.0f;

bool HoldsSomething(Player* bot, Player* member)
{
    if (Creature* svalna = SlotCreature(bot, SS_DATA_SVALNA_GUID))
        if (IsFighting(svalna) && svalna->GetVictim() == member)
            return true;

    return CaptainHits(bot, member);
}

Creature* LiveSpear(Player* bot, ObjectGuid const& guid)
{
    Creature* spear = bot->GetMap()->GetCreature(guid);
    return spear && spear->IsAlive() && spear->GetVehicleBase() ? spear : nullptr;
}

bool CanPull(Player* bot, Player* member)
{
    return IsDutyBot(member) && !member->HasAura(SPELL_SS_IMPALING_SPEAR) && !member->GetVehicle() &&
           !member->IsCharmed() && !member->HasAuraType(SPELL_AURA_ALLOW_ONLY_ABILITY) &&
           !(IsTankPlayer(member) && HoldsSomething(bot, member));
}

Player* ElectedThrower(Player* bot, Creature* svalna)
{
    Player* best = nullptr;
    float bestDistance = 0.0f;
    for (Player* member : MembersOnMap(bot))
    {
        if (!IsDutyBot(member) || !member->HasItemCount(ITEM_SPEAR, 1) || member->HasAura(SPELL_SS_IMPALING_SPEAR) ||
            member->IsCharmed())
            continue;

        float const distance = member->GetExactDist(svalna);
        if (!best || distance < bestDistance || (distance == bestDistance && member->GetGUID() < best->GetGUID()))
        {
            best = member;
            bestDistance = distance;
        }
    }

    return best;
}
}

void Scan(SsState& st, Player* bot)
{
    st.spears.clear();
    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, NPC_SPEAR, SCAN_RANGE);
    for (Creature* spear : found)
        if (spear->IsAlive() && spear->GetVehicleBase())
            st.spears.push_back(spear->GetGUID());
}

void AssignSpears(SsState& st, Player* bot, std::vector<Player*> const& members)
{
    std::vector<ObjectGuid> lapsed;
    for (auto const& [puller, spear] : st.spear)
    {
        Player* member = ObjectAccessor::GetPlayer(*bot, puller);
        if (!LiveSpear(bot, spear) || !member || !member->IsAlive() || !IccSameInstance(bot, member) ||
            !CanPull(bot, member))
            lapsed.push_back(puller);
    }
    for (ObjectGuid const& puller : lapsed)
        st.spear.erase(puller);

    for (ObjectGuid const& guid : st.spears)
    {
        bool claimed = false;
        for (auto const& [puller, spear] : st.spear)
            claimed = claimed || spear == guid;
        Creature* spear = LiveSpear(bot, guid);
        if (claimed || !spear)
            continue;

        Player* best = nullptr;
        std::tuple<uint8, float, ObjectGuid> bestKey;
        for (Player* member : members)
        {
            if (!CanPull(bot, member) || st.spear.count(member->GetGUID()))
                continue;

            uint8 const tier = IsRaidDpsBot(member) ? 0 : PlayerbotAI::IsHeal(member) ? 1 : 2;
            auto const key = std::make_tuple(tier, member->GetExactDist2d(spear), member->GetGUID());
            if (!best || key < bestKey)
            {
                best = member;
                bestKey = key;
            }
        }

        if (best)
            st.spear[best->GetGUID()] = guid;
    }
}

Creature* GetSsSpearToPull(PlayerbotAI* botAI)
{
    SsState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return nullptr;

    auto const itr = st->spear.find(bot->GetGUID());
    return itr != st->spear.end() ? LiveSpear(bot, itr->second) : nullptr;
}

Item* GetSsSpearToThrow(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* svalna = IsSsLive(botAI) ? GetSsSvalna(botAI) : nullptr;
    if (!svalna || !IsDutyBot(bot) || !bot->HasItemCount(ITEM_SPEAR, 1))
        return nullptr;

    if (!IsFighting(svalna) || !Shielded(svalna))
    {
        NoteDerived(bot, "ss.hurl", "hold");
        return nullptr;
    }

    if (ElectedThrower(bot, svalna) != bot)
    {
        NoteDerived(bot, "ss.hurl", "wait");
        return nullptr;
    }

    bool const inRange = bot->GetExactDist(svalna) <= HURL_RANGE && bot->IsWithinLOSInMap(svalna);
    NoteDerived(bot, "ss.hurl", inRange ? "throw" : "walk");
    for (Item* item : botAI->GetInventoryItems())
        if (item->GetEntry() == ITEM_SPEAR)
            return item;

    return nullptr;
}
}
