/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperCommon.h"

#include <algorithm>

#include "Deathwhisper.h"
#include "Group.h"
#include "ICCDefinitions.h"
#include "ICCEncounterGate.h"
#include "InstanceScript.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "SpellInfo.h"

namespace IccDeathwhisper
{
bool IsTankPlayer(Player* player) { return PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true); }

bool IsDutyBot(Player* player) { return GET_PLAYERBOT_AI(player) && !IsSelfBot(player); }

bool IsDominated(Unit* unit) { return unit && unit->HasAura(SPELL_LDW_DOMINATE_MIND); }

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
        if (member && member->IsAlive() && member->IsInMap(bot))
            members.push_back(member);
    }

    return members;
}

Unit* CurrentTarget(PlayerbotAI* botAI)
{
    return botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
}

std::vector<Player*> BotTanks(Player* bot)
{
    std::vector<Player*> tanks;
    for (Player* member : MembersOnMap(bot))
        if (IsDutyBot(member) && IsTankPlayer(member) && !IsDominated(member))
            tanks.push_back(member);

    std::sort(tanks.begin(), tanks.end(),
              [](Player* a, Player* b)
              {
                  bool const mainA = PlayerbotAI::IsMainTank(a);
                  bool const mainB = PlayerbotAI::IsMainTank(b);
                  return mainA != mainB ? mainA : a->GetGUID() < b->GetGUID();
              });
    return tanks;
}

bool HeldByTank(Unit* add)
{
    Unit* victim = add->GetVictim();
    return victim && victim->IsPlayer() && IsTankPlayer(victim->ToPlayer());
}

bool CanPayFor(Player* bot, SpellInfo const* info)
{
    if (info->PowerType >= static_cast<uint32>(MAX_POWERS))
        return true;

    return static_cast<int32>(bot->GetPower(Powers(info->PowerType))) >=
           info->CalcPowerCost(bot, info->GetSchoolMask());
}

bool IsHeroic(Player* bot)
{
    Difficulty const difficulty = GetRaidMapDifficulty(bot);
    return difficulty == RAID_DIFFICULTY_10MAN_HEROIC || difficulty == RAID_DIFFICULTY_25MAN_HEROIC;
}

Creature* LdwBoss(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->GetMapId() != ICC_MAP_ID || !IccDeathwhisperDefinition().Live(botAI))
        return nullptr;

    InstanceScript* instance = bot->GetInstanceScript();
    Creature* boss = instance ? ObjectAccessor::GetCreature(*bot, instance->GetGuidData(ICC_BOSS_LADY_DEATHWHISPER))
                              : nullptr;
    return boss && boss->IsAlive() ? boss : nullptr;
}

bool LdwBarrierUp(Player* bot, Unit* boss)
{
    bool const barrier = boss->HasAura(SPELL_LDW_MANA_BARRIER);
    RaidObs::NoteDerived(bot, "ldw.phase", barrier ? "1" : "2");
    return barrier;
}

RaidBurstWindow IccDeathwhisperBurstWindow(PlayerbotAI* botAI)
{
    RaidBurstWindow window;
    Creature* boss = LdwBoss(botAI);
    window.allowLust = boss && !boss->HasAura(SPELL_LDW_MANA_BARRIER);
    return window;
}
}
