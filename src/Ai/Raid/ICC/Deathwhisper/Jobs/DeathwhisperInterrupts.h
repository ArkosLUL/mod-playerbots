/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERINTERRUPTS_H
#define PLAYERBOTS_ICCDEATHWHISPERINTERRUPTS_H

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace IccDeathwhisper
{
struct LdwState;

char const* LdwReadyInterrupt(Player* bot, Unit* target);
bool LdwIsFrostboltInterrupter(PlayerbotAI* botAI);
void LdwUpdateKickPlan(PlayerbotAI* botAI, LdwState& state);
void LdwUpdateBoltKicks(PlayerbotAI* botAI, Creature* boss, LdwState& state);
Creature* LdwBoltKickDuty(PlayerbotAI* botAI);
int LdwAdherentSpot(Unit* add);
Creature* LdwSpotAdherent(PlayerbotAI* botAI);
}

#endif
