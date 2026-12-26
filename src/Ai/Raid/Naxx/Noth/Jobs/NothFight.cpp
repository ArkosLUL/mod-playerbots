/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NothFight.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include <algorithm>

namespace NaxxNoth
{
namespace
{
constexpr uint32 NPC_NOTH = 15954;
constexpr uint32 NPC_NOTH_40 = 351008;
constexpr std::array<std::array<uint32, 2>, 3> ADDS = {{{16981, 351085}, {16983, 351086}, {16984, 351087}}};

RaidCreatureList creatures({2684.94f, -3502.53f, 261.35f, 0.0f}, 90.0f,
                           {NPC_NOTH, NPC_NOTH_40, ADDS[0][0], ADDS[0][1], ADDS[1][0], ADDS[1][1], ADDS[2][0],
                            ADDS[2][1]});
RaidTickViews<FightView> tickViews;

FightView Look(Player* bot)
{
    FightView view;
    std::vector<Creature*> const bosses = creatures.All(bot, {NPC_NOTH, NPC_NOTH_40});
    if (bosses.empty() || !bosses.front()->IsInCombat())
        return view;

    view.boss = bosses.front();
    view.balcony = view.boss->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    for (std::size_t kind = 0; kind < ADDS.size(); ++kind)
        view.adds[kind] = creatures.All(bot, {ADDS[kind][0], ADDS[kind][1]});
    view.tanks = TanksOf(bot, view.boss);
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).boss != nullptr; }

bool IsFightUnit(Unit* unit)
{
    uint32 const entry = unit->GetEntry();
    return entry == NPC_NOTH || entry == NPC_NOTH_40 ||
           std::any_of(ADDS.begin(), ADDS.end(),
                       [entry](auto const& entries) { return entry == entries[0] || entry == entries[1]; });
}

bool Is40PlayerBoss(Creature* boss) { return boss->GetEntry() == NPC_NOTH_40; }

Player* BossTank(Player* bot) { return TankAt(ViewOf(bot).tanks, 0); }

Player* AddTank(Player* bot)
{
    Player* tank = TankAt(ViewOf(bot).tanks, 1);
    return tank ? tank : BossTank(bot);
}

bool OwnsAdds(Player* bot) { return PlayerbotAI::IsTank(bot) && (bot != BossTank(bot) || bot == AddTank(bot)); }

bool HeldByTank(Unit* unit)
{
    Player* victim = HeldBy(unit);
    return victim && PlayerbotAI::IsTank(victim);
}
}
