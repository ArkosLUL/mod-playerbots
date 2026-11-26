/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideCommon.h"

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
#include "RaidCombatHelpers.h"
#include "RaidObs.h"
#include "RaidResistAura.h"

namespace IccPutricide
{
namespace
{
constexpr float LIVE_RANGE = 80.0f;
constexpr float PLAYER_REACH = 1.5f;
constexpr float MELEE_LEAD = 4.0f / 3.0f;
}

bool IsTankPlayer(Player* player) { return PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true); }

bool IsDutyBot(Player* player) { return GET_PLAYERBOT_AI(player) && !IsSelfBot(player); }

void NoteDerived(Player* bot, char const* key, std::string const& value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
}

void NoteDerived(Player* bot, char const* key, char const* value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
}

uint8 PhaseOf(Unit* boss) { return boss->HealthAbovePct(80) ? 1 : (boss->HealthAbovePct(35) ? 2 : 3); }

std::vector<Player*> MembersOnMap(Player* bot)
{
    std::vector<Player*> members;
    Group* group = bot->GetGroup();
    if (!group)
    {
        members.push_back(bot);
        return members;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && IccSameInstance(bot, member))
            members.push_back(member);
    }

    return members;
}

Player* MemberOf(Player* bot, ObjectGuid guid)
{
    if (guid.IsEmpty())
        return nullptr;

    Player* member = ObjectAccessor::FindPlayer(guid);
    return member && member->IsAlive() && IccSameInstance(bot, member) ? member : nullptr;
}

float MeleeRange(Creature* boss) { return boss->GetCombatReach() + PLAYER_REACH + MELEE_LEAD; }

Creature* PutricideUnit(Player* bot)
{
    InstanceScript* instance = bot->GetMapId() == ICC_MAP_ID ? bot->GetInstanceScript() : nullptr;
    return instance ? ObjectAccessor::GetCreature(*bot, instance->GetGuidData(ICC_BOSS_PROFESSOR_PUTRICIDE)) : nullptr;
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

uint8 IccPutricidePhase(Player* bot, Unit* boss)
{
    uint8 const phase = PhaseOf(boss);
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "pp.phase", std::to_string(phase));

    return phase;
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
    Creature* boss = GetPpBoss(botAI);
    window.allowLust = boss && PhaseOf(boss) == 3;
    return window;
}

std::vector<uint32> const& GetPpOpenerBosses(PlayerbotAI* /*botAI*/)
{
    static std::vector<uint32> const bosses = {NPC_PP_PUTRICIDE};
    return bosses;
}

uint8 IccPutricideResistSchools(PlayerbotAI* /*botAI*/, uint8 /*previous*/) { return RAID_RESIST_SHADOW; }
}
