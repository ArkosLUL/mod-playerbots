/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGCOOLDOWNS_H
#define PLAYERBOTS_ICCLICHKINGCOOLDOWNS_H

#include <vector>

#include "Define.h"

class Player;
class PlayerbotAI;

namespace IccLichKing
{
bool IsLkValkyrBurstOpen(PlayerbotAI* botAI);
std::vector<char const*> const& LkValkyrCooldowns(Player* bot);
bool IsLkValkyrCooldownHeld(PlayerbotAI* botAI, char const* cooldown);

struct LkCooldownWait
{
    uint32 inMs = 0;
    uint32 berserkMs = 0;
};

LkCooldownWait LkCooldownsWait(PlayerbotAI* botAI);
bool MissesLkWait(Player* bot, uint32 spellId, LkCooldownWait const& wait);
bool TrinketMissesLkWait(Player* bot, LkCooldownWait const& wait);
}

#endif
