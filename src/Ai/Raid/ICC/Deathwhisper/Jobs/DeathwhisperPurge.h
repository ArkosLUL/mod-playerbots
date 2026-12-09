/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERPURGE_H
#define PLAYERBOTS_ICCDEATHWHISPERPURGE_H

class Creature;
class PlayerbotAI;

namespace IccDeathwhisper
{
struct LdwState;

void LdwUpdatePurges(PlayerbotAI* botAI, LdwState& state);
Creature* LdwPurgeDuty(PlayerbotAI* botAI, char const*& spell);
}

#endif
