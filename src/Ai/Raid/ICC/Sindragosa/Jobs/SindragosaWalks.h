/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSAWALKS_H
#define PLAYERBOTS_ICCSINDRAGOSAWALKS_H

#include "SindragosaState.h"

namespace IccSindragosa
{
void UpdateStands(SgState& st, Player* bot, Creature* boss);
void UpdateCleaveStand(SgState& st, Player* bot, Creature* boss);
void UpdateAirHold(SgState& st);
void DealTombPairs(SgState& st, Player* bot, std::vector<Player*> const& members, uint32 now);
void UpdateWalks(SgState& st, SgBotState& bs, Player* bot, Creature* boss, uint32 now);

bool GetSgColdWalk(PlayerbotAI* botAI, Position& spot);
bool GetSgSplashWalk(PlayerbotAI* botAI, Position& spot);
bool GetSgBombHideWalk(PlayerbotAI* botAI, Position& spot);
bool GetSgBeaconWalk(PlayerbotAI* botAI, Position& spot);
bool GetSgBuffetHideWalk(PlayerbotAI* botAI, Position& spot);
bool GetSgUnchainedWalk(PlayerbotAI* botAI, Position& spot);
bool GetSgStandWalk(PlayerbotAI* botAI, Position& spot);
bool IsSgCircleSummonDue(PlayerbotAI* botAI);
bool IsSgCircleTeleportDue(PlayerbotAI* botAI);
uint32 GetSgColdLeap(PlayerbotAI* botAI, float& facing);
bool IsSgMovementOwned(PlayerbotAI* botAI);
bool IsSgStandHalted(PlayerbotAI* botAI);
bool IsSgTailDodge(PlayerbotAI* botAI);
bool IsSgDealerStride(PlayerbotAI* botAI);
bool IsSgNitroDue(PlayerbotAI* botAI);
bool IsSgSpreeHeld(PlayerbotAI* botAI);
}

#endif
