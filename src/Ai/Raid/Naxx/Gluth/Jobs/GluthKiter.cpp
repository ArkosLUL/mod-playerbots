/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GluthKiter.h"
#include "AiObjectContext.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "GluthState.h"
#include "NaxxTanks.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <algorithm>
#include <array>
#include <string>

namespace NaxxGluth
{
namespace
{
constexpr std::size_t BOSS_TANKS = 2;
constexpr std::size_t CIRCLE_PLACES = 12;

struct CirclePlace
{
    Point at;
    float z;
};

using Circle = std::array<CirclePlace, CIRCLE_PLACES>;

constexpr Circle CIRCLE_10 = {{{{3301.00f, -3155.00f}, 296.719f},
                               {{3298.72f, -3146.50f}, 296.711f},
                               {{3292.50f, -3140.28f}, 296.707f},
                               {{3284.00f, -3138.00f}, 297.048f},
                               {{3275.50f, -3140.28f}, 297.654f},
                               {{3269.28f, -3146.50f}, 297.781f},
                               {{3267.00f, -3155.00f}, 297.800f},
                               {{3269.28f, -3163.50f}, 297.422f},
                               {{3275.50f, -3169.72f}, 297.422f},
                               {{3284.00f, -3172.00f}, 297.800f},
                               {{3292.50f, -3169.72f}, 297.770f},
                               {{3298.72f, -3163.50f}, 297.645f}}};
constexpr Circle CIRCLE_25 = {{{{3294.00f, -3157.00f}, 297.609f},
                               {{3292.39f, -3151.00f}, 297.566f},
                               {{3288.00f, -3146.61f}, 297.563f},
                               {{3282.00f, -3145.00f}, 297.601f},
                               {{3276.00f, -3146.61f}, 297.672f},
                               {{3271.61f, -3151.00f}, 297.760f},
                               {{3270.00f, -3157.00f}, 297.584f},
                               {{3271.61f, -3163.00f}, 297.422f},
                               {{3276.00f, -3167.39f}, 297.422f},
                               {{3282.00f, -3169.00f}, 297.584f},
                               {{3288.00f, -3167.39f}, 297.756f},
                               {{3292.39f, -3163.00f}, 297.678f}}};
constexpr std::size_t PLACE_TOWARDS_HIM = 2;
constexpr float ON_CIRCLE_YARDS = 4.0f;
constexpr float NEXT_PLACE_TOLERANCE = 1.0f;
constexpr float CHASED_YARDS_10 = 14.0f;
constexpr float CHASED_YARDS_25 = 8.0f;
constexpr float CATCH_YARDS = 30.0f;

struct Catch
{
    Unit* zombie = nullptr;
    uint32 spellId = 0;
};

std::vector<std::string> const FORCED_CATCHES = {"death grip", "distracting shot"};
std::vector<std::string> const TANK_CATCHES = {"avenger's shield", "faerie fire (feral)", "heroic throw", "icy touch"};
std::vector<std::string> const SHOT_CATCHES = {"concussive shot", "arcane shot", "fire blast",
                                               "ice lance",       "frost shock", "earth shock",
                                               "moonfire",        "corruption",  "shadow word: pain"};

int SlowRank(Player* member)
{
    switch (member->getClass())
    {
        case CLASS_HUNTER:
            return 0;
        case CLASS_MAGE:
            return 1;
        case CLASS_SHAMAN:
            return 2;
        case CLASS_WARLOCK:
            return 3;
        default:
            return 4;
    }
}

std::vector<Player*> Kiters(Player* bot)
{
    std::vector<Player*> kiters;
    for (ObjectGuid const guid : GluthStateOf(bot).kiters)
        if (Player* kiter = ObjectAccessor::GetPlayer(*bot, guid); kiter && kiter->IsAlive())
            kiters.push_back(kiter);

    return kiters;
}

Player* HumanKiter(Player* bot)
{
    std::vector<Creature*> const& healthy = ViewOf(bot).healthy;
    std::vector<Player*> const raid = LivingRaiders(bot);
    auto const holds = [&healthy](Player* member)
    {
        std::size_t const held = std::count_if(healthy.begin(), healthy.end(),
                                               [member](Creature* zombie) { return zombie->GetVictim() == member; });
        return !IsDutyBot(member) && held > 1 && 2 * held >= healthy.size();
    };
    auto const kiter = std::find_if(raid.begin(), raid.end(), holds);
    return kiter == raid.end() ? nullptr : *kiter;
}

Player* DealerKiter(GluthEncounterState const& state, Player* bot)
{
    auto const kites = [](Player* member)
    { return IsDutyBot(member) && PlayerbotAI::IsRangedDps(member) && !PlayerbotAI::IsTank(member); };
    std::vector<Player*> const raid = LivingRaiders(bot);
    Player* current = Lowest(raid, [&](Player* member) { return kites(member) && member->GetGUID() == state.kiter.Get(); },
                             &SlowRank);
    return current ? current : Lowest(raid, kites, &SlowRank);
}

std::vector<Player*> PickKiters(GluthEncounterState const& state, Player* bot)
{
    if (Player* human = HumanKiter(bot))
        return {human};

    std::vector<Player*> tanks = TanksOf(bot, ViewOf(bot).boss);
    tanks.erase(tanks.begin(), tanks.begin() + std::min(tanks.size(), BOSS_TANKS));
    std::erase_if(tanks, [](Player* tank) { return !IsDutyBot(tank); });
    if (tanks.empty() && !TenPlayers(bot))
        if (Player* dealer = DealerKiter(state, bot))
            tanks.push_back(dealer);

    return tanks;
}

std::vector<Creature*> LooseZombies(Player* bot)
{
    std::vector<Player*> const kiters = Kiters(bot);
    std::vector<Creature*> loose = ViewOf(bot).healthy;
    std::erase_if(loose, [&kiters](Creature* zombie)
                  { return std::find(kiters.begin(), kiters.end(), zombie->GetVictim()) != kiters.end(); });
    Point const boss = At(ViewOf(bot).boss);
    std::sort(loose.begin(), loose.end(), [boss](Creature* lhs, Creature* rhs)
              { return Distance(At(lhs), boss) < Distance(At(rhs), boss); });
    return loose;
}

uint32 ReadyOf(Player* bot, Unit* zombie, std::vector<std::string> const& names)
{
    for (std::string const& name : names)
    {
        uint32 const spellId = AiOf(bot)->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
        if (spellId &&
            bot->IsWithinCombatRange(zombie, sSpellMgr->AssertSpellInfo(spellId)->GetMaxRange(false, bot)) &&
            AiOf(bot)->CanCastSpell(spellId, zombie))
            return spellId;
    }
    return 0;
}

std::vector<Creature*> LooseInReach(Player* bot)
{
    std::vector<Creature*> loose = LooseZombies(bot);
    std::erase_if(loose, [bot](Creature* zombie)
                  { return !bot->IsWithinCombatRange(zombie, CATCH_YARDS) || !bot->IsWithinLOSInMap(zombie); });
    if (loose.empty())
        return loose;

    std::vector<ObjectGuid> const& kiters = GluthStateOf(bot).kiters;
    std::size_t const own = std::find(kiters.begin(), kiters.end(), bot->GetGUID()) - kiters.begin();
    std::rotate(loose.begin(), loose.begin() + own % loose.size(), loose.end());
    return loose;
}

template <class SpellFor>
Catch FirstCatch(std::vector<Creature*> const& loose, SpellFor const& spellFor)
{
    for (Creature* zombie : loose)
        if (uint32 const spellId = spellFor(zombie))
            return {zombie, spellId};

    return {};
}

Catch NextCatch(Player* bot)
{
    if (!Fighting(bot) || !IsKiter(bot))
        return {};

    std::vector<Creature*> const loose = LooseInReach(bot);
    Creature* boss = ViewOf(bot).boss;
    auto const forced = [bot](Creature* zombie)
    {
        uint32 const taunt = ReadyTaunt(bot, zombie);
        return taunt ? taunt : ReadyOf(bot, zombie, FORCED_CATCHES);
    };
    auto const thrown = [bot](Creature* zombie) { return ReadyOf(bot, zombie, TANK_CATCHES); };
    auto const shot = [bot, boss](Creature* zombie)
    { return zombie->GetVictim() == boss ? ReadyOf(bot, zombie, SHOT_CATCHES) : 0; };

    Catch next = FirstCatch(loose, forced);
    next = next.zombie ? next : FirstCatch(loose, thrown);
    return next.zombie ? next : FirstCatch(loose, shot);
}

Circle const& CircleOf(Player* bot) { return TenPlayers(bot) ? CIRCLE_10 : CIRCLE_25; }

std::size_t NearestPlace(Player* bot)
{
    Circle const& circle = CircleOf(bot);
    Point const own = At(bot);
    auto const nearest = std::min_element(circle.begin(), circle.end(),
                                          [own](CirclePlace const& lhs, CirclePlace const& rhs)
                                          { return Distance(own, lhs.at) < Distance(own, rhs.at); });
    return nearest - circle.begin();
}

std::size_t StepTowardsHim(std::size_t place)
{
    std::size_t const ahead = (PLACE_TOWARDS_HIM + CIRCLE_PLACES - place) % CIRCLE_PLACES;
    std::size_t const step = ahead == 0 ? 0 : ahead <= CIRCLE_PLACES / 2 ? 1 : CIRCLE_PLACES - 1;
    return (place + step) % CIRCLE_PLACES;
}

bool Chased(Player* bot)
{
    float const yards = TenPlayers(bot) ? CHASED_YARDS_10 : CHASED_YARDS_25;
    std::vector<Creature*> const& healthy = ViewOf(bot).healthy;
    return std::any_of(healthy.begin(), healthy.end(), [bot, yards](Creature* zombie)
                       { return zombie->GetVictim() == bot && bot->IsWithinDist(zombie, yards, false); });
}

std::size_t NextPlace(Player* bot, std::size_t here)
{
    bool const chased = Chased(bot);
    bool const outrunsThem = TenPlayers(bot);
    if (!LooseZombies(bot).empty() && !(chased && outrunsThem))
        return StepTowardsHim(here);

    return chased ? (here + 1) % CIRCLE_PLACES : here;
}
}

bool HasKiter(Player* bot) { return !GluthStateOf(bot).kiters.empty(); }

bool IsKiter(Player* bot)
{
    std::vector<ObjectGuid> const& kiters = GluthStateOf(bot).kiters;
    return std::find(kiters.begin(), kiters.end(), bot->GetGUID()) != kiters.end();
}

std::optional<Stand> KitePlace(Player* bot)
{
    if (!Fighting(bot) || !IsKiter(bot))
        return std::nullopt;

    Circle const& circle = CircleOf(bot);
    std::size_t const here = NearestPlace(bot);
    bool const arrived = Distance(At(bot), circle[here].at) <= ON_CIRCLE_YARDS;
    CirclePlace const& place = circle[arrived ? NextPlace(bot, here) : here];
    return Stand{place.at, NEXT_PLACE_TOLERANCE, false, place.z};
}

bool TankFormDue(Player* bot)
{
    return Fighting(bot) && PlayerbotAI::IsTank(bot) && EncounterHelpers::TankFormSpell(AiOf(bot));
}

bool TakeTankForm(Player* bot)
{
    char const* form = EncounterHelpers::TankFormSpell(AiOf(bot));
    return form && AiOf(bot)->CastSpell(form, bot);
}

Unit* ZombieToCatch(Player* bot) { return NextCatch(bot).zombie; }

bool CatchZombie(Player* bot)
{
    Catch const next = NextCatch(bot);
    return next.zombie && AiOf(bot)->CastSpell(next.spellId, next.zombie);
}

Unit* KiterTarget(Player* bot)
{
    auto const inReach = [bot](Creature* zombie) { return bot->IsWithinCombatRange(zombie, CATCH_YARDS); };
    std::vector<Creature*> const loose = LooseZombies(bot);
    auto const nearestToHim = std::find_if(loose.begin(), loose.end(), inReach);
    if (nearestToHim != loose.end())
        return *nearestToHim;

    Unit* healthy = NearestOrCurrent(bot, ViewOf(bot).healthy, inReach);
    return healthy ? healthy : NearestOrCurrent(bot, ViewOf(bot).low, inReach);
}

void UpdateKiters(GluthEncounterState& state, Player* bot)
{
    std::vector<Player*> const kiters = PickKiters(state, bot);
    state.kiters.clear();
    for (Player* kiter : kiters)
        state.kiters.push_back(kiter->GetGUID());

    state.kiter = kiters.empty() ? ObjectGuid::Empty : kiters.front()->GetGUID();
}
}
