/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDETARGETS_H
#define PLAYERBOTS_ICCPUTRICIDETARGETS_H

#include <vector>

#include "Define.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace IccPutricide
{
struct PpState;

void UpdateGate(PpState& st, bool heroic, uint32 now);
bool IsPpGateHolding(PpState const& st);
void UpdateBrake(PpState& st, Player* bot, Creature* boss);

Unit* GetPpTarget(PlayerbotAI* botAI);
bool IsPpBraked(PlayerbotAI* botAI);
bool IsPpMinionOnHeldBoss(PlayerbotAI* botAI);
bool StopPpMinionsOnHeldBoss(PlayerbotAI* botAI);

bool IsPpPetHeld(PlayerbotAI* botAI);
bool IsPpPetBuffing(Player* bot);
bool HoldPpPetBuffs(Player* bot, bool held, std::vector<uint32>& heldBuffs);
}

#endif
