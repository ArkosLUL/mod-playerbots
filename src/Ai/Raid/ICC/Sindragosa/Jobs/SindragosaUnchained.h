/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSAUNCHAINED_H
#define PLAYERBOTS_ICCSINDRAGOSAUNCHAINED_H

#include <vector>

#include "SindragosaState.h"

namespace IccSindragosa
{
void AssignUnchained(SgState& st, Player* bot, std::vector<Player*> const& members);
void CutStoppedCasts(SgState const& st, std::vector<Player*> const& members, Creature* boss);
void UpdateHolds(SgState& st, SgBotState& bs, Player* bot, Creature* boss);
void UpdateUnchainedSpot(SgState& st, SgBotState& bs, Player* bot);
void NoteUnchained(SgState const& st, SgBotState const& bs, Player* bot);
std::vector<Position> BacklashHazards(SgState const& st, Player* bot);
std::vector<Position> ProbedNodesWithin(Position const& center, float within);

bool IsSgUnchainedHeld(PlayerbotAI* botAI);
uint32 GetSgPurge(PlayerbotAI* botAI, bool& drop);
}

#endif
