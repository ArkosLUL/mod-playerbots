/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PatchwerkFight.h"
#include "Creature.h"
#include "Player.h"

namespace NaxxPatchwerk
{
namespace
{
constexpr uint32 NPC_PATCHWERK = 16028;
constexpr uint32 NPC_PATCHWERK_40 = 351028;

constexpr float FRENZY_PCT = 5.0f;

RaidCreatureList creatures({3198.0f, -3190.0f, 294.1f, 0.0f}, 130.0f, {NPC_PATCHWERK, NPC_PATCHWERK_40});
RaidTickViews<FightView> tickViews;

FightView Look(Player* bot)
{
    FightView view;
    std::vector<Creature*> const bosses = creatures.All(bot, {NPC_PATCHWERK, NPC_PATCHWERK_40});
    view.boss = !bosses.empty() && bosses.front()->IsInCombat() ? bosses.front() : nullptr;
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).boss != nullptr; }

bool InFrenzy(Player* bot) { return Fighting(bot) && ViewOf(bot).boss->GetHealthPct() <= FRENZY_PCT; }

bool IsFightUnit(Unit* unit) { return unit->GetEntry() == NPC_PATCHWERK || unit->GetEntry() == NPC_PATCHWERK_40; }
}
