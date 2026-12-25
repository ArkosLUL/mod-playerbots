/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionBuffs.h"

#include <array>

#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidPredictiveHealing.h"

namespace RsHalion
{
namespace
{
struct TankBuff
{
    uint8 classId = 0;
    char const* spell = nullptr;
    bool ownCopy = false;
    bool isPreHeal = false;
};

constexpr std::array<TankBuff, 3> TANK_BUFFS = {{{CLASS_PALADIN, "beacon of light", true, false},
                                                 {CLASS_PALADIN, "sacred shield", false, true},
                                                 {CLASS_SHAMAN, "earth shield", false, false}}};

bool GoesInside(HalionState const& state, Player* bot)
{
    auto const side = state.side.find(bot->GetGUID());
    return state.stage == HalionStage::Twilight && side != state.side.end() && side->second == HalionRealm::Twilight;
}

Player* TankOfRealm(HalionState const& state, Player* bot)
{
    HalionRealm const realm = RealmOf(bot);
    bool const inside = realm == HalionRealm::Twilight || GoesInside(state, bot);
    Player* holder = HolderOf(state, bot, inside ? Duty::TwilightTank : Duty::PhysicalTank);
    if (holder && RealmOf(holder) == realm)
        return holder;

    HalionDragon const& dragon = DragonIn(state, realm);
    Player* victim = dragon.active ? PlayerOf(bot, dragon.victim) : nullptr;
    return IsTankPlayer(victim) ? victim : nullptr;
}

bool IsOnTheNextTank(PlayerbotAI* botAI, HalionState const& state, Player* tank, char const* spell)
{
    Player* bot = botAI->GetBot();
    Player* next = HolderOf(state, bot, Duty::TwilightTank);
    return next && next != tank && next->InSamePhase(bot) && botAI->HasAura(spell, next, false, true);
}
}

Player* GetHalionTankBuff(PlayerbotAI* botAI, std::string& spell)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !IsDutyBot(bot) || !IsHealer(bot))
        return nullptr;

    Player* tank = TankOfRealm(*state, bot);
    if (!tank || !PredictiveHealing::InHealReach(bot, tank))
        return nullptr;

    for (TankBuff const& buff : TANK_BUFFS)
    {
        if (buff.classId != bot->getClass() || botAI->HasAura(buff.spell, tank, false, buff.ownCopy) ||
            (buff.isPreHeal && IsOnTheNextTank(botAI, *state, tank, buff.spell)) ||
            !botAI->CanCastSpell(buff.spell, tank))
            continue;

        spell = buff.spell;
        return tank;
    }

    return nullptr;
}

bool IsHalionTankBuffOwned(PlayerbotAI* botAI)
{
    return LiveState(botAI) && IsDutyBot(botAI->GetBot()) && IsHealer(botAI->GetBot());
}
}
