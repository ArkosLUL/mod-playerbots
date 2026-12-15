/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDESTACK_H
#define PLAYERBOTS_ICCPUTRICIDESTACK_H

#include "PutricideState.h"

namespace IccPutricide
{
void UpdateSlotHealers(PpState& st, std::vector<Player*> const& members);
bool IsSlotHealer(PpState const& st, Player* bot);
Position PreStackPoint(PpState const& st);
bool PreStacking(PpState const& st, Player* bot);
bool TransitionStackAt(PpState const& st, Player* bot, Position& at);
Player* StackVictim(PpState const& st, Player* bot);
bool StackDuty(PpState const& st, Player* bot);
void UpdateStay(PpState& st, Player* bot);
bool IsStaying(PpState const& st, Player* bot);

bool GetPpStackWalk(PlayerbotAI* botAI, Position& spot);
bool IsPpStacking(PlayerbotAI* botAI);
Creature* GetPpPetShare(PlayerbotAI* botAI);
uint32 GetPpFeignSpell(PlayerbotAI* botAI);
uint32 GetPpVictimBlink(PlayerbotAI* botAI, Position& toward);
}

#endif
