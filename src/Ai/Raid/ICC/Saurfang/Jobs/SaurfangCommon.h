/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGCOMMON_H
#define PLAYERBOTS_ICCSAURFANGCOMMON_H

#include <vector>

#include "Define.h"
#include "ICCData.h"
#include "ICCSharedHelpers.h"
#include "Position.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace IccSaurfang
{
struct DbsState;

constexpr uint32 NPC_DBS_SAURFANG = 37813;
constexpr uint32 NPC_DBS_BLOOD_BEAST = 38508;
constexpr uint32 NPC_DBS_HIGH_OVERLORD = 37187;
constexpr uint32 DBS_DATA_EVENT_NPC = 13;

constexpr uint32 SPELL_DBS_RUNE_OF_BLOOD = 72410;
constexpr uint32 SPELL_DBS_MARK = 72293;
constexpr uint32 SPELL_DBS_FRENZY = 72737;
constexpr uint32 SPELL_DBS_BEACON_OF_LIGHT = 53563;
constexpr uint32 SPELL_DBS_FORBEARANCE = 25771;
constexpr uint32 SPELL_DBS_MARK_SPLASH = 72255;
constexpr uint32 SPELL_DBS_BOILING_BLOOD = 72385;
constexpr uint32 SPELL_DBS_RIGHTEOUS_FURY = 25780;
constexpr uint32 SPELL_DBS_DEMONIC_CIRCLE = 48018;
constexpr uint32 SPELL_DBS_BLOOD_NOVA_10 = 72378;
constexpr uint32 SPELL_DBS_BLOOD_NOVA_25 = 73058;

inline Position const ICC_DBS_BOSS_SPOT(-496.35f, 2211.33f, 541.11f);
inline Position const ICC_DBS_TANK_SPOTS[] = {
    {-494.27f, 2211.55f, 541.11f},
    {-494.27f, 2213.05f, 541.11f},
    {-494.27f, 2210.05f, 541.11f},
};
inline Position const ICC_DBS_STACK_SPOT(-499.85f, 2211.33f, 540.64f);

constexpr float DBS_SLOT_SPACING = 13.5f;
inline Position const ICC_DBS_SLOTS[] = {
    {-515.85f, 2211.33f, 539.29f}, {-511.07f, 2224.12f, 539.29f}, {-511.07f, 2198.54f, 539.29f},
    {-499.07f, 2230.64f, 539.29f}, {-499.07f, 2192.02f, 539.29f}, {-525.19f, 2221.26f, 539.29f},
    {-525.19f, 2201.40f, 539.29f}, {-511.60f, 2237.74f, 539.29f}, {-511.60f, 2184.92f, 539.29f},
    {-478.85f, 2211.33f, 541.11f},
};
constexpr uint8 DBS_SLOT_COUNT = sizeof(ICC_DBS_SLOTS) / sizeof(ICC_DBS_SLOTS[0]);

// don't renumber, the botobs reader reads stand 12 as the stack and 13-15 as tank spots
constexpr uint8 DBS_STAND_STACK = 12;
static_assert(DBS_STAND_STACK > DBS_SLOT_COUNT, "the stack's id must not collide with a slot's");
constexpr uint8 DBS_STAND_TANK = DBS_STAND_STACK + 1;
constexpr uint8 DBS_TANK_SPOTS = sizeof(ICC_DBS_TANK_SPOTS) / sizeof(ICC_DBS_TANK_SPOTS[0]);

inline Position const ICC_DBS_FIRST_STEP(-541.32f, 2211.37f, 539.29f);
constexpr uint32 DBS_INTRO_TAIL_ALLIANCE_MS = 15600;
constexpr uint32 DBS_INTRO_TAIL_HORDE_MS = 66200;
constexpr uint32 DBS_FIRST_WAVE_MS = 30000;
constexpr uint32 DBS_WAVE_PERIOD_MS = 40000;

constexpr uint8 DBS_TRAP_SIDES = 2;
inline Position const ICC_DBS_TRAP_STANDS[DBS_TANK_SPOTS][DBS_TRAP_SIDES] = {
    {{-500.39f, 2218.77f, 540.64f}, {-498.75f, 2203.21f, 540.64f}},
    {{-503.83f, 2215.29f, 540.64f}, {-493.86f, 2203.24f, 540.64f}},
    {{-495.01f, 2219.69f, 540.64f}, {-503.21f, 2206.37f, 540.64f}},
};

constexpr float DBS_STAND_PARK = 0.75f;
constexpr float DBS_STAND_UNPARK = 2.5f;
static_assert(DBS_STAND_PARK < DBS_STAND_UNPARK, "a walk has to end inside its own trigger");
static_assert(DBS_SLOT_SPACING >= 12.0f + 2 * DBS_STAND_PARK, "two parked neighbours must not share a Blood Nova");

constexpr uint32 DBS_BLOOD_POWER_PEAK = 70;
constexpr uint32 DBS_BLOOD_POWER_PEAK_MARKED = 40;
constexpr uint32 DBS_BLOOD_POWER_RESET_DROP = 30;
constexpr float DBS_TANK_DEFENSIVE_PCT = 40.0f;
constexpr float DBS_TANK_LAST_RESORT_PCT = 25.0f;
constexpr int32 DBS_PROTECT_MIN_LEFT_MS = 7000;
constexpr float DBS_PROTECT_RANGE = 30.0f;
constexpr float DBS_MELEE_BEAST_LEASH = 9.0f;

using IcecrownHelpers::IsTankPlayer;
using IcecrownHelpers::IsDutyBot;
using IcecrownHelpers::NoteDerived;
using IcecrownHelpers::MembersOnMap;
Player* LooseVictim(Unit* beast);
bool HoldsDbsSlot(DbsState const& state, Player* member);
uint32 ReadyDbsSpell(Player* member, char const* name);
uint32 BloodPowerPeakFor(Player* tank);
bool IsDbsLive(PlayerbotAI* botAI);
Creature* GetDbsBoss(PlayerbotAI* botAI);
bool InDbsRoom(PlayerbotAI* botAI);
bool IsDbsArmyHeld(PlayerbotAI* botAI);
bool IsDbsBaitPaladin(Player* member);
}

#endif
