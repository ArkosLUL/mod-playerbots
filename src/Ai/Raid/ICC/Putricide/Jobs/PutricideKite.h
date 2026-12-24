/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDEKITE_H
#define PLAYERBOTS_ICCPUTRICIDEKITE_H

#include "Define.h"
#include "Position.h"

class PlayerbotAI;
class Player;

namespace IccPutricide
{
struct KiteRoute;
struct PpState;

bool IsPpKiter(PlayerbotAI* botAI);
bool IsPpSpreeHeld(PlayerbotAI* botAI);
char const* GetPpKiteBoost(PlayerbotAI* botAI);
bool UsePpKiteBoost(PlayerbotAI* botAI);
bool GetPpKiteLeg(PlayerbotAI* botAI, Position& spot, char const*& branch, KiteRoute& route);
bool IsPpKiteLegSafe(PlayerbotAI* botAI, Position const& spot);
int32 PpKiterCastSlackMs(PpState const& st, Player* kiter);
}

#endif
