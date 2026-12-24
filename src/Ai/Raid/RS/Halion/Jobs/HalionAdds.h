/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONADDS_H
#define PLAYERBOTS_RSHALIONADDS_H

#include <vector>

class Player;
class PlayerbotAI;
class Unit;

namespace RsHalion
{
void RsHalionCollectAdds(PlayerbotAI* botAI, std::vector<Unit*>& adds);
bool RsHalionAnyAddAlive(PlayerbotAI* botAI);
bool RsHalionTanksAdds(PlayerbotAI* botAI, Player* bot);
bool RsHalionAssistTankAsMelee(PlayerbotAI* botAI);
}

#endif
