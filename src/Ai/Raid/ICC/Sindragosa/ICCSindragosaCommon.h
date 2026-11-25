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
#include "ObjectGuid.h"
#include "Position.h"

class Creature;
class Player;
class PlayerbotAI;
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
constexpr uint32 SPELL_SG_UNCHAINED_MAGIC = 69762;
constexpr uint32 SPELL_SG_INSTABILITY = 69766;
constexpr uint32 SPELL_SG_CHILLED_TO_THE_BONE = 70106;
constexpr uint32 SPELL_SG_FROST_BEACON = 70126;
constexpr uint32 SPELL_SG_ICE_TOMB = 70157;
constexpr uint32 SPELL_SG_ASPHYXIATION = 71665;
constexpr uint32 SPELL_SG_FROST_BOMB_VISUAL = 70022;
constexpr uint32 SPELL_SG_HAND_OF_FREEDOM = 1044;

inline Position const ICC_SG_LAND(4419.19f, 2484.57f, 203.385f);
inline Position const ICC_SG_FAR_STATION(4525.6f, 2485.15f, 245.082f);
inline Position const ICC_SG_STAGE(4346.0f, 2484.57f, 206.2f);
inline Position const ICC_SG_BEACON_SPOTS_25[] = {
    {4362.0f, 2471.57f, 203.38f}, {4362.0f, 2497.57f, 203.38f}, {4368.0f, 2471.57f, 203.38f},
    {4368.0f, 2497.57f, 203.38f}, {4362.0f, 2484.57f, 203.38f}, {4368.0f, 2484.57f, 203.38f}};
inline Position const ICC_SG_BEACON_SPOTS_10[] = {{4364.0f, 2478.07f, 203.38f}, {4364.0f, 2491.07f, 203.38f}};

enum class IccSindragosaPhaseId : uint8
{
    Ground,
    Air,
    Last,
};

constexpr float GATE_RANGE = 120.0f;
constexpr float BUFFET_HIDE_BEHIND = 4.0f;
constexpr float HEAL_REACH = 38.0f;
constexpr uint32 SWAP_WALK_MS = 12000;

struct Polar
{
    float deg;
    float r;
};

constexpr Polar STAND_HOLDER{90.0f, 20.0f};
constexpr Polar COLD_HOLDER{90.0f, 30.0f};
constexpr Polar STAND_MELEE{170.0f, 14.0f};
constexpr Polar STAND_RANGED{180.0f, 30.0f};
constexpr Polar COLD_ESCAPES[] = {{150.0f, 30.0f}, {180.0f, 30.0f}, {210.0f, 30.0f}};
constexpr Polar TOMB_SPOTS[] = {{140.0f, 31.0f}, {215.0f, 31.0f}};

struct TargetMemo
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, Unit*> picks;
};

bool IsTankPlayer(Player* player);
bool IsDutyBot(Player* player);
bool IsHealer(Player* player);
bool IsHeroic(Player* bot);
void NoteDerived(Player* bot, char const* key, std::string const& value);
void NoteDerived(Player* bot, char const* key, char const* value);
std::string Tag(char const* rule, Unit const* unit);
std::string Tag(char const* rule, ObjectGuid const& guid);
Position PolarSpot(Position const& anchor, Polar const& polar);
Creature* BossUnit(Player* bot);
IccSindragosaPhaseId PhaseOf(Unit const* boss);
std::vector<Player*> MembersOnMap(Player* bot);
bool IsTombed(Player* member);
bool IsBeaconed(Player* member);
bool CarriesUnchained(Player* member);
uint32 BuffetStacks(Player* member, Unit* boss);
bool CastingBreath(Unit* boss);
Player* PlayerOf(Player* bot, ObjectGuid const& guid);

IccSindragosaPhaseId IccSindragosaPhase(Player* bot, Unit const* boss);

Creature* GetSgBoss(PlayerbotAI* botAI);
bool IsSgLive(PlayerbotAI* botAI);
bool IsSgPresent(PlayerbotAI* botAI);
}

#endif
