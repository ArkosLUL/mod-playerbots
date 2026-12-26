/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONCOMMON_H
#define PLAYERBOTS_RSHALIONCOMMON_H

#include <string>
#include <vector>

#include "HalionPlan.h"
#include "HalionState.h"
#include "ObjectGuid.h"
#include "Position.h"

class Creature;
class Player;
class PlayerbotAI;
class Spell;
class Unit;
class WorldObject;

namespace RsHalion
{
inline constexpr float HALION_FLOOR = 72.9f;
inline constexpr Point HALION_HOME{3156.0f, 533.811f};

bool IsDutyBot(Player* player);
bool IsTankPlayer(Player* player);
bool IsHealer(Player* player);
bool IsHeroicRaid(Player* bot);
bool IsBigHeroic(Player* bot);
RsHalionPlan::RaidSize SizeOf(Player* bot);

Point At(WorldObject const* object);
Position Spot(Point point);
float RunSpeed(Player* player);

HalionRealm RealmOf(Unit const* unit);
bool HasCombustion(Unit const* unit);
bool HasConsumption(Unit const* unit);

std::vector<Player*> MembersOf(Player* bot);
std::vector<Player*> LivingIn(std::vector<Player*> const& members, HalionRealm realm);
Player* PlayerOf(Player* bot, ObjectGuid guid);
Creature* UnitOf(Player* bot, ObjectGuid guid);

HalionState const* LiveState(PlayerbotAI* botAI);
HalionDragon const& DragonIn(HalionState const& state, HalionRealm realm);
Creature* DragonUnit(HalionState const& state, Player* bot);
Spell* BreathCast(Creature* dragon);
Duty DutyOf(HalionState const& state, Player const* player);
Player* HolderOf(HalionState const& state, Player* bot, Duty job);
void DealPlaces(HalionPlaces& places, std::vector<ObjectGuid> const& crew);

Cutter CutterNow(HalionState const& state, uint32 now);
uint32 NextVolleyMs(HalionState const& state);
RsHalionPlan::Volley VolleyOf(HalionState const& state, uint32 now);

void NoteDerived(Player* bot, char const* key, std::string const& value);
}

#endif
