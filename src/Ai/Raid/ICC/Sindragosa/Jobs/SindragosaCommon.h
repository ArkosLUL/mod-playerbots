/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSACOMMON_H
#define PLAYERBOTS_ICCSINDRAGOSACOMMON_H

#include <string>
#include <unordered_map>
#include <vector>

#include "Define.h"
#include "ICCSharedHelpers.h"
#include "ObjectGuid.h"
#include "Position.h"

class Creature;
class Player;
class PlayerbotAI;
class Spell;
class Unit;

namespace IccSindragosa
{
constexpr uint32 SG_DATA_SINDRAGOSA = 11;
constexpr uint32 NPC_SG_SINDRAGOSA = 36853;
constexpr uint32 NPC_SG_ICE_TOMB = 36980;
constexpr uint32 NPC_SG_FROST_BOMB = 37186;

constexpr uint32 SPELL_SG_BLISTERING_COLD = 70123;
constexpr uint32 SPELL_SG_FROST_BREATH = 69649;
constexpr uint32 SPELL_SG_FROST_BREATH_LAST = 73061;
constexpr uint32 SPELL_SG_MYSTIC_BUFFET = 70127;
constexpr uint32 SPELL_SG_MYSTIC_BUFFET_PULSE = 70128;
constexpr uint32 SPELL_SG_UNCHAINED_MAGIC = 69762;
constexpr uint32 SPELL_SG_INSTABILITY = 69766;
constexpr uint32 SPELL_SG_CHILLED_TO_THE_BONE = 70106;
constexpr uint32 SPELL_SG_FROST_BEACON = 70126;
constexpr uint32 SPELL_SG_ICE_TOMB = 70157;
constexpr uint32 SPELL_SG_ICE_TOMB_UNTARGETABLE = 69700;
constexpr uint32 SPELL_SG_ASPHYXIATION = 71665;
constexpr uint32 SPELL_SG_FROST_BOMB_VISUAL = 70022;
constexpr uint32 SPELL_SG_HAND_OF_FREEDOM = 1044;
constexpr uint32 SPELL_SG_TAIL_SMASH = 71077;

inline Position const ICC_SG_LAND(4419.19f, 2484.57f, 203.385f);
inline Position const ICC_SG_FAR_STATION(4525.6f, 2485.15f, 245.082f);
inline Position const ICC_SG_STAGE(4453.0f, 2484.57f, 203.38f);
inline Position const ICC_SG_BEACON_SPOTS_25[] = {
    {4426.0f, 2479.57f, 203.38f}, {4426.0f, 2482.57f, 203.38f}, {4438.0f, 2487.57f, 203.38f},
    {4438.0f, 2490.57f, 203.38f}, {4438.0f, 2471.57f, 203.38f}, {4438.0f, 2474.57f, 203.38f}};
inline Position const ICC_SG_BEACON_SPOTS_10[] = {{4426.0f, 2479.57f, 203.38f}, {4426.0f, 2482.57f, 203.38f}};

enum class IccSindragosaPhaseId : uint8
{
    Ground,
    Air,
    Last,
};

constexpr float GATE_RANGE = 120.0f;
constexpr size_t BOMBS_PER_AIR_PHASE = 4;
constexpr uint32 BOMB_LANDS_MS = 5500;
constexpr uint32 BOMB_GAP_MS = 6000;
constexpr float BUFFET_HIDE_BEHIND = 4.0f;
constexpr float HEAL_REACH = 38.0f;
constexpr float BACKLASH_KEEP = 21.5f;
constexpr float CARRIER_CROWD = 20.5f;
constexpr float FAR_CROWD = 20.1f;
constexpr float BODY_KEEP = 4.5f;
constexpr float FLOOR_TOLERANCE = 1.5f;
constexpr float FLOOR_LEVEL_SLACK = 1.5f;
constexpr float LAST_PHASE_SAVE_PCT = 45.0f;

struct Polar
{
    float deg;
    float r;
};

// keep r under her 20.75 yd chase stop minus the anchor drift, a holder walking past it pulls her onto itself
constexpr Polar STAND_HOLDER{270.0f, 18.0f};
constexpr Polar COLD_HOLDER{270.0f, 27.0f};
constexpr Polar STAND_MELEE{13.0f, 17.0f};
constexpr Polar STAND_FLANK{320.0f, 14.0f};
constexpr Polar COLD_FREE{300.0f, 27.0f};
constexpr Polar STAND_RANGED{0.0f, 30.0f};
constexpr Polar STAND_HEALER{348.31f, 29.61f};
constexpr Polar STAND_HOLDER_HEALER{324.46f, 34.41f};
constexpr Polar COLD_ESCAPES[] = {{0.0f, 30.0f}, {20.0f, 30.0f}, {40.0f, 31.0f}};
constexpr Polar LAST_TOMB{338.0f, 19.0f};
constexpr Polar LAST_CLEAVE{3.0f, 19.0f};
constexpr Polar TAIL_SMASH{90.0f, 20.0f};
constexpr float TAIL_KEEP = 23.0f;
constexpr float COLD_RANGE = 29.5f;
constexpr float COLD_STEP = 27.0f;

struct TombHide
{
    float turn;
    float behind;
};

constexpr TombHide MELEE_HIDE{3.0f, 4.0f};
constexpr TombHide RANGED_HIDE{3.0f, 9.0f};
constexpr TombHide HOLDER_HEALER_HIDE{-3.0f, 9.0f};

struct TargetMemo
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, Unit*> picks;
};

using IcecrownHelpers::IsTankPlayer;
using IcecrownHelpers::IsDutyBot;
using IcecrownHelpers::IsHealer;
using IcecrownHelpers::IsHeroic;
using IcecrownHelpers::NoteDerived;
std::string Tag(char const* rule, Unit const* unit);
std::string Tag(char const* rule, ObjectGuid const& guid);
Position PolarSpot(Position const& anchor, Polar const& polar);
float BearingDeg(Position const& from, Position const& to);
Position HideFrom(Position const& her, Position const& tomb, TombHide const& hide);
float TowardTail(float deg);
Position TailSmashPoint(Unit const* boss);
bool SegmentClear(std::vector<Position> const& hazards, Position const& from, Position const& to, float keep);
bool FloorSpotFrom(Player* bot, Position const& from, Position const& wanted, float levelSlack, Position& out);
Creature* BossUnit(Player* bot);
IccSindragosaPhaseId PhaseOf(Unit const* boss);
using IcecrownHelpers::MembersOnMap;
bool IsTombed(Player* member);
bool IsBeaconed(Player* member);
bool CarriesUnchained(Player* member);
uint32 BuffetStacks(Player* member, Unit* boss);
Spell* BreathCast(Unit* boss);
Spell* ColdCast(Unit* boss);
using IcecrownHelpers::PlayerOf;

IccSindragosaPhaseId IccSindragosaPhase(Player* bot, Unit const* boss);

Creature* GetSgBoss(PlayerbotAI* botAI);
bool IsSgLive(PlayerbotAI* botAI);
bool IsSgPresent(PlayerbotAI* botAI);
}

#endif
