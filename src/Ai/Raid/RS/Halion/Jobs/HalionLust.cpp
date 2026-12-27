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

bool Due(HalionState const& state, Player* bot, uint32 now)
{
    HalionDragon const& dragon = state.physical;
    return state.stage == HalionStage::Physical && dragon.active && IsTankPlayer(PlayerOf(bot, dragon.victim)) &&
           getMSTimeDiff(dragon.victimSinceMs, now) >= TANK_HOLDS_MS;
}
}

void UpdateLust(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    std::vector<ObjectGuid> lost;
    for (auto const& [guid, realm] : state.lust)
    {
        Player* shaman = PlayerOf(bot, guid);
        if (shaman && Spent(shaman))
            state.lustDone = true;
        else if (!state.lustDone && (!CanLust(shaman) || state.stage != HalionStage::Physical))
            lost.push_back(guid);
    }

    for (ObjectGuid const& guid : lost)
        state.lust.erase(guid);

    if (!state.lust.empty() || state.lustDone || !Due(state, bot, now))
        return;

    auto const shaman = std::find_if(members.begin(), members.end(), CanLust);
    if (shaman != members.end())
        state.lust.Set((*shaman)->GetGUID(), HalionRealm::Physical);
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
