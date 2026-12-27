/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONHEALS_H
#define PLAYERBOTS_RSHALIONHEALS_H

#include <string>

class Player;
class PlayerbotAI;

namespace RsHalion
{
Player* NearestHealerTo(Player* player, bool paladins);
Player* GetHalionRealmHealTarget(PlayerbotAI* botAI);
Player* GetHalionGroupHeal(PlayerbotAI* botAI, std::string& spell);
Player* GetHalionChainHeal(PlayerbotAI* botAI, std::string& spell);
bool GetHalionSelfHeal(PlayerbotAI* botAI, std::string& spell);
bool IsHalionHealEarly(PlayerbotAI* botAI);
}

#endif
