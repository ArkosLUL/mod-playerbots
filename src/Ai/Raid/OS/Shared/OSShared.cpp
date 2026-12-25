/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "OSShared.h"

#include "Creature.h"
#include "EncounterHelpers.h"
#include "GameTime.h"
#include "Group.h"
#include "GroupReference.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "RaidRedirectThreat.h"

#include <algorithm>
#include <unordered_map>

namespace ObsidianSanctum
{
namespace
{
constexpr std::size_t PORTAL_SQUAD_HEALERS = 2;
constexpr float MELEE_STAND_BACK = 2.0f;

constexpr float CREATURE_LIST_RADIUS = 250.0f;
Position const CREATURE_LIST_CENTER = {3247.0f, 532.0f, 58.0f, 0.0f};
std::vector<uint32> const LISTED_ENTRIES = {
    NpcId::FlameTsunami,     NpcId::TwilightFissure,   NpcId::LavaBlaze,         NpcId::TwilightWhelp,
    NpcId::AcolyteOfShadron, NpcId::AcolyteOfVesperon, NpcId::DiscipleOfShadron, NpcId::DiscipleOfVesperon,
};

struct CreatureLists
{
    uint32 tick = 0;
    std::unordered_map<uint32, GuidVector> byPhase;
};

RaidInstanceState<CreatureLists> creatureLists;

GuidVector const& ListedCreatures(Player* bot)
{
    CreatureLists& lists = creatureLists.For(bot->GetInstanceId());
    if (lists.tick != OsWorldTick())
    {
        lists.tick = OsWorldTick();
        lists.byPhase.clear();
    }

    auto const [list, missing] = lists.byPhase.try_emplace(bot->GetPhaseMask());
    if (missing)
        list->second = EncounterHelpers::FindCreatureGuidsAround(bot, CREATURE_LIST_CENTER, CREATURE_LIST_RADIUS,
                                                                 LISTED_ENTRIES);
    return list->second;
}
}

InstanceScript* OsInstance(Player* bot)
{
    return bot && bot->GetMapId() == OS_MAP_ID ? bot->GetInstanceScript() : nullptr;
}

bool OsFightInProgress(Player* bot, uint32 dataId)
{
    InstanceScript* instance = OsInstance(bot);
    return instance && instance->GetBossState(dataId) == IN_PROGRESS;
}

Creature* OsBoss(Player* bot, uint32 dataId)
{
    InstanceScript* instance = OsInstance(bot);
    Creature* boss = instance ? bot->GetMap()->GetCreature(instance->GetGuidData(dataId)) : nullptr;
    return boss && boss->IsAlive() ? boss : nullptr;
}

Creature* OsBossNear(Player* bot, uint32 dataId, float range)
{
    Creature* boss = OsBoss(bot, dataId);
    return boss && bot->InSamePhase(boss) && bot->IsWithinDist(boss, range) ? boss : nullptr;
}

uint32 OsWorldTick() { return static_cast<uint32>(GameTime::GetGameTimeMS().count()); }

std::vector<Creature*> OsCreaturesNear(Player* bot, std::vector<uint32> const& entries, float range)
{
    std::vector<Creature*> found;
    if (!bot || bot->GetMapId() != OS_MAP_ID)
        return found;

    for (ObjectGuid const& guid : ListedCreatures(bot))
    {
        Creature* creature = bot->GetMap()->GetCreature(guid);
        if (creature && creature->IsAlive() && bot->IsWithinDist(creature, range, false) &&
            std::find(entries.begin(), entries.end(), creature->GetEntry()) != entries.end())
            found.push_back(creature);
    }
    return found;
}

std::vector<Player*> OsRaiders(Player* bot)
{
    std::vector<Player*> raiders;
    Group* group = bot ? bot->GetGroup() : nullptr;
    for (GroupReference* ref = group ? group->GetFirstMember() : nullptr; ref; ref = ref->next())
        if (Player* member = ref->GetSource())
            raiders.push_back(member);

    return raiders;
}

std::vector<Player*> OsLivingRaiders(Player* bot)
{
    std::vector<Player*> raiders = OsRaiders(bot);
    std::erase_if(raiders, [bot](Player* member) { return !member->IsAlive() || !member->IsInMap(bot); });
    return raiders;
}

bool IsOsDutyBot(Player* player) { return player && GET_PLAYERBOT_AI(player) && !IsSelfBot(player); }

bool HasTwilightShift(Unit const* unit)
{
    return unit && (unit->HasAura(SpellId::TwilightShift) || unit->HasAura(SpellId::TwilightShiftAlt));
}

bool Selectable(Unit const* unit) { return !unit->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE); }

Player* HeldBy(Unit const* unit) { return unit->GetVictim() ? unit->GetVictim()->ToPlayer() : nullptr; }

Point At(WorldObject const* object) { return {object->GetPositionX(), object->GetPositionY()}; }

Stance StanceOf(WorldObject const* object) { return {At(object), object->GetOrientation()}; }

float MeleeStandReach(Player* bot, Unit* target)
{
    return std::max(bot->GetMeleeRange(target) - MELEE_STAND_BACK, 1.0f);
}

bool OsTaunt(Player* bot, Unit* target)
{
    PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
    return EncounterHelpers::ClassTauntReady(botAI) && EncounterHelpers::CastClassTaunt(botAI, target);
}

bool OsRedirectWaiting(Player const* bot)
{
    return bot->HasAura(SpellId::Misdirection) || bot->HasAura(SpellId::TricksOfTheTrade);
}

bool OsRedirectRunning(Player const* bot)
{
    return OsRedirectWaiting(bot) || bot->HasAura(SPELL_MISDIRECTION_PROC) ||
           bot->HasAura(SpellId::TricksOfTheTradeProc);
}

std::vector<ObjectGuid> OsPortalSquadOf(Player* bot, ObjectGuid lastHealer, std::size_t healersOut)
{
    std::vector<Player*> healers;
    std::vector<Player*> squad;
    Player* secondOffTank = nullptr;
    for (Player* member : OsLivingRaiders(bot))
    {
        if (!IsOsDutyBot(member))
            continue;

        if (PlayerbotAI::IsAssistTankOfIndex(member, 1, true))
            secondOffTank = member;
        else if (!PlayerbotAI::IsTank(member))
            (PlayerbotAI::IsHeal(member) ? healers : squad).push_back(member);
    }

    auto const byGuid = [lastHealer](Player const* lhs, Player const* rhs)
    {
        return std::make_pair(lhs->GetGUID() == lastHealer, lhs->GetGUID()) <
               std::make_pair(rhs->GetGUID() == lastHealer, rhs->GetGUID());
    };
    std::sort(healers.begin(), healers.end(), byGuid);
    std::sort(squad.begin(), squad.end(), byGuid);

    std::size_t const out = healers.size() > healersOut ? healersOut : 1;
    std::size_t const in = std::min(PORTAL_SQUAD_HEALERS, healers.size() - std::min(out, healers.size()));
    squad.insert(squad.begin(), healers.begin(), healers.begin() + in);
    if (secondOffTank)
        squad.push_back(secondOffTank);

    std::vector<ObjectGuid> guids;
    for (Player const* member : squad)
        guids.push_back(member->GetGUID());

    return guids;
}

void OsNote(Player* bot, char const* key, std::string const& value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
}

void OsNoteUnit(Player* bot, char const* key, std::string const& why, Unit* unit)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, why + (unit ? RaidObs::DescribeAssignment(unit->GetGUID()) : "none"));
}
}
