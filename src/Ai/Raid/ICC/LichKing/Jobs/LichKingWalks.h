/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGWALKS_H
#define PLAYERBOTS_ICCLICHKINGWALKS_H

#include "LichKingState.h"

namespace IccLichKing
{
bool ShamblingFouls(LkState const& st, Player* bot, Position const& spot);
uint32 RunMs(Player* bot, float distance);
uint32 ExitRunMs(Player* bot, Position const& to);
uint32 WinterLandsInMs(Creature* boss);
void UpdateQuake(LkState& st, Creature* boss, uint32 now);
void UpdateWalks(LkState& st, LkBotState& bs, Player* bot, Creature* boss, Unit* pick, uint32 now);
void Leave(LateState& st, Player* bot);
void UpdateBot(LateState& st, LateBot& bs, PlayerbotAI* botAI, Creature* boss, IccLichKingPhaseId phase,
               bool inFm, uint32 now);

bool IsLkMovementOwned(PlayerbotAI* botAI);

bool GetLkQuakeWalk(PlayerbotAI* botAI, Position& spot);
bool IsLkSphereStopDue(PlayerbotAI* botAI);
bool GetLkTrapWalk(PlayerbotAI* botAI, Position& spot);
bool GetLkPlagueWalk(PlayerbotAI* botAI, Position& spot);
bool GetLkStandWalk(PlayerbotAI* botAI, Position& spot);
bool IsLkStandUrgent(PlayerbotAI* botAI);

bool IsLkLateMovementOwned(PlayerbotAI* botAI);
bool IsLkLateReachHeld(PlayerbotAI* botAI);
bool IsLkLateWalkDue(PlayerbotAI* botAI);

bool GetLkDefileWalk(PlayerbotAI* botAI, Position& spot);
bool GetLkVileWalk(PlayerbotAI* botAI, Position& spot);
bool GetLkFrostmourneWalk(PlayerbotAI* botAI, Position& spot);
bool GetLkStackWalk(PlayerbotAI* botAI, Position& spot);
bool IsLkStackHeldToHeal(PlayerbotAI* botAI);
bool IsLkDefileRun(PlayerbotAI* botAI);
bool IsLkFrostmourneUrgent(PlayerbotAI* botAI);

bool IsLkQuakeRunTight(PlayerbotAI* botAI, Position const& spot);
bool IsLkPlagueRunTight(PlayerbotAI* botAI, Position const& spot);
bool IsLkWinterRunTight(PlayerbotAI* botAI, Position const& spot);
bool IsLkDefileRunTight(PlayerbotAI* botAI, Position const& spot);
}

#endif
