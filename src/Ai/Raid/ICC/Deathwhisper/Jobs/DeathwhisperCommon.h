/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERCOMMON_H
#define PLAYERBOTS_ICCDEATHWHISPERCOMMON_H

#include <vector>

#include "EncounterHelpers.h"
#include "ICCData.h"
#include "ICCSharedHelpers.h"
#include "Playerbots.h"

class SpellInfo;

namespace IccDeathwhisper
{
constexpr uint32 SPELL_LDW_DEATH_AND_DECAY = 71001;
constexpr uint32 SPELL_LDW_FROSTBOLT = 71420;
constexpr uint32 SPELL_LDW_DARK_MARTYRDOM_FANATIC = 71236;
constexpr uint32 SPELL_LDW_DARK_MARTYRDOM_ADHERENT = 70903;
constexpr uint32 SPELL_LDW_DOMINATE_MIND = 71289;
constexpr uint32 SPELL_LDW_SHROUD_OF_THE_OCCULT = 70768;
constexpr uint32 SPELL_LDW_MISDIRECTION = 34477;
constexpr uint32 SPELL_LDW_TRICKS_OF_THE_TRADE = 57934;
constexpr uint32 SPELL_LDW_TRICKS_PROC = 59628;
constexpr uint32 SPELL_LDW_DEATHCHILL_BOLT = 70594;
constexpr uint32 SPELL_LDW_DEATHCHILL_BLAST = 70906;
constexpr uint32 SPELL_LDW_VAMPIRIC_MIGHT = 70674;
constexpr uint32 SPELL_LDW_FROSTBOLT_VOLLEY = 72905;
constexpr uint32 SPELL_LDW_VENGEFUL_BLAST = 71544;
constexpr uint32 SPELL_LDW_FROST_TRAP = 13809;
constexpr uint32 SPELL_LDW_DARK_TRANSFORMATION = 70900;
constexpr uint32 SPELL_LDW_SHADOW_CLEAVE = 70670;

constexpr uint32 NPC_LADY_DEATHWHISPER = 36855;
constexpr uint32 NPC_LDW_CULT_FANATIC = 37890;
constexpr uint32 NPC_LDW_DEFORMED_FANATIC = 38135;
constexpr uint32 NPC_LDW_REANIMATED_FANATIC = 38009;
constexpr uint32 NPC_LDW_CULT_ADHERENT = 37949;
constexpr uint32 NPC_LDW_EMPOWERED_ADHERENT = 38136;
constexpr uint32 NPC_LDW_REANIMATED_ADHERENT = 38010;

constexpr float LDW_DND_REACH = 10.0f;
constexpr float LDW_MARTYRDOM_REACH = 15.0f;
constexpr float LDW_DARK_RECKONING_REACH = 15.0f;
constexpr float LDW_BLAST_REACH_10H = 15.0f;
constexpr float LDW_BLAST_REACH_25H = 20.0f;
constexpr float LDW_SHADE_TRIGGER = 15.0f;
constexpr float LDW_SHADE_CLEAR = 24.0f;
constexpr float LDW_SHADE_PATH = 8.0f;
constexpr float LDW_NITRO_WALK = 20.0f;
constexpr uint32 LDW_TAKEOVER_MS = 10000;
constexpr float LDW_BLAST_IMMINENT = 10.0f;
constexpr float LDW_DODGE_MARGIN = 2.5f;
constexpr float LDW_DODGE_SWEEP = 30.0f;

inline Position const ICC_LDW_HOME(-634.69f, 2211.39f, 51.98f);
constexpr float LDW_ROOM_RADIUS = 70.0f;

inline Position const LDW_DOOR_STANDS[2] = {{-598.0f, 2179.0f, 50.12f}, {-598.0f, 2243.26f, 49.905f}};
inline Position const LDW_KITE_ANCHORS[2] = {{-626.0f, 2194.0f, 51.26f}, {-626.0f, 2228.8f, 51.0f}};
inline Position const LDW_PLATFORM_STAND(-641.5f, 2211.4f, 51.55f);
constexpr float LDW_PLATFORM_HUNTER_X = -650.0f;
inline Position const LDW_FROST_TRAP_SPOT(-626.0f, 2211.4f, 51.79f);
inline Position const LDW_FRONT_SIDE_STANDS[2] = {{-626.0f, 2206.0f, 51.8f}, {-626.0f, 2216.5f, 51.8f}};
inline Position const LDW_ENTRANCE_SPAWN(-524.248f, 2211.92f, 62.9096f);
inline Position const LDW_ADHERENT_SPOTS[4] = {{-598.9028f, 2155.005f, 51.0153f},
                                               {-619.4323f, 2268.523f, 51.0153f},
                                               {-578.6996f, 2269.856f, 51.0153f},
                                               {-524.248f, 2211.92f, 62.9096f}};
constexpr uint8 LDW_ROTA_SLOTS = 3;
inline Position const LDW_ROOM_CENTER(-598.0f, 2211.13f, 50.01f);
constexpr float LDW_SPAWN_MATCH = 3.0f;
constexpr float LDW_DOOR_ARRIVED = 2.0f;
constexpr float LDW_CENTER_ARRIVED = 5.0f;
constexpr uint32 LDW_WAVE_GAP_MS = 3000;

constexpr float LDW_PUSH_MANA_PCT = 5.0f;
constexpr uint32 LDW_WAVE_MS_NORMAL = 60000;
constexpr uint32 LDW_WAVE_MS_HEROIC = 45000;
constexpr uint32 LDW_PUSH_REACT_MS = 500;
constexpr uint32 LDW_PUSH_LEAD_MS = 2000;
constexpr float LDW_PUSH_DRAIN_SHARE = 0.6f;
constexpr float LDW_ADD_ARRIVED = 12.0f;
constexpr uint32 LDW_ADD_ARRIVE_MS = 12000;
constexpr float LDW_PICKUP_REACH = 13.0f;
constexpr uint32 LDW_OPEN_HOLD_MS = 5000;
constexpr uint32 LDW_OPEN_SETTLE_MS = 3000;
constexpr uint32 LDW_FRESH_HOLD_MS = 10000;

constexpr uint32 LDW_DOMINATE_FIRST_MS = 30000;
constexpr uint32 LDW_DOMINATE_MIN_MS = 40000;
constexpr uint32 LDW_DOMINATE_MAX_MS = 45000;
constexpr uint32 LDW_DOMINATE_SAME_MS = 15000;
constexpr int32 LDW_DOMINATE_LEAD_MS = 1000;
constexpr int32 LDW_DOMINATE_LATE_MS = 2500;

constexpr uint32 LDW_VOLLEY_FIRST_MS = 20000;
constexpr uint32 LDW_VOLLEY_REPEAT_MS = 14000;

constexpr uint8 LDW_SWAP_STACKS = 3;
constexpr float LDW_TAUNT_RANGE = 30.0f;

constexpr uint32 LDW_FROSTBOLT_LAST_MS = 1100;
constexpr float LDW_LOW_HEALTH_PCT = 35.0f;
constexpr float LDW_FANATIC_HEALTH_PCT = 60.0f;

constexpr float LDW_THREAT_CAP = 0.9f;
constexpr float LDW_AREA_CAP_MELEE = 1.0f;
constexpr float LDW_AREA_CAP_RANGED = 1.2f;
constexpr float LDW_THREAT_RELEASE = 0.8f;
constexpr float LDW_FAR_THREAT_CAP = 1.0f;
constexpr float LDW_FAR_THREAT_RELEASE = 0.9f;
constexpr float LDW_FAR_THREAT_YARDS = 10.5f;
constexpr float LDW_TANK_RISK = 0.95f;
constexpr float LDW_TANK_RISK_MARGIN = 0.1f;
constexpr float LDW_BRAKE_AREA_REACH = 12.0f;

enum class LdwHazardKind : uint8
{
    None,
    DeathAndDecay,
    Martyrdom,
    Shade,
    Blast,
    DarkReckoning,
    Deformed
};

enum class LdwTankJob : uint8
{
    Any,
    Low,
    High,
    Spare,
    Boss,
    Adds
};

struct LdwHazard
{
    Position pos;
    float trigger;
    float clear;
    LdwHazardKind kind;
};

inline bool LdwIsEmpty(Position const& pos) { return !pos.GetPositionX() && !pos.GetPositionY(); }

using IcecrownHelpers::IsTankPlayer;
using IcecrownHelpers::IsDutyBot;
bool IsDominated(Unit* unit);
std::vector<Player*> MembersOnMap(Player* bot);
Unit* CurrentTarget(PlayerbotAI* botAI);
std::vector<Player*> BotTanks(Player* bot);
bool HeldByTank(Unit* add);
bool LdwHitsHard(Unit* add);
Player* LdwFanaticTank(Unit* add);
LdwTankJob LdwJobOf(Player* tank, Unit* boss, std::vector<Player*> const& tanks);
bool LdwTankKeeps(Unit* add, Unit* boss, std::vector<Player*> const& tanks);
using IcecrownHelpers::CanPayFor;
using IcecrownHelpers::IsHeroic;
Creature* LdwBoss(PlayerbotAI* botAI);
bool LdwBarrierUp(Player* bot, Unit* boss);
}

#endif
