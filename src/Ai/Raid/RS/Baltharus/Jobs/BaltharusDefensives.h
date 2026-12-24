/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSBALTHARUSDEFENSIVES_H
#define PLAYERBOTS_RSBALTHARUSDEFENSIVES_H

#include "BaltharusState.h"

class Creature;
class Player;
class PlayerbotAI;
struct RsCast;

namespace RsBaltharus
{
void CallBaltharusHumanTank(BaltharusState const& state, Player* sender, Creature* boss);
bool GetBaltharusDefensive(PlayerbotAI* botAI, RsCast& cast);
bool IsBaltharusDefensiveHeld(PlayerbotAI* botAI);
bool GetBaltharusTankHot(PlayerbotAI* botAI, RsCast& cast);
}

#endif
