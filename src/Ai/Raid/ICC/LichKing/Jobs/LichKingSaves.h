/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGSAVES_H
#define PLAYERBOTS_ICCLICHKINGSAVES_H

#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
Aura* ReaperOn(Player* member, Creature* boss);
bool HasReaper(Player* member, Creature* boss);
bool ReaperKills(LkState const& st, Player* tank, Creature* boss, uint32 staleMs = 0);
bool FrenzyOn(LkState const& st, Player* tank);
bool SiphonHigh(LkState const& st, Player* tank, Creature* boss);
bool IsSaved(Player* tank);
bool StrikesHarder(Player* tank, Creature* boss);
uint32 StrongSave(PlayerbotAI* botAI);

void AssignSaves(LkState& st, Player* bot, std::vector<Player*> const& members, Creature* boss, uint32 now);
void AssignMomentSaves(LkState& st, Player* bot, std::vector<Player*> const& members, Creature* boss, uint32 now);
void AssignReaperExternal(LkState& st, Player* bot, std::vector<Player*> const& members, Creature* boss);
void AssignDrainSave(LkState& st, Player* bot, std::vector<Player*> const& members);
uint32 OwnSave(LkState const& st, Player* tank);
char const* HumanSaveCall(LkState const& st, Player* tank, Creature* boss, uint32 now);

Unit* GetLkReaperExternal(PlayerbotAI* botAI, uint32& spellId);
bool IsLkMomentExternalDue(PlayerbotAI* botAI);
bool IsLkExternalHeld(PlayerbotAI* botAI);
bool IsLkSaveHeld(PlayerbotAI* botAI);
bool IsLkSacrificeHeld(PlayerbotAI* botAI);
}

#endif
