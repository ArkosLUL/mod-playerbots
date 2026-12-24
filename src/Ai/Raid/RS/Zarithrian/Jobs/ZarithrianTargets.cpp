/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ZarithrianTargets.h"

#include <algorithm>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "Timer.h"
#include "ZarithrianCommon.h"
#include "ZarithrianTanks.h"

using namespace RsMiniboss;

namespace RsZarithrian
{
namespace
{
constexpr float ADD_RANGE = 100.0f;
constexpr float STRAY_RANGE = 40.0f;
constexpr float MELEE_ADD_RANGE = 20.0f;
constexpr uint32 PICKUP_GRACE_MS = 3000;

bool IsReady(ZarithrianState const& state, Creature* add, uint32 now)
{
    auto const seen = state.addSeenMs.find(add->GetGUID());
    return TankHolding(add) || (seen != state.addSeenMs.end() && getMSTimeDiff(seen->second, now) >= PICKUP_GRACE_MS);
}

void PickFocus(ZarithrianState& state, Player* bot, Creature* boss, uint32 now)
{
    if (CreatureOf(bot, state.focus.Get()) &&
        std::find(state.adds.begin(), state.adds.end(), state.focus.Get()) != state.adds.end())
        return;

    Creature* pick = nullptr;
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = CreatureOf(bot, guid);
        if (add && IsReady(state, add, now) &&
            (!pick || add->GetExactDist2d(boss) < pick->GetExactDist2d(boss)))
            pick = add;
    }

    state.focus = pick ? pick->GetGUID() : ObjectGuid::Empty;
}

Creature* AddInMelee(ZarithrianState const& state, Player* bot, Creature* boss)
{
    Creature* focus = CreatureOf(bot, state.focus.Get());
    if (focus && focus->GetExactDist2d(boss) <= MELEE_ADD_RANGE)
        return focus;

    uint32 const now = getMSTime();
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = CreatureOf(bot, guid);
        if (add && add->GetExactDist2d(boss) <= MELEE_ADD_RANGE && IsReady(state, add, now))
            return add;
    }

    return nullptr;
}

Creature* TankAdd(ZarithrianState const& state, Player* bot, Creature* boss)
{
    Creature* loose = ZarithrianLooseAdd(state, bot, boss);
    if (loose && bot->IsWithinMeleeRange(loose))
        return loose;

    Creature* focus = CreatureOf(bot, state.focus.Get());
    if (focus && focus->GetVictim() == bot)
        return focus;

    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = CreatureOf(bot, guid);
        if (add && add->GetVictim() == bot)
            return add;
    }

    return loose;
}
}

void TrackZarithrianAdds(ZarithrianState& state, PlayerbotAI* botAI, Creature* boss, uint32 now)
{
    std::vector<ObjectGuid> adds;
    for (Creature* add : CreaturesNear(boss, {NPC_ONYX_FLAMECALLER}, ADD_RANGE))
        if (add->IsInCombat())
            adds.push_back(add->GetGUID());

    Creature* stray = EngagedCharscale(botAI);
    if (stray && stray->GetExactDist2d(boss) <= STRAY_RANGE)
        adds.push_back(stray->GetGUID());

    state.adds = adds;
    state.landed = static_cast<uint32>(adds.size());
    for (ObjectGuid const& guid : adds)
        state.addSeenMs.emplace(guid, now);

    state.phase = boss->GetHealthPct() <= RS_BOSS_BURN_PCT ? ZAR_PHASE_BURN
                  : adds.empty()                           ? ZAR_PHASE_ALONE
                                                           : ZAR_PHASE_ADDS;
    PickFocus(state, botAI->GetBot(), boss, now);
}

Unit* GetZarithrianTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = bot->IsAlive() ? GetZarithrian(botAI) : nullptr;
    ZarithrianState const* state = boss ? StateOf(bot) : nullptr;
    bool const tank = IsTankPlayer(bot);
    if (!state || (!tank && !IsRaidDpsBot(bot)))
        return nullptr;

    char const* why = "add";
    Unit* pick = nullptr;
    if (tank)
        pick = state->seat.tank == bot->GetGUID() || boss->GetVictim() == bot ? nullptr : TankAdd(*state, bot, boss);
    else
    {
        pick = GetRaidHumanSkull(botAI, &IsZarithrianUnit);
        if (pick)
            why = "skull";
        else if (state->phase.Get() == ZAR_PHASE_ADDS)
            pick = PlayerbotAI::IsMelee(bot) ? AddInMelee(*state, bot, boss) : CreatureOf(bot, state->focus.Get());
    }

    if (!pick && !state->yields.count(bot->GetGUID()))
    {
        why = "boss";
        pick = boss;
    }

    NoteDerived(bot, "zar.target", pick ? why : "none");
    return pick;
}
}
