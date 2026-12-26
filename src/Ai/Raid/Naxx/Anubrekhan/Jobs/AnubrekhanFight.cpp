/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubrekhanFight.h"

#include "Creature.h"
#include "Map.h"
#include "NaxxSpellIds.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "Spell.h"

#include <algorithm>

namespace NaxxAnubrekhan
{
namespace
{
constexpr uint32 NPC_ANUBREKHAN = 15956;
constexpr uint32 NPC_ANUBREKHAN_40 = 351009;
constexpr uint32 NPC_CRYPT_GUARD = 16573;
constexpr uint32 NPC_CRYPT_GUARD_40 = 351082;
constexpr uint32 NPC_CORPSE_SCARAB = 16698;
constexpr uint32 NPC_CORPSE_SCARAB_40 = 351083;

constexpr uint32 SPELL_LOCUST_SWARM_10 = 28785;
constexpr uint32 SPELL_LOCUST_SWARM_25 = 54021;
constexpr float SWARM_REACH_10 = 25.0f;
constexpr float SWARM_REACH = 30.0f;
constexpr float LOST_BELOW_FLOOR = 10.0f;

RaidCreatureList creatures({ROOM_CENTRE.x, ROOM_CENTRE.y, FLOOR_Z, 0.0f}, 90.0f,
                           {NPC_ANUBREKHAN, NPC_ANUBREKHAN_40, NPC_CRYPT_GUARD, NPC_CRYPT_GUARD_40, NPC_CORPSE_SCARAB,
                            NPC_CORPSE_SCARAB_40});
RaidTickViews<FightView> tickViews;

std::vector<Creature*> Fighters(Player* bot, std::vector<uint32> const& entries)
{
    std::vector<Creature*> found = creatures.All(bot, entries);
    std::erase_if(found,
                  [](Creature* creature)
                  {
                      return !creature->IsInCombat() || !Selectable(creature) ||
                             creature->GetPositionZ() < FLOOR_Z - LOST_BELOW_FLOOR;
                  });
    std::sort(found.begin(), found.end(), [](Creature* lhs, Creature* rhs) { return lhs->GetGUID() < rhs->GetGUID(); });
    return found;
}

FightView Look(Player* bot)
{
    FightView view;
    std::vector<Creature*> const bosses = Fighters(bot, {NPC_ANUBREKHAN, NPC_ANUBREKHAN_40});
    if (bosses.empty())
        return view;

    view.boss = bosses.front();
    view.guards = Fighters(bot, {NPC_CRYPT_GUARD, NPC_CRYPT_GUARD_40});
    view.scarabs = Fighters(bot, {NPC_CORPSE_SCARAB, NPC_CORPSE_SCARAB_40});
    view.tanks = TanksOf(bot, view.boss);

    Spell const* cast = view.boss->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    view.casting =
        cast && NaxxSpellIds::MatchesAnySpellId(cast->GetSpellInfo(), {SPELL_LOCUST_SWARM_10, SPELL_LOCUST_SWARM_25});
    view.swarming = NaxxSpellIds::HasAnyAura(view.boss, {SPELL_LOCUST_SWARM_10, SPELL_LOCUST_SWARM_25});
    view.swarmReach = IsSmallRaid(bot) ? SWARM_REACH_10 : SWARM_REACH;
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).boss; }

bool IsBossTank(Player* bot) { return Fighting(bot) && TankAt(ViewOf(bot).tanks, 0) == bot; }

bool IsGuardTank(Player* bot) { return Fighting(bot) && PlayerbotAI::IsTank(bot) && !IsBossTank(bot); }

bool HoldsSlot(Player* bot) { return Fighting(bot) && StandsOff(bot); }

bool IsFreeMelee(Player* bot) { return Fighting(bot) && IsRaidDpsBot(bot) && !HoldsSlot(bot); }

bool IsGuard(Unit const* unit)
{
    return unit && (unit->GetEntry() == NPC_CRYPT_GUARD || unit->GetEntry() == NPC_CRYPT_GUARD_40);
}

bool IsFightUnit(Unit* unit)
{
    uint32 const entry = unit->GetEntry();
    return IsGuard(unit) || entry == NPC_ANUBREKHAN || entry == NPC_ANUBREKHAN_40 || entry == NPC_CORPSE_SCARAB ||
           entry == NPC_CORPSE_SCARAB_40;
}

bool IsSmallRaid(Player* bot) { return bot->GetMap()->GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL; }
}
