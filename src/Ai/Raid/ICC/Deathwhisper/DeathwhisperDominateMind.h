/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERDOMINATEMIND_H
#define PLAYERBOTS_ICCDEATHWHISPERDOMINATEMIND_H

class PlayerbotAI;
class Unit;

namespace IccDeathwhisper
{
void LdwUpdateCcDuties(PlayerbotAI* botAI);
Unit* LdwCcDuty(PlayerbotAI* botAI, char const*& spell, bool& waiting);
void LdwLeaveFormFor(PlayerbotAI* botAI, char const* spell);
bool LdwVictimInSplash(PlayerbotAI* botAI, float range);
}

#endif
