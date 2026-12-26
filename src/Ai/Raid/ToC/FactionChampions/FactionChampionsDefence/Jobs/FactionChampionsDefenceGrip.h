/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEGRIP_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEGRIP_H

#include <optional>
#include <utility>
#include <vector>

#include "FactionChampionsChain.h"
#include "FactionChampionsDefenceCommon.h"
#include "FactionChampionsWalk.h"

namespace ToCFactionChampionsFight
{
void UpdateGrip(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members,
                std::vector<Unit*> const& champions, Unit* killTarget, uint32 now);
void UpdateGuard(FactionChampionsDefenceState& state, Player* bot, std::vector<Unit*> const& champions);

std::optional<Position> GripStand(Unit* target, Position const& packCentre);
GripOrder DeathGripOrder(Player* bot);
bool GripPending(Player* bot);
bool GripHeld(Player* bot);
bool WalkToDeathGrip(ChampionsWalk& walk, Player* bot);
bool WalkToChainGrip(ChampionsWalk& walk, Player* bot);

bool SpellHolds(uint32 spellId);
std::optional<std::pair<uint32, bool>> PetAutocastSwitch(Player* bot);
bool TogglePetAutocast(Player* bot);
}

#endif
