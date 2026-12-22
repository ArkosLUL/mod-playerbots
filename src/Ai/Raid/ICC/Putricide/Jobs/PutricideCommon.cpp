/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideCommon.h"

#include <algorithm>
#include <string>
#include <vector>

#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCData.h"
#include "ICCEncounterGate.h"
#include "ICCSharedHelpers.h"
#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Putricide.h"
#include "PutricideState.h"
#include "RaidCombatHelpers.h"
#include "RaidResistAura.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "Timer.h"

namespace IccPutricide
{
namespace
{
constexpr float LIVE_RANGE = 80.0f;
constexpr float PLAYER_REACH = 1.5f;
constexpr float MELEE_LEAD = 4.0f / 3.0f;
constexpr float SPIT_MIN_DIST = 5.0f;
constexpr uint32 SPIT_LANDING_SLACK_MS = 500;
constexpr uint32 LUST_FALLBACK_MS = 30000;
constexpr float WALL_REACH = 20.0f;
constexpr float WALL_BACK = 0.5f;
constexpr float WALL_OUT_X = 0.7986f;
constexpr float WALL_OUT_Y = 0.6018f;
}

bool OnPpFloor(Position const& at, float margin)
{
    if (at.GetExactDist2d(ICC_PP_CENTER) <= ROOM_RADIUS - margin)
        return true;

    float const out = (at.GetPositionX() - ICC_PP_WALL_STACK.GetPositionX()) * WALL_OUT_X +
                      (at.GetPositionY() - ICC_PP_WALL_STACK.GetPositionY()) * WALL_OUT_Y;
    return at.GetExactDist2d(ICC_PP_WALL_STACK) <= WALL_REACH - margin && out <= -WALL_BACK - margin;
}

uint8 PhaseOf(Unit* boss) { return boss->HealthAbovePct(80) ? 1 : (boss->HealthAbovePct(35) ? 2 : 3); }

Player* MemberOf(Player* bot, ObjectGuid guid)
{
    if (guid.IsEmpty())
        return nullptr;

    Player* member = ObjectAccessor::FindPlayer(guid);
    return member && member->IsAlive() && IccSameInstance(bot, member) ? member : nullptr;
}

float MeleeRange(Creature* boss) { return boss->GetCombatReach() + PLAYER_REACH + MELEE_LEAD; }

float PpRangedReach(Player* bot) { return bot->getClass() == CLASS_HUNTER ? PP_HUNTER_REACH : PP_RANGED_REACH; }

Creature* PutricideUnit(Player* bot)
{
    InstanceScript* instance = bot->GetMapId() == ICC_MAP_ID ? bot->GetInstanceScript() : nullptr;
    return instance ? ObjectAccessor::GetCreature(*bot, instance->GetGuidData(ICC_BOSS_PROFESSOR_PUTRICIDE)) : nullptr;
}

Creature* IdlePutricide(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsInWorld() || !bot->IsAlive() || bot->GetMapId() != ICC_MAP_ID ||
        bot->GetExactDist2d(ICC_PP_CENTER) > LIVE_RANGE)
        return nullptr;

    Creature* boss = PutricideUnit(bot);
    return boss && boss->IsAlive() && !boss->IsInCombat() && !boss->IsInEvadeMode() ? boss : nullptr;
}

Creature* RiddenAbomination(Player* bot)
{
    Unit* base = bot->GetVehicleBase();
    Creature* abo = base ? base->ToCreature() : nullptr;
    uint32 const entry = abo ? abo->GetEntry() : 0;
    return entry == NPC_PP_ABOMINATION_10 || entry == NPC_PP_ABOMINATION_25 ? abo : nullptr;
}

bool IsTauntDps(Player* member)
{
    return IsRaidDpsBot(member) &&
           (member->getClass() == CLASS_DEATH_KNIGHT || member->getClass() == CLASS_PALADIN);
}

bool WakeFromCast(Player* member, int32 dueMs)
{
    PlayerbotAI* memberAI = IsDutyBot(member) ? GET_PLAYERBOT_AI(member) : nullptr;
    Spell* cast = memberAI ? member->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
    if (!cast || cast->getState() != SPELL_STATE_PREPARING || cast->GetCastTimeRemaining() <= dueMs)
        return false;

    memberAI->RequestSpellInterrupt();
    return true;
}

uint32 PpSpitFlightMs(Unit* abo, Unit* target, SpellInfo const* spit)
{
    if (!spit || spit->Speed <= 0.0f || !target)
        return 0;

    float const dist = std::max(SPIT_MIN_DIST, abo->GetExactDist(target));
    return static_cast<uint32>(dist / spit->Speed * IN_MILLISECONDS) + SPIT_LANDING_SLACK_MS;
}

Creature* GetPpBoss(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != ICC_MAP_ID || bot->GetExactDist2d(ICC_PP_CENTER) > LIVE_RANGE)
        return nullptr;

    Creature* boss = PutricideUnit(bot);
    return boss && boss->IsAlive() && boss->IsInCombat() ? boss : nullptr;
}

bool IsPpLive(PlayerbotAI* botAI) { return GetPpBoss(botAI) != nullptr; }

RaidBurstWindow IccPutricideBurstWindow(PlayerbotAI* botAI)
{
    RaidBurstWindow window;
    PpState const* st = LiveState(botAI);
    if (!st || st->phase != 3 || !st->phase3Ms)
    {
        window.allowLust = false;
        return window;
    }

    bool const resumed = st->resumedMs && static_cast<int32>(st->resumedMs - st->phase3Ms) >= 0;
    window.allowLust = st->heroic || resumed || getMSTimeDiff(st->phase3Ms, getMSTime()) >= LUST_FALLBACK_MS;
    return window;
}

std::vector<uint32> const& GetPpOpenerBosses(PlayerbotAI* /*botAI*/)
{
    static std::vector<uint32> const bosses = {NPC_PP_PUTRICIDE};
    return bosses;
}

uint8 IccPutricideResistSchools(PlayerbotAI* /*botAI*/, uint8 /*previous*/)
{
    return RAID_RESIST_SHADOW | RAID_RESIST_NATURE;
}
}
