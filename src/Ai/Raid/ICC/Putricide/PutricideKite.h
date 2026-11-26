/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDEKITE_H
#define PLAYERBOTS_ICCPUTRICIDEKITE_H

#include "Position.h"

class PlayerbotAI;

namespace IccPutricide
{
bool IsPpKiter(PlayerbotAI* botAI);
bool GetPpKiteLeg(PlayerbotAI* botAI, Position& spot, char const*& branch);
bool IsPpKiteLegSafe(PlayerbotAI* botAI, Position const& spot);
void CommitPpKiteLeg(PlayerbotAI* botAI, Position const& to);
}

#endif
