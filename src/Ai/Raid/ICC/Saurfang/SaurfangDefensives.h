/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGDEFENSIVES_H
#define PLAYERBOTS_ICCSAURFANGDEFENSIVES_H

#include "Define.h"
#include "RaidDefensive.h"

class Creature;
class PlayerbotAI;

namespace IccSaurfang
{
struct DbsState;

void UpdatePower(DbsState& state, Creature* boss);
uint32 GetDbsTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsDbsTankDefensiveHeld(PlayerbotAI* botAI);
void LatchDbsTankDefensive(PlayerbotAI* botAI);
bool GetDbsMarkHit(PlayerbotAI* botAI, RaidPredictedHit& hit);
}

#endif
