/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODQUEENTANKS_H
#define PLAYERBOTS_ICCBLOODQUEENTANKS_H

#include <vector>

#include "BloodQueenState.h"

namespace IccBloodQueen
{
void AssignTanks(BqlState& st, Player* bot, std::vector<Player*> const& members);
void UpdateMirrorLink(BqlState& st, std::vector<Player*> const& members);
void PlanFirstVampire(BqlState& st, std::vector<Player*> const& members, Creature* queen, uint32 now);
Player* PlannedFirstVampire(BqlState const& st, Player* bot);
bool IsFirstVampireMisdirect(BqlState const& st, Player* bot);
bool FirstVampireTransferDone(BqlState& st, Player* bot);
void NoteOpeningHold(BqlState const& st, Player* bot);
Unit* GetBqlTauntTarget(PlayerbotAI* botAI);
char const* GetBqlTankStance(PlayerbotAI* botAI);
bool IsBqlOpeningHold(PlayerbotAI* botAI);
bool IsBqlMainTankBubbleHeld(PlayerbotAI* botAI);
bool IsBqlRedirecter(PlayerbotAI* botAI);
bool IsBqlFirstVampireHunter(PlayerbotAI* botAI);
bool IsBqlPlannedFirstVampire(PlayerbotAI* botAI);
bool IsBqlFirstBiteAhead(PlayerbotAI* botAI);
Player* GetBqlRedirectTank(PlayerbotAI* botAI);
bool IsBqlRedirectDue(PlayerbotAI* botAI);
}

#endif
