/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONCOMMON_H
#define PLAYERBOTS_RSHALIONCOMMON_H

class Group;
class Player;
class PlayerbotAI;
class Unit;

namespace RsHalion
{
bool RsHalionEngaged(PlayerbotAI* botAI);
bool RsHalionInTwilight(Player* bot);
Unit* RsHalionTwilightBoss(PlayerbotAI* botAI);
Unit* RsHalionAnyPhysicalBoss(PlayerbotAI* botAI);
bool RsHalionIsPhase3(PlayerbotAI* botAI);

Player* RsHalionPickTank(Group* group, bool (*filter)(Player* member));
Player* RsHalionTwilightTank(PlayerbotAI* botAI);
Player* RsHalionBossTank(PlayerbotAI* botAI);
}

#endif
