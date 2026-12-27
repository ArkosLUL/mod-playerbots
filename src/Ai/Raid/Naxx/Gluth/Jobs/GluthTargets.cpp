/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GluthTargets.h"
#include "Creature.h"
#include "GluthKiter.h"
#include "GluthState.h"
#include "GluthTanks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include <algorithm>
#include <map>

namespace NaxxGluth
{
namespace
{
constexpr std::size_t DEALERS_PER_ZOMBIE = 3;
constexpr float CROWD_YARDS = 8.0f;
constexpr std::size_t CROWD = 3;

Creature* MarkOf(GluthEncounterState const& state, Player* bot, Player* dealer)
{
    auto const mark = state.marks.find(dealer->GetGUID());
    if (mark == state.marks.end())
        return nullptr;

    std::vector<Creature*> const& low = ViewOf(bot).low;
    auto const zombie = std::find_if(low.begin(), low.end(),
                                     [mark](Creature* creature) { return creature->GetGUID() == mark->second; });
    return zombie == low.end() ? nullptr : *zombie;
}

bool Reaches(Player* dealer, Creature* zombie) { return !StandsOff(dealer) || InSpellRange(dealer, zombie); }

Unit* PickTarget(Player* bot)
{
    bool const waits = AwaitsLead(GluthStateOf(bot).lead, bot);
    Unit* skull = PlayerbotAI::IsTank(bot) ? nullptr : GetRaidHumanSkull(AiOf(bot), &IsFightUnit);
    if (skull && !(waits && skull == ViewOf(bot).boss))
        return skull;
    if (IsKiter(bot))
        return KiterTarget(bot);

    if (waits)
        return nullptr;

    Creature* mark = MarkOf(GluthStateOf(bot), bot, bot);
    return mark ? mark : ViewOf(bot).boss;
}
}

Unit* GluthTarget(Player* bot)
{
    if (!PicksTarget(bot))
        return nullptr;

    Unit* target = Once(ViewOf(bot).pick, [bot] { return PickTarget(bot); });
    NoteDerivedUnit(bot, "gluth.target", "", target);
    return target;
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

bool VetoThreat(Player* bot, Action* action, RaidSplashCache& splash)
{
    if (!Fighting(bot))
        return false;

    TankLead const& lead = GluthStateOf(bot).lead;
    Creature* boss = ViewOf(bot).boss;
    return BreaksLead(lead, bot, action, splash, boss) || HealsEarly(lead, bot, action, splash, boss);
}

bool SparesZombies(Player* bot) { return Fighting(bot) && !IsKiter(bot); }

Unit* CrowdedZombie(Player* bot)
{
    Creature* mark = Fighting(bot) && StandsOff(bot) ? MarkOf(GluthStateOf(bot), bot, bot) : nullptr;
    if (!mark)
        return nullptr;

    std::vector<Creature*> const& low = ViewOf(bot).low;
    std::size_t const crowd = std::count_if(low.begin(), low.end(), [mark](Creature* zombie)
                                            { return Distance(At(zombie), At(mark)) <= CROWD_YARDS; });
    return crowd >= CROWD ? mark : nullptr;
}

bool CastOnCrowd(Player* bot)
{
    Unit* zombie = CrowdedZombie(bot);
    if (!zombie)
        return false;

    for (char const* spell : {"starfall", "blizzard", "volley", "rain of fire"})
        if (AiOf(bot)->CanCastSpell(spell, zombie))
            return AiOf(bot)->CastSpell(spell, zombie);

    return false;
}

void UpdateMarks(GluthEncounterState& state, Player* bot)
{
    std::vector<Creature*> low = ViewOf(bot).low;
    if (low.empty())
    {
        state.marks.clear();
        return;
    }

    std::map<Creature*, std::size_t> dealersOn;
    std::vector<Player*> unmarked;
    for (Player* dealer : LivingRaiders(bot))
    {
        if (!IsDutyBot(dealer) || !IsRaidDpsBot(dealer) || IsBossTank(dealer) || IsKiter(dealer))
            continue;

        if (Creature* mark = MarkOf(state, bot, dealer))
            ++dealersOn[mark];
        else
            unmarked.push_back(dealer);
    }

    Point const boss = At(ViewOf(bot).boss);
    std::sort(low.begin(), low.end(), [boss](Creature* lhs, Creature* rhs)
              { return Distance(At(lhs), boss) < Distance(At(rhs), boss); });
    for (std::size_t round = 0; round < DEALERS_PER_ZOMBIE; ++round)
        for (Creature* zombie : low)
        {
            Player* dealer = dealersOn[zombie] > round
                                 ? nullptr
                                 : NearestTo(zombie, unmarked, [zombie](Player* free) { return Reaches(free, zombie); });
            if (!dealer)
                continue;

            state.marks[dealer->GetGUID()] = zombie->GetGUID();
            ++dealersOn[zombie];
            std::erase(unmarked, dealer);
        }
}
}
