/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GluthFight.h"
#include "Creature.h"
#include "NaxxSpellIds.h"
#include "Player.h"

namespace NaxxGluth
{
namespace
{
constexpr uint32 NPC_GLUTH = 15932;
constexpr uint32 NPC_GLUTH_40 = 351004;
constexpr uint32 NPC_ZOMBIE_CHOW = 16360;
constexpr uint32 NPC_ZOMBIE_CHOW_40 = 351069;

constexpr uint32 SPELL_ENRAGE_10 = 28371;
constexpr uint32 SPELL_ENRAGE_25 = 54427;
constexpr uint32 SPELL_DECIMATE_10 = 28374;
constexpr uint32 SPELL_DECIMATE_25 = 54426;

constexpr float DECIMATED_PCT = 10.0f;
constexpr float ALMOST_DOWN_PCT = 20.0f;

RaidCreatureList creatures({3296.0f, -3143.0f, 297.0f, 0.0f}, 90.0f,
                           {NPC_GLUTH, NPC_GLUTH_40, NPC_ZOMBIE_CHOW, NPC_ZOMBIE_CHOW_40});
RaidTickViews<FightView> tickViews;

FightView Look(Player* bot)
{
    FightView view;
    std::vector<Creature*> const bosses = creatures.All(bot, {NPC_GLUTH, NPC_GLUTH_40});
    if (bosses.empty() || !bosses.front()->IsInCombat())
        return view;

    view.boss = bosses.front();
    for (Creature* zombie : creatures.All(bot, {NPC_ZOMBIE_CHOW, NPC_ZOMBIE_CHOW_40}))
        (zombie->GetHealthPct() <= DECIMATED_PCT ? view.low : view.healthy).push_back(zombie);
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).boss != nullptr; }

bool Enraged(Player* bot)
{
    return NaxxSpellIds::HasAnyAura(ViewOf(bot).boss, {SPELL_ENRAGE_10, SPELL_ENRAGE_25});
}

bool Decimating(Player* bot)
{
    return NaxxSpellIds::HasAnyAura(ViewOf(bot).boss, {SPELL_DECIMATE_10, SPELL_DECIMATE_25});
}

bool AlmostDown(Player* bot) { return Fighting(bot) && ViewOf(bot).boss->GetHealthPct() <= ALMOST_DOWN_PCT; }

bool IsFightUnit(Unit* unit)
{
    uint32 const entry = unit->GetEntry();
    return entry == NPC_GLUTH || entry == NPC_GLUTH_40 || entry == NPC_ZOMBIE_CHOW || entry == NPC_ZOMBIE_CHOW_40;
}
}
