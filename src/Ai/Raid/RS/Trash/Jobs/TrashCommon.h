/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRASHCOMMON_H
#define PLAYERBOTS_RSTRASHCOMMON_H

#include <string>

#include "Define.h"

class Creature;
class PlayerbotAI;

namespace RsTrash
{
constexpr uint32 SPELL_TR_SCORCH_10 = 75412;
constexpr uint32 SPELL_TR_SCORCH_25 = 75419;
constexpr uint32 SPELL_TR_FLAME_WAVE = 75413;
constexpr uint32 SPELL_TR_RALLYING_SHOUT = 75414;

constexpr uint32 TRASH_PHASE_PICKUP = 1;
constexpr uint32 TRASH_PHASE_PACK = 2;
constexpr uint32 TRASH_PHASE_COMMANDER = 3;

constexpr uint32 TRASH_DUTY_PACK = 1;
constexpr uint32 TRASH_DUTY_SECOND = 2;
constexpr uint32 TRASH_DUTY_FREE = 3;

enum class Pack : uint8
{
    None,
    A,
    B,
    C,
    D,
    E,
    F,
    G,
    H
};

std::string DescribeAssignment(Pack pack);

Pack PackOf(Creature* mob);
bool IsCommander(Creature* mob);
bool IsInvoker(Creature* mob);
bool IsAssaulter(Creature* mob);
bool IsElite(Creature* mob);

bool IsTrashLive(PlayerbotAI* botAI);
}

#endif
