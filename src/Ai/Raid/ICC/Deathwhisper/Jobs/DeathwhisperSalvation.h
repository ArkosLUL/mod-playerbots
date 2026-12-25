/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERSALVATION_H
#define PLAYERBOTS_ICCDEATHWHISPERSALVATION_H

class Creature;
class Player;
class PlayerbotAI;

namespace IccDeathwhisper
{
struct LdwState;

void LdwUpdateSalvations(PlayerbotAI* botAI, Creature* boss, LdwState& state);
Player* LdwSalvationDuty(PlayerbotAI* botAI);
}

#endif
