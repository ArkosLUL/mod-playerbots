/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONTWILIGHT_H
#define PLAYERBOTS_RSHALIONTWILIGHT_H

#include <utility>
#include <vector>

#include "Define.h"

class Player;
class PlayerbotAI;
class Unit;

namespace RsHalion
{
inline constexpr float RS_HALION_CONSUMPTION_OUT_DIST = 46.0f;
inline constexpr float RS_HALION_CONSUMPTION_OUT_REACH = 4.0f;
inline constexpr float RS_HALION_CONSUMPTION_STEP = 10.0f;
inline constexpr float RS_HALION_CONSUMPTION_POOL_CLEAR = 9.0f;
inline constexpr uint32 RS_HALION_CONSUMPTION_HOLD_PCT = 75;
inline constexpr float RS_HALION_CONSUMPTION_HEAL_PCT = 90.0f;

inline constexpr float RS_HALION_CUTTER_HALF_WIDTH = 2.5f;
inline constexpr float RS_HALION_CUTTER_MARGIN = 4.0f;
inline constexpr float RS_HALION_CUTTER_BOT_CLEAR = 5.0f;
inline constexpr float RS_HALION_CUTTER_FLANK_DIST = 15.0f;
inline constexpr float RS_HALION_CUTTER_TANK_TRAIL = 3.0f;
inline constexpr float RS_HALION_CUTTER_TANK_TRAIL_TOL = 1.0f;

inline constexpr float RS_HALION_P2_MELEE_DIST = 18.0f;
inline constexpr float RS_HALION_P2_RANGED_DIST = 25.0f;
inline constexpr float RS_HALION_P2_STEP = 7.0f;
inline constexpr float RS_HALION_CUTTER_DANGER = 7.0f;

bool RsHalionHasConsumption(Unit* u);
bool RsHalionConsumptionNotClear(PlayerbotAI* botAI);
Player* RsHalionConsumptionHealTarget(PlayerbotAI* botAI);
bool RsHalionStartConsumptionRun(Player* bot);
void RsHalionEndConsumptionRun(Player* bot);

void RsHalionCollectHazardPools(Unit* from, std::vector<Unit*>& pools);
bool RsHalionSpotClearOfPools(std::vector<Unit*> const& pools, float px, float py);
bool RsHalionPathClearOfPools(std::vector<Unit*> const& pools, float fromX, float fromY, float toX, float toY);

bool RsHalionCutterShouldMove(Player* bot);
bool RsHalionCutterActive(Player* bot);
uint32 RsHalionCutterMsUntilShoot(Player* bot);
float RsHalionCutterSpinSign(Player* bot);
float RsHalionBeamSignedDist(float px, float py, Unit* a, Unit* b);
bool RsHalionCollectOrbPairs(Unit* boss, std::vector<std::pair<Unit*, Unit*>>& pairs);
bool RsHalionCutterBeamDanger(PlayerbotAI* botAI, Player* bot);
}

#endif
