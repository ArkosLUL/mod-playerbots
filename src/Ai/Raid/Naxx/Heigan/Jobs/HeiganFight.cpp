/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HeiganFight.h"
#include "Creature.h"
#include "HeiganState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"

namespace NaxxHeigan
{
namespace
{
constexpr uint32 NPC_HEIGAN = 15936;
constexpr uint32 NPC_HEIGAN_40 = 351005;

RaidCreatureList creatures({2775.5f, -3686.0f, 273.67f, 0.0f}, 80.0f, {NPC_HEIGAN, NPC_HEIGAN_40});
RaidTickViews<FightView> tickViews;

FightView Look(Player* bot)
{
    FightView view;
    std::vector<Creature*> const bosses = creatures.All(bot, {NPC_HEIGAN, NPC_HEIGAN_40});
    if (bosses.empty() || !bosses.front()->IsInCombat())
        return view;

    view.boss = bosses.front();
    view.tanks = TanksOf(bot, view.boss);
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).boss != nullptr; }

Player* BossTank(Player* bot) { return TankAt(ViewOf(bot).tanks, 0); }

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

Unit* HeiganTarget(Player* bot)
{
    return PicksTarget(bot) && !AwaitsLead(HeiganStateOf(bot).lead, bot) ? ViewOf(bot).boss : nullptr;
}
}
