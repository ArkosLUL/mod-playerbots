/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDEROUND_H
#define PLAYERBOTS_ICCPUTRICIDEROUND_H

#include "Define.h"
#include "Position.h"

class PlayerbotAI;

namespace IccPutricide
{
struct PpState;

struct PpRound
{
    Position to;
    Position next;
    uint32 ms = 0;
    bool set = false;
};

bool PpWalkBlocked(PpState const& st, Position const& from, Position const& to);
Position PpRoundPoint(PlayerbotAI* botAI, Position const& to, PpRound& round);
}

#endif
