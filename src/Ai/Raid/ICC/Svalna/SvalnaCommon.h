/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSVALNACOMMON_H
#define PLAYERBOTS_ICCSVALNACOMMON_H

#include <unordered_map>
#include <utility>
#include <vector>

#include "Define.h"
#include "ObjectGuid.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace IccSvalna
{
constexpr uint32 NPC_SS_SVALNA = 37126;
constexpr uint32 NPC_SS_ARNATH_UNDEAD = 37491;
constexpr uint32 NPC_SS_BRANDON_UNDEAD = 37493;
constexpr uint32 NPC_SS_GRONDEL_UNDEAD = 37494;
constexpr uint32 NPC_SS_RUPERT_UNDEAD = 37495;

constexpr uint32 NPC_SS_BATTLE_MAIDEN = 37132;
constexpr uint32 NPC_SS_DEATHBRINGER = 38125;
constexpr uint32 NPC_SS_FROSTBINDER = 37127;
constexpr uint32 NPC_SS_HUNTRESS = 37134;
constexpr uint32 NPC_SS_WARLORD = 37133;
constexpr uint32 NPC_SS_CORRUPTED_YMIRJAR = 38184;
constexpr uint32 NPC_SS_WARHAWK = 38154;

constexpr uint32 SS_DATA_SVALNA_GUID = 9;
constexpr uint32 SS_DATA_CAPTAIN_ARNATH_GUID = 31;
constexpr uint8 SS_CAPTAINS = 4;

constexpr uint32 SPELL_SS_IMPALING_SPEAR = 71443;
constexpr uint32 SPELL_SS_CAPTAIN_DIVINE_SHIELD = 71550;
constexpr uint32 SPELL_SS_DOMINATE_MIND = 14515;
constexpr uint32 SPELL_SS_SUMMON_UNDEAD = 69516;
constexpr uint32 SPELL_SS_WHIRLWIND = 41056;
constexpr uint32 SPELL_SS_FROZEN_ORB = 71274;
constexpr uint32 SPELL_SS_ARNATH_FLASH_HEAL = 71782;
constexpr uint32 SPELL_SS_EMPOWERED_SHADOW_BOLT = 69528;

constexpr float SS_TANK_DEFENSIVE_PCT = 40.0f;
constexpr float SS_TANK_LAST_RESORT_PCT = 25.0f;

constexpr float SCAN_RANGE = 100.0f;
constexpr uint32 SCAN_MS = 200;
constexpr uint32 STATE_STALE_MS = 1000;
constexpr float TAUNT_RANGE = 30.0f;
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;

enum class Stop : uint8
{
    Kick,
    Stun
};

struct TargetMemo
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, Unit*> picks;
};

bool IsTankPlayer(Player* player);
bool IsDutyBot(Player* player);
void NoteDerived(Player* bot, char const* key, char const* value);
Creature* SlotCreature(Player* bot, uint32 data);
bool Casting(Unit* caster, uint32 spellId);
bool IsRaisedCaptain(Unit* unit);
bool IsFighting(Unit* unit);
Creature* FightingCaptain(Player* bot, uint8 slot);
bool AnyCaptainFighting(Player* bot);
bool CaptainHits(Player* bot, Player* member);
std::vector<Player*> MembersOnMap(Player* bot);
char const* ReadyKick(Player* member, Unit* caster, Stop stop);
void AssignKicks(std::unordered_map<ObjectGuid, ObjectGuid>& kicks,
                 std::vector<std::pair<Creature*, Stop>> const& casters, std::vector<Player*> const& members);
Creature* KickFor(std::unordered_map<ObjectGuid, ObjectGuid> const& kicks, Player* bot);
bool Shielded(Unit* svalna);

bool IsSsLive(PlayerbotAI* botAI);
Creature* GetSsSvalna(PlayerbotAI* botAI);
bool IsSsShielded(PlayerbotAI* botAI, Unit* svalna);
}

#endif
