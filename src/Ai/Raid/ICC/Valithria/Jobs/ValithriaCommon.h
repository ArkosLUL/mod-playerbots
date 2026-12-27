/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCVALITHRIACOMMON_H
#define PLAYERBOTS_ICCVALITHRIACOMMON_H

#include <string>
#include <vector>

#include "Define.h"
#include "ICCData.h"
#include "ICCSharedHelpers.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidEncounter.h"

class Aura;
class Creature;
class InstanceScript;
class Player;
class PlayerbotAI;

namespace IccValithria
{
constexpr uint32 VD_DATA_VALITHRIA_GUID = 10;
constexpr uint32 VD_DATA_COMBAT_TRIGGER_GUID = 35;
constexpr uint32 VD_DATA_LICH_KING_GUID = 36;

constexpr float VD_HOME_X = 4203.65f;
constexpr float VD_HOME_Y = 2483.89f;

constexpr uint32 SPELL_VD_DREAM_PORTAL_VISUAL_PRE = 71304;
constexpr uint32 SPELL_VD_NIGHTMARE_PORTAL_VISUAL_PRE = 71986;
constexpr uint32 SPELL_VD_GUARDIAN_SPIRIT = 47788;
constexpr uint32 SPELL_VD_BEACON_OF_LIGHT = 53563;
constexpr uint32 SPELL_VD_BLOODLUST = 2825;
constexpr uint32 SPELL_VD_HEROISM = 32182;
constexpr uint32 SPELL_VD_EXHAUSTION = 57723;
constexpr uint32 SPELL_VD_SATED = 57724;
constexpr uint32 SPELL_VD_COLUMN_OF_FROST = 70702;
constexpr uint32 SPELL_VD_FROSTBOLT_VOLLEY = 70759;
constexpr uint32 SPELL_VD_GUT_SPRAY = 70633;
constexpr uint32 SPELL_VD_CRUSADER_AURA = 32223;
constexpr uint32 SPELL_VD_TWISTED_NIGHTMARES = 71940;
constexpr uint32 SPELL_VD_MANA_VOID_BURN = 71085;
constexpr uint32 SPELL_VD_TIMER_SUPPRESSER = 70912;

constexpr int32 VD_DESCENT_MS = 3500;
constexpr int32 VD_VIGOR_CARRY_MS = 33000;
constexpr uint8 VD_STACK_CAP = 30;

constexpr float VD_PUSH_PCT = 80.0f;
constexpr float VD_TANK_DEFENSIVE_PCT = 40.0f;
constexpr float VD_TANK_SPRAYED_PCT = 50.0f;
constexpr float VD_TANK_LAST_RESORT_PCT = 25.0f;

constexpr float VD_FLOOR_RADIUS = 30.0f;
constexpr float VD_KITE_RADIUS = 25.0f;
constexpr uint8 VD_KITE_POINTS = 24;

constexpr float VD_PORTAL_STAND = 5.5f;
constexpr float VD_STAND_PARK = 6.0f;
constexpr float VD_STAND_UNPARK = 7.0f;
static_assert(VD_PORTAL_STAND < VD_STAND_PARK && VD_STAND_PARK < VD_STAND_UNPARK,
              "a walk has to end inside its own trigger");

constexpr int8 VD_WEST = 1;
constexpr int8 VD_EAST = -1;
constexpr float VD_SIDE_STAND = 18.0f;
// the floor ends at 32.38 west and 31.36 east, any farther out is off the mesh
constexpr float VD_PILLAR_WEST = 32.3f;
constexpr float VD_PILLAR_EAST = 31.3f;
constexpr float VD_RAID_STAND = 5.0f;

constexpr float SCAN_RANGE = 100.0f;
constexpr float COLUMN_RADIUS = 3.0f;
constexpr uint32 COLUMN_LIVE_MS = 2500;
constexpr float BURST_RADIUS = 15.0f;
constexpr float VOID_RADIUS = 6.0f;
constexpr float DANGER_PAD = 0.75f;
constexpr float CLEAR_PAD = 2.5f;

bool VdGateOpen(PlayerbotAI* botAI, uint32 encounterId);
inline constexpr EncounterGate VdGate{&VdGateOpen, &BossStateGateLive, &BossStateGateBetweenPulls};

bool IsVdLive(PlayerbotAI* botAI);
Creature* GetVdValithria(PlayerbotAI* botAI);
bool IsVdDreaming(PlayerbotAI* botAI);

using IcecrownHelpers::IsTankPlayer;
using IcecrownHelpers::IsDutyBot;
using IcecrownHelpers::IsHealer;
using IcecrownHelpers::NoteDerived;
using IcecrownHelpers::IccInstance;
using IcecrownHelpers::SlotCreature;
bool InProgress(Player* bot);
using IcecrownHelpers::MembersOnMap;
using IcecrownHelpers::Resolve;
bool Dreaming(Player* player);
uint32 VigorId(Player* bot);
bool StacksCapped(Player* player);
bool VigorCarries(Player* bot, Aura const* dream);
bool LandingPending(Player* bot);
int8 SideOfY(Creature* valithria, float y);
Position SideStand(Creature* valithria, int8 side);
Position PillarStand(Creature* valithria, int8 side);
Position RaidStand(Creature* valithria);
}

#endif
