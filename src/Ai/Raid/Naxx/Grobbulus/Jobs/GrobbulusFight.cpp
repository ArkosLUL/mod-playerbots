/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GrobbulusFight.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include <algorithm>

namespace NaxxGrobbulus
{
namespace
{
constexpr uint32 NPC_GROBBULUS = 15931;
constexpr uint32 NPC_GROBBULUS_40 = 351003;
constexpr uint32 NPC_CLOUD = 16363;
constexpr uint32 NPC_CLOUD_40 = 351089;
constexpr uint32 NPC_FALLOUT_SLIME = 16290;
constexpr uint32 NPC_FALLOUT_SLIME_40 = 351067;

constexpr uint32 SPELL_MUTATING_INJECTION = 28169;

constexpr float ROOM_RADIUS = 110.0f;
constexpr float CLOUD_START_YARDS = 2.0f;
constexpr float CLOUD_GROWTH = 1.2f;

RaidCreatureList creatures({ROOM_CENTER.x, ROOM_CENTER.y, FLOOR_Z, 0.0f}, ROOM_RADIUS,
                           {NPC_GROBBULUS, NPC_GROBBULUS_40, NPC_CLOUD, NPC_CLOUD_40, NPC_FALLOUT_SLIME,
                            NPC_FALLOUT_SLIME_40});
RaidTickViews<FightView> tickViews;

FightView Look(Player* bot)
{
    FightView view;
    std::vector<Creature*> const bosses = creatures.All(bot, {NPC_GROBBULUS, NPC_GROBBULUS_40});
    if (bosses.empty() || !bosses.front()->IsInCombat())
        return view;

    view.boss = bosses.front();
    view.clouds = creatures.All(bot, {NPC_CLOUD, NPC_CLOUD_40});
    view.slimes = creatures.All(bot, {NPC_FALLOUT_SLIME, NPC_FALLOUT_SLIME_40});
    return view;
}

float CloudRadius(Creature* cloud)
{
    return CLOUD_START_YARDS + CLOUD_GROWTH * (cloud->GetCombatReach() - CLOUD_START_YARDS);
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).boss != nullptr; }

bool Injected(Player* member) { return member->HasAura(SPELL_MUTATING_INJECTION); }

bool IsFightUnit(Unit* unit)
{
    uint32 const entry = unit->GetEntry();
    return entry == NPC_GROBBULUS || entry == NPC_GROBBULUS_40 || entry == NPC_FALLOUT_SLIME ||
           entry == NPC_FALLOUT_SLIME_40;
}

Player* MainTank(Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    Player* holder = boss ? HeldBy(boss) : nullptr;
    return holder && PlayerbotAI::IsTank(holder) ? holder : TankAt(TanksOf(bot, boss), 0);
}

float HisBearing(Player* bot) { return Bearing(ROOM_CENTER, At(ViewOf(bot).boss)); }

bool InCloud(Player* bot, Point at, float margin)
{
    std::vector<Creature*> const& clouds = ViewOf(bot).clouds;
    return std::any_of(clouds.begin(), clouds.end(), [at, margin](Creature* cloud)
                       { return Distance(At(cloud), at) < CloudRadius(cloud) + margin; });
}
}
