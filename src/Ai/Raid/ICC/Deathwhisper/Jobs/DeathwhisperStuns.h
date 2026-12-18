/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERSTUNS_H
#define PLAYERBOTS_ICCDEATHWHISPERSTUNS_H

class Creature;
class Player;
class PlayerbotAI;

namespace IccDeathwhisper
{
struct LdwState;

constexpr char const* LDW_INTIMIDATION = "intimidation";

void LdwUpdateStuns(PlayerbotAI* botAI, LdwState& state);
Creature* LdwStunDuty(PlayerbotAI* botAI, char const*& spell);
bool LdwPetIntimidating(Player* bot);
}

#endif
