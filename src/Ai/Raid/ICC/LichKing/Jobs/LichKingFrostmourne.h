/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGFROSTMOURNE_H
#define PLAYERBOTS_ICCLICHKINGFROSTMOURNE_H

#include <string>
#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
constexpr uint32 LATE_SPELL_SOUL_RIP = 69397;

void FrostmourneWalk(LateState& st, Player* bot, LateWalkKind& kind, Position& spot, float& unpark,
                     std::string& bombNote);
bool CanStandInSword(LateState const& st, Player* bot, uint32 stayMs, uint32 now);
void HarvestDuty(LateState const& st, LateBot& bs, PlayerbotAI* botAI, std::string& note);

void WardenWalk(LateState const& st, Player* bot, LateWalkKind& kind, Position& spot);
void BreakForRip(LateState const& st, Player* bot, std::vector<Player*> const& members);

LateBot const* GetLkHarvestDuty(PlayerbotAI* botAI, Unit*& target);
bool CastLkWardenNuke(PlayerbotAI* botAI, Unit* warden);
bool IsLkFormHeld(PlayerbotAI* botAI);
bool IsLkBearHeld(PlayerbotAI* botAI);
}

#endif
