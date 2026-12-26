/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MaexxnaFight.h"

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"

#include <algorithm>

namespace NaxxMaexxna
{
namespace
{
constexpr uint32 NPC_MAEXXNA = 15952;
constexpr uint32 NPC_MAEXXNA_40 = 351006;
constexpr uint32 NPC_WEB_WRAP = 16486;
constexpr uint32 NPC_WEB_WRAP_40 = 351079;
constexpr uint32 NPC_SPIDERLING = 17055;
constexpr uint32 NPC_SPIDERLING_40 = 351088;

constexpr uint32 SPELL_WEB_WRAP_STUN = 28622;

constexpr Point SPAWN = {3511.4f, -3921.6f};
constexpr float SPAWN_YARDS = 8.0f;

RaidCreatureList creatures({3515.0f, -3885.0f, 300.0f, 0.0f}, 110.0f,
                           {NPC_MAEXXNA, NPC_MAEXXNA_40, NPC_WEB_WRAP, NPC_WEB_WRAP_40, NPC_SPIDERLING,
                            NPC_SPIDERLING_40});
RaidTickViews<FightView> tickViews;

std::vector<Creature*> Targets(Player* bot, std::vector<uint32> const& entries)
{
    std::vector<Creature*> found = creatures.All(bot, entries);
    std::erase_if(found, [](Creature* creature) { return !Selectable(creature); });
    std::sort(found.begin(), found.end(), [](Creature* lhs, Creature* rhs) { return lhs->GetGUID() < rhs->GetGUID(); });
    return found;
}

FightView Look(Player* bot)
{
    FightView view;
    std::vector<Creature*> const bosses = Targets(bot, {NPC_MAEXXNA, NPC_MAEXXNA_40});
    if (bosses.empty() || !bosses.front()->IsInCombat())
        return view;

    view.boss = bosses.front();
    view.spiderlings = Targets(bot, {NPC_SPIDERLING, NPC_SPIDERLING_40});
    view.cocoons = Targets(bot, {NPC_WEB_WRAP, NPC_WEB_WRAP_40});
    view.tanks = TanksOf(bot, view.boss);
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).boss; }

bool IsBossTank(Player* bot) { return Fighting(bot) && TankAt(ViewOf(bot).tanks, 0) == bot; }

bool IsSpiderTank(Player* bot) { return Fighting(bot) && TankAt(ViewOf(bot).tanks, 1) == bot; }

Player* HoldingTank(Player* bot)
{
    Player* holder = Fighting(bot) ? HeldBy(ViewOf(bot).boss) : nullptr;
    return holder && PlayerbotAI::IsTank(holder) ? holder : nullptr;
}

bool Wrapped(Player const* player) { return player->HasAura(SPELL_WEB_WRAP_STUN); }

bool AtHerSpawn(Creature const* boss) { return Distance(At(boss), SPAWN) <= SPAWN_YARDS; }

bool IsFightUnit(Unit* unit)
{
    uint32 const entry = unit->GetEntry();
    return entry == NPC_MAEXXNA || entry == NPC_MAEXXNA_40 || entry == NPC_WEB_WRAP || entry == NPC_WEB_WRAP_40 ||
           entry == NPC_SPIDERLING || entry == NPC_SPIDERLING_40;
}
}
