/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSCHEATS_H
#define PLAYERBOTS_RSCHEATS_H

#include <initializer_list>

#include "Define.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

void RsCheatForceThreat(PlayerbotAI* botAI, char const* key, Unit* target);
void RsCheatAddThreat(PlayerbotAI* botAI, char const* key, Unit* target);
void RsCheatFixate(PlayerbotAI* botAI, char const* key, Unit* target);
void RsCheatResetTaunt(PlayerbotAI* botAI, char const* key, uint32 tauntId);

void RsCheatFacing(Player* bot, char const* key, Unit* target, float orientation);
void RsCheatKeepAura(Player* bot, char const* key, uint32 spellId);
void RsCheatBarrierFor(PlayerbotAI* botAI, char const* key, uint32 durationMs);
void RsCheatExpireAuras(Player* player, char const* key, std::initializer_list<uint32> spellIds);
void RsCheatDropAura(Player* player, char const* key, uint32 spellId);

void RsCheatOnCreatureUpdate(Creature* creature);

#endif
