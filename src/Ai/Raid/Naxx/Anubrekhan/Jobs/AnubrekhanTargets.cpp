/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubrekhanTargets.h"

#include "AnubrekhanState.h"
#include "AnubrekhanSwarm.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "Timer.h"

#include <algorithm>

namespace NaxxAnubrekhan
{
namespace
{
constexpr uint32 PULL_REDIRECT_MS = 10000;
constexpr float NOVA_REACH = 9.0f;
constexpr std::ptrdiff_t NOVA_SCARABS = 3;

bool ReachesUnswarmed(Player* bot, Unit* unit)
{
    return PlayerbotAI::IsRanged(bot) ? InSpellRange(bot, unit) : !InSwarmReach(bot, unit);
}

int ScarabRank(Creature* scarab)
{
    Player* victim = HeldBy(scarab);
    return !victim || PlayerbotAI::IsTank(victim) ? 2 : PlayerbotAI::IsHeal(victim) ? 0 : 1;
}

Unit* ScarabFor(Player* bot)
{
    std::vector<Creature*> scarabs = ViewOf(bot).scarabs;
    std::erase_if(scarabs, [bot](Creature* scarab) { return !ReachesUnswarmed(bot, scarab); });
    if (scarabs.empty())
        return nullptr;

    int best = ScarabRank(scarabs.front());
    for (Creature* scarab : scarabs)
        best = std::min(best, ScarabRank(scarab));

    return NearestOrCurrent(bot, scarabs, [best](Creature* scarab) { return ScarabRank(scarab) == best; });
}

Unit* TankTarget(Player* bot)
{
    FightView const& view = ViewOf(bot);
    if (IsBossTank(bot))
        return view.boss;

    if (Unit* loose = LooseGuard(bot))
        return loose;

    if (!view.guards.empty())
        return view.guards.front();

    return SwarmLive(bot) ? nullptr : view.boss;
}

Unit* DealerTarget(Player* bot)
{
    FightView const& view = ViewOf(bot);
    for (Creature* guard : view.guards)
        if (ReachesUnswarmed(bot, guard))
            return guard;

    if (Unit* scarab = ScarabFor(bot))
        return scarab;

    return ReachesUnswarmed(bot, view.boss) || PlayerbotAI::IsRanged(bot) ? view.boss : nullptr;
}

Unit* PickTarget(Player* bot)
{
    if (PlayerbotAI::IsTank(bot))
        return TankTarget(bot);

    Unit* skull = GetRaidHumanSkull(AiOf(bot), &IsFightUnit);
    return skull ? skull : DealerTarget(bot);
}
}

Unit* RekhanTarget(Player* bot)
{
    if (!PicksTarget(bot))
        return nullptr;

    Unit* target = Once(ViewOf(bot).pick, [bot] { return PickTarget(bot); });
    NoteDerivedUnit(bot, "rekhan.target", "", target);
    return target;
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

Unit* LooseGuard(Player* bot)
{
    FightView const& view = ViewOf(bot);
    auto const loose = [&](Creature* guard)
    {
        Player* holder = HeldBy(guard);
        bool const kept = holder && holder != TankAt(view.tanks, 0) && PlayerbotAI::IsTank(holder);
        return !kept && !InSwarmReach(bot, guard);
    };
    auto const newest = std::find_if(view.guards.rbegin(), view.guards.rend(), loose);
    return newest == view.guards.rend() ? nullptr : *newest;
}

Unit* RedirectDump(Player* bot)
{
    uint32 const startMs = AnubrekhanStateOf(bot).fightStartMs;
    if (startMs && getMSTimeDiff(startMs, getMSTime()) < PULL_REDIRECT_MS)
        return ViewOf(bot).boss;

    Unit* target = RekhanTarget(bot);
    return target && (IsGuard(target) || target == ViewOf(bot).boss) ? target : nullptr;
}

Player* RedirectTank(Player* bot)
{
    Unit* dump = RedirectDump(bot);
    Player* holder = dump ? HeldBy(dump) : nullptr;
    if (!dump || (holder && PlayerbotAI::IsTank(holder)))
        return holder;

    std::vector<Player*> const& tanks = ViewOf(bot).tanks;
    return TankAt(tanks, IsGuard(dump) && tanks.size() > 1 ? 1 : 0);
}

bool RedirectDue(Player* bot)
{
    bool const redirects = bot->getClass() == CLASS_HUNTER || bot->getClass() == CLASS_ROGUE;
    return redirects && Fighting(bot) && RedirectTank(bot);
}

Unit* ScarabToNova(Player* bot)
{
    if (bot->getClass() != CLASS_MAGE || !Fighting(bot))
        return nullptr;

    std::vector<Creature*> const& scarabs = ViewOf(bot).scarabs;
    auto const loose = [bot](Creature* scarab)
    { return bot->GetExactDist2d(scarab) <= NOVA_REACH && !scarab->HasUnitState(UNIT_STATE_ROOT); };
    return std::count_if(scarabs.begin(), scarabs.end(), loose) >= NOVA_SCARABS ? NearestTo(bot, scarabs, loose)
                                                                                  : nullptr;
}
}
