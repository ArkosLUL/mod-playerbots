/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSCHEATS_H
#define PLAYERBOTS_RSCHEATS_H

#include "Define.h"

class Player;
class PlayerbotAI;
class Unit;

void RsCheatForceThreat(PlayerbotAI* botAI, char const* key, Unit* target);
void RsCheatResetTaunt(PlayerbotAI* botAI, char const* key, uint32 tauntId);

void RsCheatFacing(Player* bot, char const* key, Unit* target, float orientation);
void RsCheatKeepAura(Player* bot, char const* key, uint32 spellId);

#endif
