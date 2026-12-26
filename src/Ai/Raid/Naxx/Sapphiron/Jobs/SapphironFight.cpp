/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SapphironFight.h"
#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include <algorithm>

namespace NaxxSapphiron
{
namespace
{
constexpr uint32 NPC_SAPPHIRON = 15989;
constexpr uint32 NPC_SAPPHIRON_40 = 351018;
constexpr uint32 SPELL_ICEBOLT_STUN = 28522;

RaidCreatureList creatures({3522.4f, -5236.8f, 137.7f, 0.0f}, 110.0f, {NPC_SAPPHIRON, NPC_SAPPHIRON_40});
RaidTickViews<FightView> tickViews;

FightView Look(Player* bot)
{
    FightView view;
    std::vector<Creature*> const bosses = creatures.All(bot, {NPC_SAPPHIRON, NPC_SAPPHIRON_40});
    auto const engaged = std::find_if(bosses.begin(), bosses.end(), [](Creature* boss)
                                      { return Selectable(boss) && boss->IsInCombat(); });
    if (engaged == bosses.end())
        return view;

    view.boss = *engaged;
    view.tanks = TanksOf(bot, view.boss);
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).boss; }

bool IsBossTank(Player* bot) { return Fighting(bot) && TankAt(ViewOf(bot).tanks, 0) == bot; }

bool IsSmallRaid(Player* bot) { return bot->GetMap()->GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL; }

bool VictimsGiveCover(Player* bot) { return Fighting(bot) && ViewOf(bot).boss->GetEntry() == NPC_SAPPHIRON_40; }

bool Frozen(Player const* player) { return player->HasAura(SPELL_ICEBOLT_STUN); }
}
