/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSMINIBOSS_H
#define PLAYERBOTS_RSMINIBOSS_H

#include <initializer_list>
#include <string>
#include <vector>

#include "Define.h"
#include "ObjectGuid.h"
#include "Position.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace RsMiniboss
{
constexpr float RS_TAUNT_RANGE = 30.0f;
constexpr float RS_TANK_DEFENSIVE_PCT = 40.0f;
constexpr float RS_TANK_LAST_RESORT_PCT = 25.0f;
constexpr float RS_BOSS_BURN_PCT = 10.0f;

struct Stand
{
    uint8 id = 0;
    Position spot;
    bool held = false;
    bool parked = false;
    bool urgent = false;
};

struct Walk
{
    Position spot;
    bool urgent = false;
};

struct TankSeat
{
    ObjectGuid tank;
    uint32 looseMs = 0;
    bool loose = false;
};

bool IsDutyBot(Player* player);
bool IsTankPlayer(Player* player);
bool IsHealer(Player* player);
bool IsBackline(Player* player);
bool IsDutyTank(Player* player);
std::vector<Player*> MembersOnMap(Player* bot);
std::vector<Player*> TankOrder(std::vector<Player*> const& members);
Player* PlayerOf(Player* bot, ObjectGuid const& guid);
Creature* CreatureOf(Player* bot, ObjectGuid const& guid);
std::vector<Creature*> CreaturesNear(Unit* centre, std::vector<uint32> const& entries, float range);
bool IsCharscale(Unit* unit);
Creature* EngagedCharscale(PlayerbotAI* botAI);

uint32 Stacks(Unit* unit, uint32 spellId);
bool Casting(Unit* unit, std::initializer_list<uint32> spellIds);
Player* TankHolding(Creature* unit);

void SeatTank(TankSeat& seat, Creature* unit, std::vector<Player*> const& tanks,
              std::vector<ObjectGuid> const& busy, uint32 now);
char const* TauntName(Player* player);
uint32 HumanTauntSpell(Player* player);
bool TauntUsable(Player* member);
bool SpellUsable(Player* member, char const* name);
bool AreaTauntReady(Player* bot, Creature* unit);
bool TauntDue(Player* bot, Creature* unit, bool area = false, bool offHuman = false);
bool CastAreaTaunt(PlayerbotAI* botAI, Creature* unit);
bool OverThreat(Player* bot, Creature* unit, bool yielding);
bool CallHumanTank(Player* sender, Player* human, uint32 spellId, std::string const& why, char const* key);

bool Due(uint32& lastMs, uint32 now, uint32 intervalMs);
void HoldStand(Stand& stand, Player* bot, bool wanted, uint8 id, Position const& spot, bool urgent = false);
bool StandWalk(Stand const* stand, Walk& walk);
Position Around(Position const& centre, float degrees, float distance);
Position OnFloor(Player* bot, Position const& spot);
bool FloorWay(Player* bot, Position const& from, Position const& wanted, Position& spot);

void NoteDerived(Player* bot, char const* key, std::string const& value);
}

#endif
