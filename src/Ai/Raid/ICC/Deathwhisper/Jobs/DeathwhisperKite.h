/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERKITE_H
#define PLAYERBOTS_ICCDEATHWHISPERKITE_H

#include "Position.h"

class Creature;
class Player;
class PlayerbotAI;

namespace IccDeathwhisper
{
bool LdwIsDeformed(Creature* add);
bool LdwDeformedOnNonTank(Creature* add);
float LdwDeformedTrigger(Creature* add, Player* member);
Creature* LdwDeformedOn(PlayerbotAI* botAI);
bool LdwKitesDeformed(PlayerbotAI* botAI);
bool LdwKiteDue(PlayerbotAI* botAI);
Position FindLdwKiteSpot(PlayerbotAI* botAI);
}

#endif
