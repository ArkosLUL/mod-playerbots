/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JormungarsThreat.h"

#include "GenericSpellActions.h"
#include "NorthrendBeastsState.h"
#include "NorthrendBeastsTanks.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr float WORM_THREAT_CAP = 0.9f;
constexpr float WORM_THREAT_RELEASE = 0.8f;
constexpr float WORM_AREA_THREAT_REACH = 30.0f;
static_assert(WORM_THREAT_RELEASE < WORM_THREAT_CAP && WORM_THREAT_CAP < 1.1f,
              "the brake holds short of the 110% that takes a worm off a tank in melee range");

struct WormRedirect
{
    Player* holder = nullptr;
    Creature* worm = nullptr;
};

WormRedirect RedirectOf(Player* bot)
{
    bool const hunter = bot->getClass() == CLASS_HUNTER;
    JormungarsState const* state =
        bot->IsAlive() && (hunter || bot->getClass() == CLASS_ROGUE) ? WormsOf(bot) : nullptr;
    if (!state || !state->engaged)
        return {};

    BeastsTankDuty duty = HOLD_MOBILE_WORM;
    if (hunter)
    {
        std::vector<Player*> hunters = Raiders(bot);
        std::erase_if(hunters, [](Player* raider) { return !raider->IsAlive() || raider->getClass() != CLASS_HUNTER; });
        auto const self = std::ranges::find(hunters, bot);
        if (self == hunters.end())
            return {};

        if ((self - hunters.begin()) % 2)
            duty = HOLD_STATIONARY_WORM;
    }

    WormRedirect redirect{HolderOf(bot, duty), BeastOf(bot, duty)};
    if (duty == HOLD_STATIONARY_WORM && (!redirect.holder || !redirect.worm))
        redirect = {HolderOf(bot, HOLD_MOBILE_WORM), BeastOf(bot, HOLD_MOBILE_WORM)};

    auto const& [holder, worm] = redirect;
    if (!holder || !worm || !holder->IsAlive() || holder == bot)
        return {};

    bool const chargesLeft = hunter && bot->HasAura(SPELL_MISDIRECTION_PROC);
    return !IsWormSubmerged(worm) && worm->GetVictim() == holder && !chargesLeft ? WormRedirect() : redirect;
}

uint8 BrakeOf(JormungarsState const& state, Player* bot)
{
    auto const held = state.brake.find(bot->GetGUID());
    return held != state.brake.end() ? held->second : 0;
}
}

Player* RedirectTank(Player* bot) { return RedirectOf(bot).holder; }

Unit* RedirectDump(Player* bot)
{
    Creature* worm = RedirectOf(bot).worm;
    return worm && !IsWormSubmerged(worm) ? worm : nullptr;
}

void UpdateWormBrake(Player* bot, JormungarsState& state)
{
    if (!state.engaged || !IsRaidDpsBot(bot))
        return;

    uint8 const bits = BrakeOf(state, bot);
    uint8 next = 0;
    for (std::size_t slot = 0; bot->IsAlive() && slot < SLOT_COUNT; ++slot)
    {
        Creature* worm = state.worms[slot].Up() ? bot->GetMap()->GetCreature(state.worms[slot].guid) : nullptr;
        Player* holder = worm ? HolderOf(bot, DutyOfBeast(bot, worm)) : nullptr;
        if (!holder || holder == bot)
            continue;

        uint8 const bit = static_cast<uint8>(1u << slot);
        float const top = worm->GetThreatMgr().GetThreat(holder);
        float const own = worm->GetThreatMgr().GetThreat(bot);
        float const share = (bits & bit) ? WORM_THREAT_RELEASE : WORM_THREAT_CAP;
        if (top > 0.0f && own > 0.0f && own >= share * top)
            next |= bit;
    }

    if (next != bits)
        state.brake.Set(bot->GetGUID(), next);
}

bool BrakesWormThreat(Player* bot, Action* action, RaidSplashCache& splash)
{
    JormungarsState const* state = WormsOf(bot);
    uint8 const bits = state && state->engaged && IsRaidDpsBot(bot) ? BrakeOf(*state, bot) : 0;
    if (!bits || !action || dynamic_cast<CastHealingSpellAction*>(action))
        return false;

    auto const braked = [&](auto const& test)
    {
        for (std::size_t slot = 0; slot < SLOT_COUNT; ++slot)
            if ((bits & (1u << slot)) && test(state->worms[slot]))
                return true;

        return false;
    };
    auto const reaches = [&braked](Unit* from)
    {
        return braked([from](WormRead const& worm)
                      { return worm.pos.GetExactDist2d(from) <= WORM_AREA_THREAT_REACH; });
    };
    Unit* target = action->GetTarget();
    Unit* aimed = target ? target : CurrentTargetOf(bot);
    if (aimed && braked([aimed](WormRead const& worm) { return worm.guid == aimed->GetGUID(); }))
        return true;

    return IsRaidAreaDamage(AiOf(bot), action, splash) && (reaches(bot) || (aimed && reaches(aimed)));
}
}
