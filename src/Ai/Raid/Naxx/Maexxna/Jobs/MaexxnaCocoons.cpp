/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MaexxnaCocoons.h"

#include "Creature.h"
#include "MaexxnaState.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "TemporarySummon.h"

#include <algorithm>
#include <tuple>
#include <unordered_map>

namespace NaxxMaexxna
{
namespace
{
constexpr std::size_t CREW_10 = 2;
constexpr std::size_t CREW_25 = 3;

struct CrewSpot
{
    Point at;
    float z;
};

constexpr CrewSpot CREW_SPOTS[] = {
    {{3506.4f, -3851.6f}, 299.0f}, {{3514.5f, -3853.2f}, 298.2f}, {{3522.6f, -3858.3f}, 297.0f},
    {{3529.0f, -3864.2f}, 295.9f}, {{3531.4f, -3869.7f}, 295.4f}, {{3535.8f, -3874.7f}, 295.1f},
    {{3540.7f, -3882.3f}, 295.0f}, {{3509.8f, -3857.7f}, 297.4f}, {{3516.4f, -3859.9f}, 296.6f},
    {{3522.3f, -3865.3f}, 295.8f}, {{3525.8f, -3870.4f}, 295.2f}, {{3526.2f, -3874.4f}, 294.9f},
    {{3529.0f, -3876.6f}, 294.8f}, {{3533.8f, -3881.0f}, 294.9f}, {{3519.5f, -3887.0f}, 294.5f},
    {{3517.0f, -3897.0f}, 294.6f}};
constexpr float CREW_TOLERANCE = 1.0f;

Creature* CocoonOf(Player* bot, ObjectGuid victim)
{
    for (Creature* cocoon : ViewOf(bot).cocoons)
        if (TempSummon const* summon = cocoon->ToTempSummon(); summon && summon->GetSummonerGUID() == victim)
            return cocoon;

    return nullptr;
}

Player* CrewVictim(Player* bot)
{
    auto const& crew = MaexxnaStateOf(bot).crew;
    auto const place = Fighting(bot) ? crew.find(bot->GetGUID()) : crew.end();
    return place == crew.end() ? nullptr : ObjectAccessor::GetPlayer(*bot, place->second);
}

bool CanShoot(Player* member)
{
    return member->IsAlive() && IsDutyBot(member) && StandsOff(member) && !PlayerbotAI::IsHeal(member) &&
           !Wrapped(member);
}

std::size_t CrewSize(Player* bot, Player* victim, std::vector<Player*> const& raid)
{
    std::size_t const wanted = bot->GetMap()->GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL ? CREW_10 : CREW_25;
    Creature* cocoon = CocoonOf(bot, victim->GetGUID());
    std::size_t const players =
        std::count_if(raid.begin(), raid.end(), [cocoon](Player* member)
                      { return cocoon && !IsDutyBot(member) && member->GetTarget() == cocoon->GetGUID(); });
    return wanted > players ? wanted - players : 0;
}

bool ReachesFrom(Player* bot, Unit* target, CrewSpot const& stand)
{
    float const reach = AiOf(bot)->GetRange("spell") + bot->GetCombatReach() + target->GetCombatReach();
    return target->GetExactDist(stand.at.x, stand.at.y, stand.z) <= reach - CREW_TOLERANCE &&
           target->IsWithinLOS(stand.at.x, stand.at.y, stand.z);
}
}

bool IsCrew(Player* bot) { return CrewVictim(bot); }

Creature* CrewCocoon(Player* bot)
{
    Player* victim = CrewVictim(bot);
    return victim ? CocoonOf(bot, victim->GetGUID()) : nullptr;
}

std::optional<Stand> CrewStand(Player* bot)
{
    Player* victim = CrewVictim(bot);
    if (!victim)
        return std::nullopt;

    Creature* cocoon = CrewCocoon(bot);
    Unit* target = cocoon ? static_cast<Unit*>(cocoon) : victim;
    if (InSpellRange(bot, target) && bot->IsWithinLOSInMap(target))
        return std::nullopt;

    CrewSpot const* best = nullptr;
    auto const price = [=](CrewSpot const& stand)
    {
        bool const reaches = ReachesFrom(bot, target, stand);
        return std::make_tuple(!reaches, Distance(At(reaches ? bot : target), stand.at));
    };
    for (CrewSpot const& stand : CREW_SPOTS)
        if (!best || price(stand) < price(*best))
            best = &stand;

    return Stand{best->at, CREW_TOLERANCE, true, best->z};
}

void UpdateCrews(MaexxnaEncounterState& state, Player* bot)
{
    std::vector<Player*> const raid = LivingRaiders(bot);
    std::vector<Player*> victims = raid;
    std::erase_if(victims, [](Player* member) { return !Wrapped(member); });
    std::sort(victims.begin(), victims.end(),
              [](Player* lhs, Player* rhs)
              {
                  return std::make_tuple(!PlayerbotAI::IsHeal(lhs), lhs->GetGUID()) <
                         std::make_tuple(!PlayerbotAI::IsHeal(rhs), rhs->GetGUID());
              });

    std::unordered_map<ObjectGuid, std::size_t> open;
    for (Player* victim : victims)
        open[victim->GetGUID()] = CrewSize(bot, victim, raid);

    for (Player* member : Raiders(bot))
    {
        auto const held = state.crew.find(member->GetGUID());
        if (held == state.crew.end())
            continue;

        auto const places = open.find(held->second);
        if (CanShoot(member) && places != open.end() && places->second)
            --places->second;
        else
            state.crew.erase(member->GetGUID());
    }

    for (Player* victim : victims)
        for (std::size_t& places = open[victim->GetGUID()]; places; --places)
        {
            Player* shooter = Lowest(
                raid, [&](Player* member) { return CanShoot(member) && !state.crew.count(member->GetGUID()); },
                [=](Player* member)
                { return std::make_tuple(member->getClass() != CLASS_HUNTER, Distance(At(member), At(victim))); });
            if (!shooter)
                return;

            state.crew[shooter->GetGUID()] = victim->GetGUID();
        }
}
}
