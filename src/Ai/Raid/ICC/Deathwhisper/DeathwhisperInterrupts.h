/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERINTERRUPTS_H
#define PLAYERBOTS_ICCDEATHWHISPERINTERRUPTS_H

class Player;
class PlayerbotAI;
class Unit;

namespace IccDeathwhisper
{
char const* LdwReadyInterrupt(Player* bot, Unit* boss);
bool LdwIsFrostboltInterrupter(PlayerbotAI* botAI);
}

#endif
