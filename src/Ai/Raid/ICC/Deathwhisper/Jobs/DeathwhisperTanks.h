/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERTANKS_H
#define PLAYERBOTS_ICCDEATHWHISPERTANKS_H

#include <string>
#include <vector>

class Creature;
class Player;
class PlayerbotAI;
class Unit;
struct Position;

namespace IccDeathwhisper
{
struct LdwState;

Unit* LdwLooseAddToTaunt(PlayerbotAI* botAI);
bool LdwSwapTaunt(PlayerbotAI* botAI);
Player* LdwRedirectTank(PlayerbotAI* botAI);

bool LdwDoorStand(PlayerbotAI* botAI, Position& spot);
bool LdwDoorWalk(PlayerbotAI* botAI, Position& spot);
bool LdwDoorWalkStale(PlayerbotAI* botAI);
bool LdwHoldsDoor(PlayerbotAI* botAI);
bool LdwDragsToCenter(PlayerbotAI* botAI);
bool LdwCenterWalk(PlayerbotAI* botAI, Position& spot);
bool LdwBarrierHeld(PlayerbotAI* botAI);
bool LdwPickupNitroDue(PlayerbotAI* botAI);
bool LdwTakeoverWindow(PlayerbotAI* botAI);
bool LdwHoldsTankCooldowns(PlayerbotAI* botAI);
char const* LdwTakeoverCooldown(PlayerbotAI* botAI);
std::vector<std::string> const& LdwTankDamageCooldowns();

void LdwUpdatePickup(Player* bot, Creature* boss, LdwState& state);
void LdwUpdateMisdirect(PlayerbotAI* botAI, Creature* boss, LdwState& state);
Unit* LdwMisdirectDuty(PlayerbotAI* botAI, Player*& tank);
}

#endif
