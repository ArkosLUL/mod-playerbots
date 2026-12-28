/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGCOMMON_H
#define PLAYERBOTS_ICCLICHKINGCOMMON_H

#include <functional>
#include <string>
#include <vector>

#include "Define.h"
#include "EncounterHelpers.h"
#include "ICCData.h"
#include "ICCSharedHelpers.h"
#include "ObjectGuid.h"
#include "Position.h"

class Aura;
class Creature;
class Player;
class PlayerbotAI;
class SpellInfo;
class Unit;

namespace IccLichKing
{
constexpr uint32 LK_DATA_THE_LICH_KING = 12;
constexpr uint32 LK_DATA_ARTHAS_PLATFORM = 38;

constexpr uint32 NPC_LK_DRUDGE_GHOUL = 37695;
constexpr uint32 NPC_LK_SHAMBLING_HORROR = 37698;
constexpr uint32 NPC_LK_RAGING_SPIRIT = 36701;
constexpr uint32 NPC_LK_ICE_SPHERE = 36633;
constexpr uint32 NPC_LK_SHADOW_TRAP = 39137;
constexpr uint32 NPC_LK_VALKYR = 36609;
constexpr uint32 NPC_LK_VILE_SPIRIT = 37799;
constexpr uint32 NPC_LK_WICKED_SPIRIT = 39190;
constexpr uint32 NPC_LK_SPIRIT_WARDEN = 36824;

constexpr uint32 SPELL_LK_NECROTIC_PLAGUE = 70337;
constexpr uint32 SPELL_LK_NECROTIC_PLAGUE_JUMP = 70338;
constexpr uint32 SPELL_LK_SOUL_REAPER = 69409;
constexpr uint32 SPELL_LK_SOUL_REAPER_HASTE = 69410;
constexpr uint32 SPELL_LK_SOUL_SHRIEK = 69242;
constexpr uint32 SPELL_LK_SPIRIT_BURST = 70503;
constexpr uint32 SPELL_LK_SHAMBLING_ENRAGE = 72143;
constexpr uint32 SPELL_LK_SHAMBLING_SHOCKWAVE = 72149;
constexpr uint32 SPELL_LK_PLAGUE_SIPHON = 74074;
constexpr uint32 SPELL_LK_SHAMBLING_FRENZY = 28747;
constexpr uint32 SPELL_LK_SIT = 73220;
constexpr uint32 SPELL_LK_HARVEST_TELEPORT = 72546;
constexpr uint32 SPELL_LK_TREE_OF_LIFE = 33891;
constexpr uint32 SPELL_LK_INFERNO = 1122;
constexpr uint32 SPELL_DEMONIC_CIRCLE_SUMMON = 48018;
constexpr uint32 SPELL_DEMONIC_CIRCLE_TELEPORT = 48020;

inline Position const LK_CENTER(503.63f, -2124.66f, 840.857f);
inline Position const LK_FROSTMOURNE(495.71f, -2523.76f, 1049.95f);

inline constexpr uint32 ICC_LK_FIRST_WINTER[]  = {68981, 74270, 74271, 74272};
inline constexpr uint32 ICC_LK_SECOND_WINTER[] = {72259, 74273, 74274, 74275};
inline constexpr uint32 ICC_LK_HARVEST_SOUL[]  = {68980, 74325, 74326, 74327};
inline constexpr uint32 ICC_LK_HARVEST_SOULS[] = {73654, 74295, 74296, 74297};

enum class IccLichKingPhaseId : uint8
{
    One,
    Winter1,
    Two,
    Winter2,
    Three,
    Frostmourne,
    Outro,
};

enum class LkHarvestDuty : uint8
{
    None,
    Warden,
    Kick,
    Stun,
    Form,
    Heal,
    Dispel,
    Nuke,
};

constexpr float GATE_RANGE = 120.0f;
constexpr uint32 SWEEP_RETRY_MS = 1000;

constexpr float FLOOR_Z = 840.857f;
constexpr float FM_FLOOR_Z = 1049.95f;
constexpr float FM_SPOT_RADIUS = 28.0f;
constexpr float RING_INNER = 49.0f;
constexpr float RING_OUTER = 62.0f;

constexpr float PARK = 1.0f;
constexpr float UNPARK = 2.5f;
static_assert(PARK < UNPARK, "a walk has to end inside its own trigger");
constexpr float RELATCH = 2.0f;

constexpr float SPUR_HOLD = 46.0f;
constexpr float RANGED_REACH = 30.0f;
constexpr float TAUNT_RANGE = 30.0f;

constexpr uint8 WINTER_FIRST = 1;
constexpr uint8 WINTER_SECOND = 2;
constexpr uint8 WINTERS_UNKNOWN = WINTER_FIRST | WINTER_SECOND;

constexpr float PLATFORM_REACH = 120.0f;
constexpr float ANCHOR_MAX_R = 40.0f;
constexpr float SPOT_MOVED = 0.5f;
constexpr float SWEEP_STEP = 2.0f;
constexpr float SIDE_R = 32.0f;
constexpr uint8 SIDE_EAST = 1;
constexpr uint8 SIDE_WEST = 2;

struct Polar
{
    float deg;
    float r;
};

constexpr float TRICKS_RANGE = 20.0f;
constexpr float FACE_PICK_DEG = 20.0f;
constexpr float FACE_KEEP_DEG = 30.0f;

struct FloorContext
{
    bool frostmourne = false;
    bool heightKnown = false;
    bool ringStandable = true;
    bool rim = false;
};

using Accept = std::function<bool(Position const&)>;

IccLichKingPhaseId IccLichKingPhase(Player* bot, Unit* boss);
bool IccLichKingInFrostmourne(Unit const* unit);

uint8 IccRemorselessWinterOf(Unit* boss);
bool IccBossHasRemorselessWinter(Unit* boss);
bool IccBossCastingRemorselessWinter(Unit* boss);

Creature* GetLkBoss(PlayerbotAI* botAI);
bool IsLkLive(PlayerbotAI* botAI);

bool IsLkRingStandable(Player* bot);
bool IsLkRingDown(Player* bot);
bool IsLkOffFloor(Position const& p, float spare = 0.0f);
bool IsLkOffFloor(Unit const* unit, float spare = 0.0f);
bool IsLkTargetOffFloor(PlayerbotAI* botAI);
bool IsLkProtectOffFloor(PlayerbotAI* botAI);
bool IsLkFloorGone(PlayerbotAI* botAI);
bool IsLkFloorUnder(Player* player);
bool LkFloorAccepts(Player* bot, float x, float y);

std::vector<Player*> LkMembersOnMap(Player* bot);
bool IsLkDutyBot(Player* player);
bool IsLkTankPlayer(Player* player);
bool IsLkHealer(Player* player);

using IcecrownHelpers::NoteDerived;
std::string Tag(char const* rule, ObjectGuid const& guid);
std::string Tag(char const* rule, Unit const* unit);
Position PolarSpot(Polar const& polar);
Position AtRadius(Position const& pos, float r);
Position Toward(Position const& from, Position const& to, float distance);
float OffDeg(Position const& at, Position const& a, Position const& b);
using IcecrownHelpers::IsHeroic;
bool InRoom(Player* bot);
Creature* BossUnit(Player* bot);
bool IsLive(Creature const* boss);
bool IsIntro(Creature const* boss);
bool IsWinter(IccLichKingPhaseId phase);
bool Harvested(Player* bot);
bool HarvestStunned(Player* bot);
bool HarvestStunned(Player* player, Unit* boss);
IccLichKingPhaseId PhaseOf(Unit* boss, bool harvested, bool pastThree, uint8 winters);
using IcecrownHelpers::PlayerOf;
Unit* FoeOf(Player* bot, ObjectGuid const& guid);
Creature* CreatureOf(Player* bot, ObjectGuid const& guid);
using IcecrownHelpers::CanPayFor;
uint32 SpellIdOf(PlayerbotAI* ai, char const* name);
SpellInfo const* KnownReady(Player* member, uint32 spellId);
Aura* PlagueAura(Unit* unit);
bool HasPlague(Unit* unit);
bool UnableToAct(Player* member);
bool IsTakenAway(Player* member);
bool RingStandable(Player* bot);
FloorContext FloorContextOf(Player* bot);
bool FloorAccepts(Player* bot, float x, float y, FloorContext const& ctx);
std::string Counter(ObjectGuid const& guid);
float FloorZ();
bool InFrostmourne(Player* player);
bool OnPlatform(Player* player);
Position PointAt(Position const& centre, float deg, float r);
float SideDeg(uint8 side);
char const* SideName(uint8 side);
bool InReach(Player* bot, Unit* unit);
bool FloorSeen(Player* bot, Position const& p);
bool PlatformAccepts(Player* bot, Position const& p);
bool Sweep(Position const& from, std::vector<EncounterHelpers::HazardCircle> const& circles, float maxRadius,
           float step, Accept const& accept, Position const* preferNear, float z, Position& out);
}

#endif
