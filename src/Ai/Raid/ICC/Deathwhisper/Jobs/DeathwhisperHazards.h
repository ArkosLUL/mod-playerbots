/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERHAZARDS_H
#define PLAYERBOTS_ICCDEATHWHISPERHAZARDS_H

#include <optional>
#include <vector>

#include "DeathwhisperCommon.h"

namespace IccDeathwhisper
{
struct LdwState;

std::vector<LdwHazard> LdwHazardsFor(PlayerbotAI* botAI);
std::optional<uint32> LdwShadeLeadMs(Player* member, LdwState const& state);
void LdwBreakShadeCasts(Player* bot, LdwState& state);
LdwHazardKind LdwDodgeKind(PlayerbotAI* botAI);
bool LdwNearHazard(PlayerbotAI* botAI);
std::vector<LdwHazard> LdwDarkReckoningHazards(PlayerbotAI* botAI);
bool LdwDarkReckoningDodging(PlayerbotAI* botAI);
Position FindLdwDodgeSpot(Player* bot, Unit* target, std::vector<LdwHazard> const& hazards, LdwHazardKind kind);
Creature* LdwShadeChasing(PlayerbotAI* botAI);
Position FindLdwShadeEscape(Player* bot, Unit* shade, std::vector<LdwHazard> const& hazards);
Position FindLdwChaserEscape(Player* bot, Unit* chaser, float contact, float clear,
                             std::vector<LdwHazard> const& hazards);
bool LdwShadeEscapeHolds(Player* bot, Unit* shade, std::vector<LdwHazard> const& hazards, Position const& end);
bool LdwShadeNitroDue(Player* bot);
}

#endif
