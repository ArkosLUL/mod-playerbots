/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEFOCUS_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEFOCUS_H

#include <vector>

#include "FactionChampionsDefenceCommon.h"
#include "RaidDefensive.h"

namespace ToCFactionChampionsFight
{
void UpdateFocusClock(FactionChampionsDefenceState& state, Player* bot, std::vector<Unit*> const& champions,
                      uint32 now);
void UpdateHealthLog(FactionChampionsDefenceState& state, std::vector<Member> const& members, uint32 now);

RaidPersonalPick PersonalPick(Player* bot);
bool UsePersonal(Player* bot);
ObjectGuid NextFocus(Player* bot);
}

#endif
