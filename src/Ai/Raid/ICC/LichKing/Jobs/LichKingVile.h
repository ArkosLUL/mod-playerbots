/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGVILE_H
#define PLAYERBOTS_ICCLICHKINGVILE_H

#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
struct VileContact
{
    ObjectGuid spirit;
    uint32 inMs = 0;
};

void DetectVileCast(LateState& st, Player* bot, Creature* boss, IccLichKingPhaseId phase, uint32 now);
void UpdateVileWave(LateState& st, Player* bot, std::vector<Player*> const& members, IccLichKingPhaseId phase,
                    uint32 now);
bool VileWalk(LateState const& st, LateBot& bs, PlayerbotAI* botAI, LateWalkKind& kind, Position& spot);

bool StandsLoose(LateState const& st, Player* bot);
bool IsVileShieldDue(uint32 instanceId, uint32 now, uint32 windowMs);
bool IsLkSoaking(LkState const& lk, Player* bot);
bool IsLkVileOn(LkState const& lk, Player* soaker);
std::vector<VileContact> VilesComing(LkState const& lk, Player* tank);
ObjectGuid PassingVile(LkState const& lk, Player* soaker);

uint32 GetLkSoakGuard(PlayerbotAI* botAI);
bool IsLkTrapDue(PlayerbotAI* botAI);
bool IsLkVileStunHeld(PlayerbotAI* botAI);
uint32 GetLkVileSacrifice(PlayerbotAI* botAI);
}

#endif
