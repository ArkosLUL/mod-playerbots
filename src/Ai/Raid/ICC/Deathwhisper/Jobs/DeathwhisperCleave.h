/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERCLEAVE_H
#define PLAYERBOTS_ICCDEATHWHISPERCLEAVE_H

class PlayerbotAI;
struct Position;

namespace IccDeathwhisper
{
struct LdwState;

void LdwUpdateCleaveStand(PlayerbotAI* botAI, LdwState& state);
bool LdwCleaveWalk(PlayerbotAI* botAI, Position& spot);
bool LdwHoldsCleaveStand(PlayerbotAI* botAI);
}

#endif
