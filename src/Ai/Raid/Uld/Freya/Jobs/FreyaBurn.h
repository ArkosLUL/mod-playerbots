/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDFREYABURN_H
#define PLAYERBOTS_ULDFREYABURN_H

#include "FreyaCommon.h"

namespace UldFreya
{
struct FreyaBurnState;

void UpdateFreyaBurn(FreyaBurnState& burn, Unit* freya);

bool IsFreyaBurn(PlayerbotAI* botAI);

bool TakesFreyaInBurn(PlayerbotAI* botAI);

Position GetFreyaBurnSpore(PlayerbotAI* botAI);

bool IsFreyaBurnBossParked(Player* tank, Unit* boss, Position const& spore);

Position GetFreyaBurnTankSpot(Player* tank, Unit* boss, Position const& spore);

bool IsFreyaBurnTankSpotOpen(PlayerbotAI* botAI, Position const& spot);

Position GetFreyaBurnMeleeSpot(PlayerbotAI* botAI);

bool IsFreyaBurnMeleeDue(PlayerbotAI* botAI, Position const& spot);

bool IsFreyaBurnMeleeStanding(PlayerbotAI* botAI);

bool IsFreyaBurnReachHeld(PlayerbotAI* botAI);

bool IsFreyaBurnTankStanding(PlayerbotAI* botAI);
}

#endif
