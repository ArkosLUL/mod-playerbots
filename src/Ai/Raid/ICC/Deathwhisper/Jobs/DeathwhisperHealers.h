/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERHEALERS_H
#define PLAYERBOTS_ICCDEATHWHISPERHEALERS_H

class Player;
class PlayerbotAI;
struct Position;

namespace IccDeathwhisper
{
struct LdwState;

void LdwUpdateHealerStand(PlayerbotAI* botAI, LdwState& state);
bool LdwHealerWalk(PlayerbotAI* botAI, Position& spot);
Player* LdwHealFirst(PlayerbotAI* botAI);
}

#endif
