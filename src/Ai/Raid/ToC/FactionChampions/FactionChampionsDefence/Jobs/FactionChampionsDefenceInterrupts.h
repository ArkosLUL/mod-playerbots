/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEINTERRUPTS_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEINTERRUPTS_H

#include <vector>

#include "FactionChampionsDefenceCommon.h"

namespace ToCFactionChampionsFight
{
KickDuty KeepOrElectKicker(FactionChampionsDefenceState const& state, std::vector<Member> const& members,
                           Unit* warlock);

SpellAt<char const*> ChannelInterruptOrder(Player* bot);
}

#endif
