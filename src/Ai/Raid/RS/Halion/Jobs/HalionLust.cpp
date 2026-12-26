/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionLust.h"

#include <algorithm>

#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
using RsHalionPlan::Volley;

constexpr float LONE_SHAMAN_PCT = 52.0f;
constexpr float VOLLEY_CALM = 5.0f;
constexpr uint32 GATHERED_LATEST_MS = 15000;
constexpr uint32 TANK_HOLDS_MS = 5000;
constexpr uint32 SPELL_BLOODLUST = 2825;
constexpr uint32 SPELL_HEROISM = 32182;
constexpr uint32 SPELL_SATED = 57724;
constexpr uint32 SPELL_EXHAUSTION = 57723;

bool Spent(Player* player) { return player->HasAura(SPELL_SATED) || player->HasAura(SPELL_EXHAUSTION); }

bool CanLust(Player* player)
{
    if (!player || !IsDutyBot(player) || player->getClass() != CLASS_SHAMAN || Spent(player))
        return false;

    for (uint32 const spellId : {SPELL_BLOODLUST, SPELL_HEROISM})
        if (player->HasSpell(spellId) && !player->GetSpellHistory()->HasCooldown(spellId))
            return true;

    return false;
}

bool& DoneIn(HalionState& state, HalionRealm realm)
{
    return realm == HalionRealm::Twilight ? state.lustInside : state.lustOutside;
}

bool Gathered(HalionState const& state, std::vector<Player*> const& members, HalionRealm realm, uint32 now)
{
    if (getMSTimeDiff(state.stageMs, now) >= GATHERED_LATEST_MS)
        return true;

    std::size_t wanted = 0;
    std::size_t there = 0;
    std::size_t strangers = 0;
    for (Player* member : members)
    {
        bool const here = RealmOf(member) == realm;
        auto const side = state.side.find(member->GetGUID());
        if (side == state.side.end() || side->second != realm)
        {
            strangers += here ? 1 : 0;
            continue;
        }

        ++wanted;
        there += here ? 1 : 0;
    }

    return there * 5 >= wanted * 4 && strangers * 5 <= there;
}

bool Due(HalionState const& state, Player* bot, std::vector<Player*> const& members, HalionRealm realm, uint32 now)
{
    HalionDragon const& dragon = DragonIn(state, realm);
    if (!dragon.active || !IsTankPlayer(PlayerOf(bot, dragon.victim)))
        return false;

    if (state.stage == HalionStage::Physical)
    {
        RsHalionPlan::RaidSize const size = SizeOf(bot);
        return size.big && size.heroic && getMSTimeDiff(dragon.victimSinceMs, now) >= TANK_HOLDS_MS;
    }

    if (state.stage == HalionStage::Twilight)
        return realm == HalionRealm::Twilight && dragon.healthPct <= LONE_SHAMAN_PCT &&
               std::count_if(members.begin(), members.end(), CanLust) == 1;

    Volley const volley = VolleyOf(state, now);
    return state.stage == HalionStage::Both && Gathered(state, members, realm, now) &&
           (realm == HalionRealm::Physical || volley.startsIn >= VOLLEY_CALM);
}
}

void UpdateLust(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    std::vector<ObjectGuid> lost;
    for (auto const& [guid, realm] : state.lust)
    {
        Player* shaman = PlayerOf(bot, guid);
        if (shaman && Spent(shaman))
            DoneIn(state, realm) = true;
        else if (!DoneIn(state, realm) && (!CanLust(shaman) || RealmOf(shaman) != realm))
            lost.push_back(guid);
    }

    for (ObjectGuid const& guid : lost)
        state.lust.erase(guid);

    for (HalionRealm const realm : {HalionRealm::Physical, HalionRealm::Twilight})
    {
        bool const dealt = std::any_of(state.lust.begin(), state.lust.end(),
                                       [realm](auto const& entry) { return entry.second == realm; });
        if (dealt || DoneIn(state, realm) || !Due(state, bot, members, realm, now))
            continue;

        for (Player* member : LivingIn(members, realm))
            if (CanLust(member))
            {
                state.lust.Set(member->GetGUID(), realm);
                break;
            }
    }
}

char const* GetHalionLust(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !state->lust.count(bot->GetGUID()) || !CanLust(bot))
        return nullptr;

    for (char const* name : {"heroism", "bloodlust"})
        if (botAI->CanCastSpell(name, bot))
            return name;

    return nullptr;
}

bool IsHalionLustHeld(PlayerbotAI* botAI) { return LiveState(botAI) != nullptr; }
}
