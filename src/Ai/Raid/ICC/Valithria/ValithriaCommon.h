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
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidEncounter.h"

class Creature;
class InstanceScript;
class Player;
class PlayerbotAI;

namespace IccValithria
{
constexpr uint32 VD_DATA_VALITHRIA_GUID = 10;
constexpr uint32 VD_DATA_COMBAT_TRIGGER_GUID = 35;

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

constexpr float VD_PUSH_PCT = 80.0f;
constexpr float VD_TANK_DEFENSIVE_PCT = 40.0f;
constexpr float VD_TANK_SPRAYED_PCT = 50.0f;
constexpr float VD_TANK_LAST_RESORT_PCT = 25.0f;

constexpr float VD_FLOOR_RADIUS = 30.0f;
constexpr float VD_KITE_RADIUS = 25.0f;
constexpr uint8 VD_KITE_POINTS = 24;

constexpr float VD_STAND_PARK = 1.0f;
constexpr float VD_STAND_UNPARK = 2.5f;
static_assert(VD_STAND_PARK < VD_STAND_UNPARK, "a walk has to end inside its own trigger");

constexpr uint8 VD_NIGHTMARE_STACK_CAP = 25;

constexpr float SCAN_RANGE = 100.0f;
constexpr float COLUMN_RADIUS = 3.0f;
constexpr uint32 COLUMN_LIVE_MS = 2500;
constexpr float BURST_RADIUS = 15.0f;
constexpr float VOID_RADIUS = 6.0f;
constexpr float DANGER_PAD = 0.75f;
constexpr float CLEAR_PAD = 2.5f;

bool VdGateOpen(PlayerbotAI* botAI, uint32 encounterId);
inline constexpr EncounterGate VdGate{&VdGateOpen, &BossStateGateLive};

bool IsVdLive(PlayerbotAI* botAI);
Creature* GetVdValithria(PlayerbotAI* botAI);
bool IsVdDreaming(PlayerbotAI* botAI);

bool IsTankPlayer(Player* player);
bool IsDutyBot(Player* player);
bool IsHealer(Player* player);
void NoteDerived(Player* bot, char const* key, std::string const& value);
void NoteDerived(Player* bot, char const* key, char const* value);
InstanceScript* IccInstance(Player* bot);
Creature* SlotCreature(Player* bot, uint32 data);
bool InProgress(Player* bot);
std::vector<Player*> MembersOnMap(Player* bot);
std::vector<Creature*> Resolve(Player* bot, std::vector<ObjectGuid> const& guids);
bool Dreaming(Player* player);
uint32 VigorId(Player* bot);
bool LandingPending(Player* bot);
}

#endif
