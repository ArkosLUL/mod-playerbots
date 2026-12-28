/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONTHREAT_H
#define PLAYERBOTS_RSHALIONTHREAT_H

#include "HalionState.h"
#include <vector>

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace RsHalion
{
struct HalionBrake
{
    float from = 0.0f;
    float until = 0.0f;
};

HalionBrake BrakeOf(HalionDragon const& dragon, uint32 now);

void UpdateRelease(HalionState& state, Player* bot, uint32 now);
void UpdateHold(HalionState& state, Player* bot);
void UpdateBalance(HalionState& state, std::vector<Player*> const& members, uint32 now);
bool IsSecondDealer(HalionState const& state, Player* bot, bool rangedOnly);

bool RedirectRuns(Player* bot);
bool WaitsForOutsideTank(HalionState const& state, Player* bot, uint32 now);
bool WaitsForIgnite(HalionState const& state, Player* bot, uint32 now);
bool AimsAtLanding(HalionState const& state, Player const* player);
bool OwnsDragon(HalionState const& state, Player const* player);
bool LuresDragon(HalionState const& state, Player* player);
Creature* GetHalionHeldDragon(PlayerbotAI* botAI);

Player* GetHalionRedirectTank(PlayerbotAI* botAI);
bool IsHalionTricksOwned(PlayerbotAI* botAI);
Unit* GetHalionRedirectDump(PlayerbotAI* botAI);
bool IsHalionAiming(PlayerbotAI* botAI);
Creature* GetHalionMisdirected(PlayerbotAI* botAI);
float GetHalionShotSaving(PlayerbotAI* botAI);

Creature* GetHalionPull(PlayerbotAI* botAI, std::vector<char const*>& spells);
bool SavesHalionPull(PlayerbotAI* botAI);

Unit* GetHalionTauntTarget(PlayerbotAI* botAI);
Player* GetHalionDefended(PlayerbotAI* botAI);
}

#endif
