/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEDISPELS_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEDISPELS_H

#include <vector>

#include "FactionChampionsDefenceCommon.h"

namespace ToCFactionChampionsFight
{
void UpdateCcDispels(FactionChampionsDefenceState& state, std::vector<Member> const& members);
void UpdateMassDispel(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members,
                      Unit* killTarget);
void UpdatePurge(FactionChampionsDefenceState& state, std::vector<Member> const& members,
                 std::vector<Unit*> const& champions, Unit* killTarget);

SpellAt<char const*> CcDispelOrder(Player* bot);
SpellAt<char const*> MassDispelOrder(Player* bot);
bool CastMassDispel(Player* bot);
SpellAt<char const*> PurgeOrder(Player* bot);
bool CarriesUnstableAffliction(Unit* unit);
}

#endif
