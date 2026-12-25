/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESTANKS_H
#define PLAYERBOTS_ICCBLOODPRINCESTANKS_H

#include <vector>

#include "BloodPrincesState.h"

namespace IccBloodPrinces
{
Player* OwnerOf(BpcState const& st, Player* bot, uint8 bit);
bool SplitsPrincePair(Player* bot);
bool LeadsOwnPrinces(Player* bot, uint8 owned);
void AssignTanks(BpcState& st, std::vector<Player*> const& members, bool split);
Creature* OwnedPick(PlayerbotAI* botAI, uint8 owned, char const*& why);
Unit* GetBpcPrinceToTaunt(PlayerbotAI* botAI);
Player* GetBpcDefenseTarget(PlayerbotAI* botAI);
bool IsBpcFrostHolder(PlayerbotAI* botAI);
bool IsBpcFrostPresenceDue(PlayerbotAI* botAI);
void AssignMisdirect(BpcState& st, Player* bot, std::vector<Player*> const& members, uint32 now);
void EndMisdirect(BpcState const& st, Player* bot, uint32 now);
Creature* MisdirectPick(BpcState const& st, Player* bot);
Player* GetBpcMisdirectTarget(PlayerbotAI* botAI);
bool IsBpcMisdirector(PlayerbotAI* botAI);
}

#endif
