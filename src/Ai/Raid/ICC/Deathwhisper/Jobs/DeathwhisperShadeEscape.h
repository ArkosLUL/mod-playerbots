/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERSHADEESCAPE_H
#define PLAYERBOTS_ICCDEATHWHISPERSHADEESCAPE_H

class Creature;
class Player;
class PlayerbotAI;

namespace IccDeathwhisper
{
struct LdwState;

void LdwUpdateShadeFrees(PlayerbotAI* botAI, Creature* boss, LdwState& state);
Player* LdwShadeFreeDuty(PlayerbotAI* botAI, char const*& spell);
char const* LdwShadeEscapeSpell(PlayerbotAI* botAI);
void LdwEndIceBlock(Player* bot, LdwState& state);
}

#endif
