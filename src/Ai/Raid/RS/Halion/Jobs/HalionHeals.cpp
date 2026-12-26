/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionHeals.h"

#include "HalionCarriers.h"
#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
constexpr uint32 HEAL_AFTER_TANK_MS = 1500;

Player* HurtCarrierOf(HalionState const& state, Player* healer)
{
    for (auto const& [guid, carrier] : state.carriers)
    {
        Player* player = PlayerOf(healer, guid);
        if (player && player != healer && player->InSamePhase(healer) && AwaitsHealth(carrier, player) &&
            NearestHealerTo(player, true) == healer &&
            healer->GetExactDist(player) <= sPlayerbotAIConfig.HealDistance && healer->IsWithinLOSInMap(player))
            return player;
    }

    return nullptr;
}
}

Player* NearestHealerTo(Player* player, bool paladins)
{
    Player* nearest = nullptr;
    for (Player* member : LivingIn(MembersOf(player), RealmOf(player)))
        if (member != player && IsDutyBot(member) && IsHealer(member) &&
            (paladins || member->getClass() != CLASS_PALADIN) &&
            (!nearest || member->GetExactDist(player) < nearest->GetExactDist(player)))
            nearest = member;

    return nearest;
}

Player* GetHalionRealmHealTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    HalionState const* state = LiveState(botAI);
    if (!state || !IsDutyBot(bot) || !IsHealer(bot))
        return nullptr;

    if (Player* carrier = HurtCarrierOf(*state, bot))
        return carrier;

    Unit* pick = botAI->GetAiObjectContext()->GetValue<Unit*>("party member to heal")->Get();
    if (!pick || pick->InSamePhase(bot))
        return nullptr;

    Player* lowest = nullptr;
    for (Player* member : LivingIn(MembersOf(bot), RealmOf(bot)))
        if (member->GetHealthPct() < static_cast<float>(sPlayerbotAIConfig.AlmostFullHealth) &&
            (!lowest || member->GetHealthPct() < lowest->GetHealthPct()) &&
            bot->GetExactDist(member) <= sPlayerbotAIConfig.HealDistance && bot->IsWithinLOSInMap(member))
            lowest = member;

    return lowest;
}

bool IsHalionHealEarly(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || state->stage != HalionStage::Physical || !IsDutyBot(bot) || !IsHealer(bot))
        return false;

    HalionDragon const& dragon = state->physical;
    bool const tanked = dragon.heldMs && getMSTimeDiff(dragon.heldMs, getMSTime()) >= HEAL_AFTER_TANK_MS;
    return !dragon.released && !tanked;
}
}
