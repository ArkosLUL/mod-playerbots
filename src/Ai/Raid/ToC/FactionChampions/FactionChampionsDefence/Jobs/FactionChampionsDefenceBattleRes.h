/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEBATTLERES_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEBATTLERES_H

#include <vector>

#include "FactionChampionsDefenceCommon.h"

namespace ToCFactionChampionsFight
{
void UpdateBattleRes(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members,
                     std::vector<Unit*> const& champions);

SpellAt<uint32> BattleResOrder(Player* bot);
bool CastBattleRes(Player* bot);
bool FactionChampionsCorpseCrowded(PlayerbotAI* botAI);
}

#endif
