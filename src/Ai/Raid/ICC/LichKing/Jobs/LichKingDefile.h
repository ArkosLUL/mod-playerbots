/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGDEFILE_H
#define PLAYERBOTS_ICCLICHKINGDEFILE_H

#include <string>
#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
std::vector<PuddleInfo> PuddlesSeen(Player* bot);
bool PuddleFouls(LateState const& st, Position const& p);
bool PuddleTrips(LateState const& st, Position const& p);
bool SegmentClear(std::vector<PuddleInfo> const& puddles, Position const& from, Position const& to,
                  Position const* inside = nullptr);
bool PlanStep(LateState const& st, Player* bot, Position const& dest, Position& out);
void DetectDefileCast(LateState& st, Player* bot, uint32 now);
bool ValkyrGrabDue(LateState const& st, uint32 now);
void UpdateValkyrDue(LateState& st, Player* bot, uint32 now);
bool IsLkSpreeHeld(PlayerbotAI* botAI);
void UpdateSpread(LateState& st, Player* bot, IccLichKingPhaseId phase);
bool DefileWalk(LateState& st, LateBot& bs, Player* bot, Position const* prefer, uint32 now, LateWalkKind& kind,
                Position& spot, std::string& note);
}

#endif
