/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONPHYSICAL_H
#define PLAYERBOTS_RSHALIONPHYSICAL_H

#include "Define.h"
#include "Position.h"

class Player;
class PlayerbotAI;
class Unit;

namespace RsHalion
{
inline const Position RS_HALION_TANK_POSITION = Position(3141.0532f, 532.5485f, 72.88935f);
inline const Position RS_HALION_CENTER_POSITION = Position(3156.0f, 533.811f, 72.9882f);
inline const Position RS_HALION_TANK_METEOR_SPOT = Position(3170.5989f, 530.64606f, 72.887024f);
inline const Position RS_HALION_COMBUSTION_SPOT_A = Position(3186.9033f, 497.85657f, 72.289635f);
inline const Position RS_HALION_COMBUSTION_SPOT_B = Position(3164.8992f, 580.4305f, 72.873024f);
inline const Position RS_HALION_METEOR_SPOT_A = Position(3167.8013f, 510.99084f, 72.85342f);
inline const Position RS_HALION_METEOR_SPOT_B = Position(3160.1658f, 553.1889f, 72.88719f);
inline const Position RS_HALION_METEOR_MID = Position(3158.5593f, 534.84015f, 72.88689f);

inline constexpr float RS_HALION_COMBUSTION_REACH = 4.0f;
inline constexpr float RS_HALION_COMBUSTION_RANGE = 10.0f;
inline constexpr float RS_HALION_COMBUSTION_PLAYER_SAFE_DIST = 35.0f;

inline constexpr float RS_HALION_METEOR_LEASH = 25.0f;
inline constexpr float RS_HALION_METEOR_REACH = 4.0f;
inline constexpr uint32 RS_HALION_METEOR_RECENT_MS = 5000;

inline constexpr float RS_HALION_LINE_MELEE_MIN = 5.0f;
inline constexpr float RS_HALION_LINE_MELEE_MAX = 18.0f;
inline constexpr float RS_HALION_LINE_RANGED_MIN = 20.0f;
inline constexpr float RS_HALION_LINE_RANGED_MAX = 30.0f;
inline constexpr float RS_HALION_LINE_OFFSET_OK = 4.0f;
inline constexpr float RS_HALION_LINE_LEASH = 10.0f;

Unit* RsHalionPhase1Boss(PlayerbotAI* botAI);

bool RsHalionHasCombustion(Unit* u);
Position const& RsHalionCombustionSpot(Player* bot);
bool RsHalionCombustionAtSpot(Unit* u);
bool RsHalionCombustionPlayerSafe(Player* p);
bool RsHalionCombustionNotClear(Player* bot);
bool RsHalionIsCombustionDispeller(PlayerbotAI* botAI);
bool RsHalionCombustionReturning(Player* bot);

Position const& RsHalionMeteorSpot(Player* bot);
bool RsHalionTankMeteorCommitted(PlayerbotAI* botAI);
bool RsHalionMeteorShouldRally(Player* bot);
bool RsHalionStandsAtSpotA(Player* bot);
}

#endif
