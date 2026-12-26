/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSASUPPORT_H
#define PLAYERBOTS_ICCSINDRAGOSASUPPORT_H

#include <string>
#include <vector>

#include "RaidDefensive.h"
#include "SindragosaState.h"

namespace IccSindragosa
{
void AssignFreedom(SgState& st, Player* bot, std::vector<Player*> const& members, Creature* boss, uint32 now);
void AssignCover(SgState& st, Player* bot, std::vector<Player*> const& members, Creature* boss, uint32 now);
void DropCostlyHand(SgState const& st, Player* bot);
void AssignRaidCover(SgState& st, std::vector<Player*> const& members, Creature* boss, uint32 now);
void AssignSpareMastery(SgState& st, std::vector<Player*> const& members, Creature* boss, uint32 now);

Unit* GetSgFreedomTarget(PlayerbotAI* botAI);
Unit* GetSgCoverTarget(PlayerbotAI* botAI, std::string& spell);
Player* GetSgCoveredHolder(PlayerbotAI* botAI);
bool IsSgSpiritSaved(PlayerbotAI* botAI, Unit* target);
Unit* GetSgBeaconHealTarget(PlayerbotAI* botAI, std::string& spell);
Unit* GetSgFlyInShieldTarget(PlayerbotAI* botAI, std::string& spell);
RaidCover GetSgRaidCover(PlayerbotAI* botAI);
bool IsSgHymnSaved(PlayerbotAI* botAI);
}

#endif
