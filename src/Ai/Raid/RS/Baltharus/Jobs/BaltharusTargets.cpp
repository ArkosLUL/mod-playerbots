/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BaltharusTargets.h"

#include "BaltharusCommon.h"
#include "BaltharusState.h"
#include "BaltharusTanks.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"

using namespace RsMiniboss;

namespace RsBaltharus
{
namespace
{
Unit* TankTarget(BaltharusState const& state, Player* bot, Creature* boss, char const*& why)
{
    if (state.bossSeat.tank == bot->GetGUID() || boss->GetVictim() == bot)
    {
        why = "boss";
        return boss;
    }

    std::vector<Creature*> const clones = BaltharusClonesOf(state, bot);
    if (!clones.empty())
    {
        why = "clone";
        for (Creature* clone : clones)
            if (clone->GetVictim() != bot)
                return clone;

        return clones.front();
    }

    if (Creature* stray = CreatureOf(bot, state.stray))
    {
        why = "stray";
        return stray;
    }

    why = "boss";
    return state.yields.count(bot->GetGUID()) ? nullptr : boss;
}
}

Unit* GetBaltharusTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = bot->IsAlive() ? GetBaltharus(botAI) : nullptr;
    BaltharusState const* state = boss ? StateOf(bot) : nullptr;
    if (!state)
        return nullptr;

    char const* why = "none";
    Unit* pick = nullptr;
    if (IsTankPlayer(bot))
        pick = TankTarget(*state, bot, boss, why);
    else if (IsRaidDpsBot(bot))
    {
        why = "skull";
        pick = GetRaidHumanSkull(botAI, &IsBaltharusUnit);
        if (!pick && boss->GetHealthPct() > RS_BOSS_BURN_PCT)
        {
            why = "stray";
            pick = CreatureOf(bot, state->stray);
        }

        if (!pick)
        {
            why = "boss";
            pick = boss;
        }
    }
    else
        return nullptr;

    NoteDerived(bot, "bal.target", pick ? why : "none");
    return pick;
}
}
