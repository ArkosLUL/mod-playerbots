/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSATANKS_H
#define PLAYERBOTS_ICCSINDRAGOSATANKS_H

#include <vector>

#include "SindragosaState.h"

namespace IccSindragosa
{
std::vector<Player*> RankedTanks(std::vector<Player*> const& members);
void AssignTanks(SgState& st, Player* bot, std::vector<Player*> const& members, std::vector<Player*> const& tanks,
                 Creature* boss);
void UpdateSwap(SgState& st, Player* bot, std::vector<Player*> const& tanks, Creature* boss, uint32 now);
void UpdateBrake(SgState& st, Player* bot, Creature* boss);
void NoteSwap(SgState const& st, Player* bot);
void CallHumanTank(SgState& st, Player* sender, Creature* boss, uint32 now);

Unit* GetSgTauntTarget(PlayerbotAI* botAI, bool& swap);
char const* GetSgTankStance(PlayerbotAI* botAI);

uint32 GetSgTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsSgTankDefensiveHeld(PlayerbotAI* botAI);
bool IsSgTricksHeld(PlayerbotAI* botAI);
}

#endif
