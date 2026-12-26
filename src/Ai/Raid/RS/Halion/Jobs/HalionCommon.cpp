/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionCommon.h"

#include <algorithm>
#include <iterator>
#include <unordered_set>

#include "Creature.h"
#include "Group.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RSData.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
constexpr uint32 FIRST_VOLLEY_MS = 21000;
constexpr float VOLLEY_LASTS = 9.0f;
constexpr float NO_VOLLEY = 60.0f;
constexpr uint32 VICTIM_GONE_MS = 2000;
constexpr uint32 PLACES_LEAST = 8;
constexpr uint32 PLACES_STEP = 4;

bool InSameInstance(Player* bot, Player* member)
{
    return member && member->IsInWorld() && member->GetMapId() == bot->GetMapId() &&
           member->GetInstanceId() == bot->GetInstanceId();
}
}

bool IsDutyBot(Player* player) { return player && GET_PLAYERBOT_AI(player) && !IsSelfBot(player); }

bool IsTankPlayer(Player* player)
{
    return player && (PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true));
}

bool IsHealer(Player* player) { return player && PlayerbotAI::IsHeal(player) && !IsTankPlayer(player); }

bool IsHeroicRaid(Player* bot)
{
    Difficulty const difficulty = GetRaidMapDifficulty(bot);
    return difficulty == RAID_DIFFICULTY_10MAN_HEROIC || difficulty == RAID_DIFFICULTY_25MAN_HEROIC;
}

bool IsBigHeroic(Player* bot) { return IsRaid25Man(bot) && IsHeroicRaid(bot); }

RsHalionPlan::RaidSize SizeOf(Player* bot) { return {IsRaid25Man(bot), IsHeroicRaid(bot)}; }

Point At(WorldObject const* object) { return {object->GetPositionX(), object->GetPositionY()}; }

Position Spot(Point point) { return Position(point.x, point.y, HALION_FLOOR); }

float RunSpeed(Player* player) { return std::max(player->GetSpeed(MOVE_RUN), 1.0f); }

HalionRealm RealmOf(Unit const* unit)
{
    return unit->HasAura(SPELL_TWILIGHT_REALM) ? HalionRealm::Twilight : HalionRealm::Physical;
}

bool HasCombustion(Unit const* unit)
{
    return unit->HasAura(SPELL_FIERY_COMBUSTION) || unit->HasAura(SPELL_MARK_OF_COMBUSTION);
}

bool HasConsumption(Unit const* unit)
{
    return unit->HasAura(SPELL_SOUL_CONSUMPTION) || unit->HasAura(SPELL_MARK_OF_CONSUMPTION);
}

std::vector<Player*> MembersOf(Player* bot)
{
    std::vector<Player*> members;
    Group* group = bot->GetGroup();
    if (!group)
    {
        if (bot->IsAlive())
            members.push_back(bot);
        return members;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (InSameInstance(bot, member) && member->IsAlive())
            members.push_back(member);
    }

    return members;
}

std::vector<Player*> LivingIn(std::vector<Player*> const& members, HalionRealm realm)
{
    std::vector<Player*> there;
    std::copy_if(members.begin(), members.end(), std::back_inserter(there),
                 [realm](Player* member) { return member->IsAlive() && RealmOf(member) == realm; });
    return there;
}

Player* PlayerOf(Player* bot, ObjectGuid guid)
{
    Player* player = guid ? ObjectAccessor::GetPlayer(*bot, guid) : nullptr;
    return player && player->IsAlive() && InSameInstance(bot, player) ? player : nullptr;
}

Creature* UnitOf(Player* bot, ObjectGuid guid)
{
    Creature* unit = guid ? bot->GetMap()->GetCreature(guid) : nullptr;
    return unit && unit->IsAlive() ? unit : nullptr;
}

HalionState const* LiveState(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return bot && bot->IsAlive() ? StateOf(bot) : nullptr;
}

HalionDragon const& DragonIn(HalionState const& state, HalionRealm realm)
{
    return realm == HalionRealm::Twilight ? state.twilight : state.physical;
}

Creature* DragonUnit(HalionState const& state, Player* bot)
{
    HalionDragon const& dragon = DragonIn(state, RealmOf(bot));
    return dragon.active ? UnitOf(bot, dragon.guid) : nullptr;
}

Spell* BreathCast(Creature* dragon)
{
    Spell* cast = dragon->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (!cast)
        return nullptr;

    for (uint32 const breath : {SPELL_FLAME_BREATH, SPELL_DARK_BREATH})
        if (cast->GetSpellInfo()->Id == sSpellMgr->GetSpellIdForDifficulty(breath, dragon))
            return cast;

    return nullptr;
}

Duty DutyOf(HalionState const& state, Player const* player)
{
    auto const itr = state.duty.find(player->GetGUID());
    return itr != state.duty.end() ? itr->second : Duty::None;
}

Player* HolderOf(HalionState const& state, Player* bot, Duty job)
{
    for (auto const& [guid, duty] : state.duty)
        if (duty == job)
            if (Player* player = PlayerOf(bot, guid))
                return player;

    return nullptr;
}

void DealPlaces(HalionPlaces& places, std::vector<ObjectGuid> const& crew)
{
    std::unordered_set<ObjectGuid> const here(crew.begin(), crew.end());
    std::unordered_set<uint32> taken;
    for (auto itr = places.index.begin(); itr != places.index.end();)
    {
        if (!here.count(itr->first))
        {
            itr = places.index.erase(itr);
            continue;
        }

        taken.insert(itr->second);
        ++itr;
    }

    uint32 last = 0;
    uint32 next = 0;
    for (ObjectGuid const& guid : crew)
    {
        if (!places.index.count(guid))
        {
            while (taken.count(next))
                ++next;

            taken.insert(next);
            places.index[guid] = next;
        }

        last = std::max(last, places.index[guid]);
    }

    places.capacity = std::max(PLACES_LEAST, (last / PLACES_STEP + 1) * PLACES_STEP);
}

Cutter CutterNow(HalionState const& state, uint32 now)
{
    Cutter beams = state.cutter.beams;
    beams.bearing += beams.rate * static_cast<float>(getMSTimeDiff(state.cutter.readMs, now)) / 1000.0f;
    return beams;
}

uint32 NextVolleyMs(HalionState const& state)
{
    return state.cutter.shotMs ? state.cutter.dueMs : state.twilight.firstVictimMs + FIRST_VOLLEY_MS;
}

RsHalionPlan::Volley VolleyOf(HalionState const& state, uint32 now)
{
    HalionCutter const& cutter = state.cutter;
    if (cutter.firing)
    {
        float const since = static_cast<float>(getMSTimeDiff(cutter.shotMs, now)) / 1000.0f;
        return {-since, std::max(VOLLEY_LASTS - since, 0.1f)};
    }

    HalionDragon const& dragon = state.twilight;
    bool const watched = dragon.active && dragon.firstVictimMs && cutter.known &&
                         getMSTimeDiff(dragon.victimSeenMs, now) <= VICTIM_GONE_MS;
    if (!watched)
        return {NO_VOLLEY, NO_VOLLEY + VOLLEY_LASTS};

    float const startsIn = std::max(static_cast<float>(static_cast<int32>(NextVolleyMs(state) - now)) / 1000.0f, 0.0f);
    return {startsIn, startsIn + VOLLEY_LASTS};
}

void NoteDerived(Player* bot, char const* key, std::string const& value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
}
}
