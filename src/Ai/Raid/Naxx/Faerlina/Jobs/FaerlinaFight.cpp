/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FaerlinaFight.h"

#include "Creature.h"
#include "Map.h"
#include "NaxxSpellIds.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellAuras.h"

#include <algorithm>

namespace NaxxFaerlina
{
namespace
{
constexpr uint32 NPC_FAERLINA = 15953;
constexpr uint32 NPC_FAERLINA_40 = 351007;
constexpr uint32 NPC_WORSHIPPER = 16506;
constexpr uint32 NPC_WORSHIPPER_40 = 351081;
constexpr uint32 NPC_FOLLOWER = 16505;
constexpr uint32 NPC_FOLLOWER_40 = 351080;

constexpr uint32 SPELL_FRENZY_10 = 28798;
constexpr uint32 SPELL_FRENZY_25 = 54100;
constexpr uint32 SPELL_EMBRACE_10 = 28732;
constexpr uint32 SPELL_EMBRACE_25 = 54097;

RaidCreatureList creatures({SPAWN.x, SPAWN.y, FLOOR_Z, 0.0f}, 80.0f,
                           {NPC_FAERLINA, NPC_FAERLINA_40, NPC_WORSHIPPER, NPC_WORSHIPPER_40, NPC_FOLLOWER,
                            NPC_FOLLOWER_40});
RaidTickViews<FightView> tickViews;

std::vector<Creature*> Fighters(Player* bot, std::vector<uint32> const& entries)
{
    std::vector<Creature*> found = creatures.All(bot, entries);
    std::erase_if(found, [](Creature* creature)
                  { return !creature->IsInCombat() || !Selectable(creature) || creature->IsCharmed(); });
    std::sort(found.begin(), found.end(), [](Creature* lhs, Creature* rhs) { return lhs->GetGUID() < rhs->GetGUID(); });
    return found;
}

bool HeldByAPlayer(Creature* worshipper)
{
    Unit* charmer = worshipper->GetCharmer();
    return charmer && charmer->IsPlayer() && !IsDutyBot(charmer->ToPlayer());
}

FightView Look(Player* bot)
{
    FightView view;
    std::vector<Creature*> const bosses = Fighters(bot, {NPC_FAERLINA, NPC_FAERLINA_40});
    if (bosses.empty())
        return view;

    view.boss = bosses.front();
    view.worshippers = Fighters(bot, {NPC_WORSHIPPER, NPC_WORSHIPPER_40});
    view.followers = Fighters(bot, {NPC_FOLLOWER, NPC_FOLLOWER_40});
    view.tanks = TanksOf(bot, view.boss);
    view.frenzied = NaxxSpellIds::HasAnyAura(view.boss, {SPELL_FRENZY_10, SPELL_FRENZY_25});

    std::vector<Creature*> const everyWorshipper = creatures.All(bot, {NPC_WORSHIPPER, NPC_WORSHIPPER_40});
    view.playerControls = std::any_of(everyWorshipper.begin(), everyWorshipper.end(), &HeldByAPlayer);

    Aura const* embrace = view.boss->GetAura(SPELL_EMBRACE_10);
    embrace = embrace ? embrace : view.boss->GetAura(SPELL_EMBRACE_25);
    if (embrace)
        view.embracedForMs = static_cast<uint32>(std::max(0, embrace->GetMaxDuration() - embrace->GetDuration()));
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).boss; }

bool IsBossTank(Player* bot) { return Fighting(bot) && TankAt(ViewOf(bot).tanks, 0) == bot; }

bool IsWorshipperTank(Player* bot)
{
    return !ViewOf(bot).worshippers.empty() && TankAt(ViewOf(bot).tanks, 1) == bot;
}

bool IsFollowerTank(Player* bot) { return !ViewOf(bot).followers.empty() && TankAt(ViewOf(bot).tanks, 2) == bot; }

bool StandsOff(Player* player)
{
    return !PlayerbotAI::IsTank(player) && (PlayerbotAI::IsRanged(player) || PlayerbotAI::IsHeal(player));
}

bool IsWorshipper(Unit const* unit)
{
    return unit && (unit->GetEntry() == NPC_WORSHIPPER || unit->GetEntry() == NPC_WORSHIPPER_40);
}

bool IsFightUnit(Unit* unit)
{
    uint32 const entry = unit->GetEntry();
    return IsWorshipper(unit) || entry == NPC_FAERLINA || entry == NPC_FAERLINA_40 || entry == NPC_FOLLOWER ||
           entry == NPC_FOLLOWER_40;
}

bool CharmsWorshippers(Player* bot) { return bot->GetMap()->GetDifficulty() == RAID_DIFFICULTY_25MAN_NORMAL; }

bool WaitsForFrenzy(Player* bot) { return bot->GetMap()->GetDifficulty() == RAID_DIFFICULTY_10MAN_HEROIC; }
}
