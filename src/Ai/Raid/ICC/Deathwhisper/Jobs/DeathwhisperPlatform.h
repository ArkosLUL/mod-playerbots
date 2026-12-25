/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERPLATFORM_H
#define PLAYERBOTS_ICCDEATHWHISPERPLATFORM_H

class Player;
class PlayerbotAI;
class Unit;
struct Position;

namespace IccDeathwhisper
{
struct LdwState;

bool LdwOnPlatformDuty(Player* bot);
bool LdwPlatformReaches(Player* bot, LdwState const& state, Unit* unit);
bool LdwHoldsPlatform(PlayerbotAI* botAI);
bool LdwPlatformWalk(PlayerbotAI* botAI, Position& spot);
Player* LdwFrostTrapHunter(PlayerbotAI* botAI);
bool LdwFrostTrapDue(PlayerbotAI* botAI);
}

#endif
