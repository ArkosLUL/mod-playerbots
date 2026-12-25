/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESCOMMON_H
#define PLAYERBOTS_ICCBLOODPRINCESCOMMON_H

#include <string>
#include <vector>

#include "Define.h"
#include "ICCSharedHelpers.h"
#include "ObjectGuid.h"
#include "Position.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace IccBloodPrinces
{
constexpr uint32 NPC_BPC_VALANAR = 37970;
constexpr uint32 NPC_BPC_KELESETH = 37972;
constexpr uint32 NPC_BPC_TALDARAM = 37973;
constexpr uint32 NPC_BPC_DARK_NUCLEUS = 38369;
constexpr uint32 NPC_BPC_BALL_OF_FLAME = 38332;
constexpr uint32 NPC_BPC_BALL_OF_INFERNO_FLAME = 38451;
constexpr uint32 NPC_BPC_KINETIC_BOMB = 38454;
constexpr uint32 NPC_BPC_KINETIC_BOMB_TARGET = 38458;
constexpr uint32 NPC_BPC_SHOCK_VORTEX = 38422;

constexpr uint32 BPC_DATA_KELESETH_GUID = 19;
constexpr uint32 BPC_DATA_TALDARAM_GUID = 20;
constexpr uint32 BPC_DATA_VALANAR_GUID = 21;

constexpr uint32 SPELL_BPC_INVOCATION_VALANAR = 70952;
constexpr uint32 SPELL_BPC_INVOCATION_KELESETH = 70981;
constexpr uint32 SPELL_BPC_INVOCATION_TALDARAM = 70982;
constexpr uint32 SPELL_BPC_SHADOW_RESONANCE = 71822;
constexpr uint32 SPELL_BPC_KINETIC_BOMB_KNOCKBACK = 72087;
constexpr uint32 SPELL_BPC_EMPOWERED_SHOCK_VORTEX = 72039;
constexpr uint32 SPELL_BPC_BALL_OF_FLAMES_PROC = 71756;
constexpr uint32 SPELL_BPC_FLAMES = 71393;
constexpr uint32 SPELL_BPC_SHADOW_LANCE = 71405;
constexpr uint32 SPELL_BPC_EMPOWERED_SHADOW_LANCE = 71815;
constexpr uint32 SPELL_BPC_GLITTERING_SPARKS = 71807;
constexpr uint32 SPELL_BPC_SHADOW_PRISON = 72999;
constexpr uint32 SPELL_BPC_PAIN_SUPPRESSION = 33206;
constexpr uint32 SPELL_BPC_GUARDIAN_SPIRIT = 47788;
constexpr uint32 SPELL_BPC_HAND_OF_SACRIFICE = 6940;
constexpr uint32 SPELL_BPC_DIVINE_GUARDIAN = 70940;
constexpr uint32 SPELL_BPC_RIGHTEOUS_DEFENSE = 31789;
constexpr uint32 SPELL_BPC_DIVINE_HYMN = 64843;
constexpr uint32 SPELL_BPC_BEACON_OF_LIGHT = 53563;
constexpr uint32 SPELL_BPC_SACRED_SHIELD = 53601;
constexpr uint32 SPELL_BPC_FROST_PRESENCE = 48263;
constexpr uint32 SPELL_BPC_MISDIRECTION = 34477;

constexpr uint8 BPC_PRINCE_VALANAR = 1;
constexpr uint8 BPC_PRINCE_KELESETH = 2;
constexpr uint8 BPC_PRINCE_TALDARAM = 4;

inline Position const ICC_BPC_ROOM_CENTER(4638.71f, 2769.37f, 361.17f);
constexpr float BPC_ROOM_RANGE = 80.0f;

constexpr float BPC_NODE_SPACING = 13.5f;
inline Position const ICC_BPC_VALANAR_SPOT(4678.38f, 2762.50f, 364.086f);
inline Position const ICC_BPC_TALDARAM_SPOT(4678.38f, 2749.00f, 363.798f);
inline Position const ICC_BPC_KELESETH_SPOT(4655.00f, 2789.50f, 361.187f);
inline Position const ICC_BPC_KELESETH_STACK(4666.69f, 2782.75f, 362.267f);
inline Position const ICC_BPC_TALDARAM_STACK(4655.00f, 2762.50f, 361.189f);
inline Position const ICC_BPC_NODES[] = {
    {4643.31f, 2742.25f, 361.178f}, {4643.31f, 2728.75f, 361.164f}, {4655.00f, 2735.50f, 361.178f},
    {4666.69f, 2742.25f, 361.266f}, {4678.38f, 2749.00f, 363.798f}, {4619.93f, 2728.75f, 361.160f},
    {4631.62f, 2735.50f, 361.167f}, {4666.69f, 2755.75f, 362.261f}, {4678.38f, 2762.50f, 364.086f},
    {4619.93f, 2742.25f, 361.164f}, {4631.62f, 2749.00f, 361.167f}, {4643.31f, 2755.75f, 361.178f},
    {4655.00f, 2762.50f, 361.189f}, {4666.69f, 2769.25f, 362.756f}, {4678.38f, 2776.00f, 364.086f},
    {4608.23f, 2749.00f, 361.164f}, {4619.93f, 2755.75f, 361.164f}, {4631.62f, 2762.50f, 361.167f},
    {4643.31f, 2769.25f, 361.178f}, {4655.00f, 2776.00f, 361.189f}, {4666.69f, 2782.75f, 362.267f},
    {4678.38f, 2789.50f, 363.815f}, {4596.54f, 2755.75f, 361.153f}, {4608.23f, 2762.50f, 361.164f},
    {4619.93f, 2769.25f, 361.164f}, {4631.62f, 2776.00f, 361.167f}, {4643.31f, 2782.75f, 361.178f},
    {4666.69f, 2796.25f, 361.283f}, {4596.54f, 2769.25f, 361.153f}, {4608.23f, 2776.00f, 361.164f},
    {4619.93f, 2782.75f, 361.164f}, {4631.62f, 2789.50f, 361.167f}, {4643.31f, 2796.25f, 361.178f},
    {4655.00f, 2803.00f, 361.178f}, {4596.54f, 2782.75f, 361.153f}, {4608.23f, 2789.50f, 361.164f},
    {4619.93f, 2796.25f, 361.164f}, {4631.62f, 2803.00f, 361.167f}, {4643.31f, 2809.75f, 361.164f},
    {4608.23f, 2803.00f, 361.162f}, {4619.93f, 2809.75f, 361.160f}, {4655.00f, 2749.00f, 361.187f},
    {4690.07f, 2742.25f, 364.086f}, {4690.07f, 2755.75f, 364.086f}, {4690.07f, 2769.25f, 364.086f},
    {4690.07f, 2782.75f, 364.086f}, {4701.76f, 2762.50f, 364.086f}, {4678.38f, 2735.50f, 362.400f},
    {4701.76f, 2776.00f, 364.086f},
};
constexpr uint8 BPC_NODE_COUNT = sizeof(ICC_BPC_NODES) / sizeof(ICC_BPC_NODES[0]);
constexpr uint8 BPC_VALANAR_NODE = 9;
constexpr uint8 BPC_TALDARAM_NODE = 5;
constexpr uint8 BPC_STAGE_FIRST_NODE = 43;

constexpr float BPC_STAND_PARK = 0.75f;
constexpr float BPC_STAND_UNPARK = 2.5f;
static_assert(BPC_STAND_PARK < BPC_STAND_UNPARK, "a walk has to end inside its own trigger");
static_assert(BPC_NODE_SPACING >= 12.0f + 2 * BPC_STAND_PARK, "two parked neighbours must not share a vortex");

constexpr float BPC_TANK_DEFENSIVE_PCT = 40.0f;
constexpr float BPC_TANK_LAST_RESORT_PCT = 25.0f;
constexpr uint8 BPC_NUCLEUS_STACKS = 6;

constexpr float VORTEX_RADIUS = 12.0f;
constexpr float VORTEX_TRIGGER = VORTEX_RADIUS + 0.5f;
constexpr float VORTEX_CLEAR = VORTEX_RADIUS + BPC_STAND_PARK + 1.5f;
constexpr float BALL_SPEED = 11.0f;
constexpr float BALL_CLEAR = 15.0f + 1.5f;
constexpr float BOT_SPEED = 7.0f;
constexpr float TAUNT_RANGE = 30.0f;

using IcecrownHelpers::IsTankPlayer;
using IcecrownHelpers::IsDutyBot;
using IcecrownHelpers::NoteDerived;
uint8 PrinceBit(Unit* prince);
Creature* PrinceUnit(Player* bot, uint8 bit);
Creature* LivePrince(Player* bot, uint8 bit);
Creature* EmpoweredPrince(Player* bot);
using IcecrownHelpers::MembersOnMap;
using IcecrownHelpers::Resolve;
Position const& NodeSpot(uint8 id);
bool OnRoomFloor(Player* bot, float x, float y, Position& spot);
float RangedReach(Player* member, bool keep);
bool IsBpcLive(PlayerbotAI* botAI);
Creature* GetBpcValanar(PlayerbotAI* botAI);
Creature* GetBpcEmpoweredPrince(PlayerbotAI* botAI);
bool InBpcRoom(PlayerbotAI* botAI);
Creature* GetBpcIdleValanar(PlayerbotAI* botAI);
}

#endif
