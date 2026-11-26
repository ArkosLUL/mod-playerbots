/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangCommon.h"

#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCEncounterGate.h"
#include "ICCSharedHelpers.h"
#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Saurfang.h"

namespace IccSaurfang
{
namespace
{
constexpr float ROOM_RADIUS = 80.0f;
}

bool IsTankPlayer(Player* player) { return PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true); }

bool IsDutyBot(Player* player) { return GET_PLAYERBOT_AI(player) && !IsSelfBot(player); }

void Note(Player* bot, char const* key, char const* value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
}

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

Player* LooseVictim(Unit* beast)
{
    Unit* victim = beast->GetVictim();
    Player* player = victim ? victim->ToPlayer() : nullptr;
    return player && !IsTankPlayer(player) ? player : nullptr;
}

uint32 BloodPowerPeakFor(Player* tank)
{
    return tank->HasAura(SPELL_DBS_MARK) ? DBS_BLOOD_POWER_PEAK_MARKED : DBS_BLOOD_POWER_PEAK;
}

bool IsDbsLive(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || bot->GetMapId() != ICC_MAP_ID)
        return false;

    InstanceScript* instance = bot->GetInstanceScript();
    return instance && instance->GetBossState(ICC_BOSS_DEATHBRINGER_SAURFANG) == IN_PROGRESS;
}

Creature* GetDbsBoss(PlayerbotAI* botAI)
{
    if (!IsDbsLive(botAI))
        return nullptr;

    Player* bot = botAI->GetBot();
    InstanceScript* instance = bot->GetInstanceScript();
    Creature* boss = ObjectAccessor::GetCreature(*bot, instance->GetGuidData(ICC_BOSS_DEATHBRINGER_SAURFANG));
    return boss && boss->IsAlive() && boss->IsInCombat() ? boss : nullptr;
}

bool IsDbsArmyHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return IsDbsLive(botAI) ||
           (bot->GetMapId() == ICC_MAP_ID && bot->GetExactDist2d(ICC_DBS_BOSS_SPOT) <= ROOM_RADIUS);
}

RaidBurstWindow IccSaurfangBurstWindow(PlayerbotAI* botAI)
{
    RaidBurstWindow window;
    Creature* boss = GetDbsBoss(botAI);
    window.allowLust = boss && boss->HasAura(SPELL_DBS_FRENZY);
    return window;
}

std::vector<uint32> const& GetDbsOpenerBosses(PlayerbotAI* /*botAI*/)
{
    static std::vector<uint32> const bosses = {NPC_DBS_SAURFANG};
    return bosses;
}
}
