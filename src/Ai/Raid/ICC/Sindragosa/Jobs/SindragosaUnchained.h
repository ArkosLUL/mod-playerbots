/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSAUNCHAINED_H
#define PLAYERBOTS_ICCSINDRAGOSAUNCHAINED_H

#include <string>
#include <vector>

#include "SindragosaState.h"

namespace IccSindragosa
{
void AssignUnchained(SgState& st, Player* bot, std::vector<Player*> const& members, Creature* boss, uint32 now);
void CutStoppedCasts(SgState const& st, std::vector<Player*> const& members, Creature* boss, uint32 now);
void UpdateHolds(SgState& st, SgBotState& bs, Player* bot, Creature* boss, uint32 now);
void UpdateUnchainedSpot(SgState& st, SgBotState& bs, Player* bot);
void NoteUnchained(SgState const& st, SgBotState const& bs, Player* bot);
std::string CarrierSlotName(uint16 slot);
bool HealsFromPlace(SgState const& st, Player* bot);
HealDuty HealPlaceDuty(SgState const& st, Player* bot);
float HealthPctAfterBacklash(Player* member, uint32 moreStacks = 0);
std::vector<Position> BacklashHazards(SgState const& st, Player* bot);

bool IsSgUnchainedHeld(PlayerbotAI* botAI);
bool IsSgWrathHeld(PlayerbotAI* botAI);
bool IsSgCarrierSparing(PlayerbotAI* botAI, bool totem);
uint32 GetSgPurge(PlayerbotAI* botAI, bool& drop);
}

#endif
