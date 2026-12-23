/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSABUFFET_H
#define PLAYERBOTS_ICCSINDRAGOSABUFFET_H

#include <vector>

#include "SindragosaState.h"

class SpellInfo;

namespace IccSindragosa
{
constexpr int32 BUFFET_TICK_MS = 6000;

void UpdateBuffetTick(SgState& st, std::vector<Player*> const& members, Creature* boss, uint32 now);
int32 NextTickMs(SgState const& st, uint32 now);
bool TickPassed(SgState const& st, uint32 tickMs);
bool TickCovered(SgState const& st, int32 inMs, uint32 now);
bool HitByTick(Player* member, Unit* boss, uint32 tickMs, uint32 now);
uint32 StacksAtTick(Player* member, Unit* boss, int32 inMs);
void CutLateCasts(SgState const& st, std::vector<Player*> const& members, Creature* boss, uint32 now);

bool IsSgCastLate(PlayerbotAI* botAI, SpellInfo const* info);
}

#endif
