/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FaerlinaTargets.h"

#include "Action.h"
#include "Creature.h"
#include "FaerlinaEmbrace.h"
#include "GenericSpellActions.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidSplash.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

#include <algorithm>

namespace NaxxFaerlina
{
namespace
{
constexpr float HEALTH_MARGIN_PCT = 10.0f;
constexpr float SPLASH_MARGIN = 2.0f;
constexpr float UNKNOWN_SPLASH = 10.0f;
constexpr float CHAIN_SPLASH = 10.0f;

Unit* HealthiestWorshipper(Player* bot)
{
    auto const& all = ViewOf(bot).worshippers;
    Creature* best = Lowest(all, [](Creature*) { return true; },
                            [](Creature* worshipper) { return -worshipper->GetHealthPct(); });
    Unit* current = CurrentTargetOf(bot);
    bool const keeps = std::find(all.begin(), all.end(), current) != all.end() &&
                       best->GetHealthPct() <= current->GetHealthPct() + HEALTH_MARGIN_PCT;
    return keeps ? current : best;
}

Unit* TankTarget(Player* bot)
{
    FightView const& view = ViewOf(bot);
    if (Unit* loose = LooseAdd(bot))
        return loose;

    if (IsWorshipperTank(bot))
        return HealthiestWorshipper(bot);

    return IsFollowerTank(bot) ? view.followers.front() : view.boss;
}

Unit* DealerTarget(Player* bot)
{
    FightView const& view = ViewOf(bot);
    auto const inReach = [bot](Unit* unit) { return !PlayerbotAI::IsRanged(bot) || InSpellRange(bot, unit); };
    if (Creature* sacrifice = SacrificeOf(bot); sacrifice && inReach(sacrifice))
        return sacrifice;

    auto const follower = std::find_if(view.followers.begin(), view.followers.end(), inReach);
    return follower == view.followers.end() ? view.boss : *follower;
}

Unit* PickTarget(Player* bot)
{
    if (PlayerbotAI::IsTank(bot))
        return TankTarget(bot);

    Unit* skull = GetRaidHumanSkull(AiOf(bot), &IsFightUnit);
    return skull ? skull : DealerTarget(bot);
}

float SplashYards(Player* bot, SpellInfo const* spell)
{
    float yards = 0.0f;
    for (SpellEffectInfo const& effect : spell->Effects)
    {
        yards = std::max(yards, effect.CalcRadius(bot));
        if (effect.ChainTarget > 1)
            yards = std::max(yards, CHAIN_SPLASH);
    }
    return yards > 0.0f ? yards : UNKNOWN_SPLASH;
}
}

Unit* FaerlinaTarget(Player* bot)
{
    if (!PicksTarget(bot))
        return nullptr;

    Unit* target = Once(ViewOf(bot).pick, [bot] { return PickTarget(bot); });
    NoteDerivedUnit(bot, "faerlina.target", "", target);
    return target;
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

Unit* LooseAdd(Player* bot)
{
    FightView const& view = ViewOf(bot);
    bool const takesFollowers = IsFollowerTank(bot) || (IsBossTank(bot) && !TankAt(view.tanks, 2) &&
                                                        HeldBy(view.boss) == bot);
    if (!IsWorshipperTank(bot) && !takesFollowers)
        return nullptr;

    auto const& adds = IsWorshipperTank(bot) ? view.worshippers : view.followers;
    return NearestOrCurrent(bot, adds,
                            [bot](Creature* add)
                            {
                                Player* holder = HeldBy(add);
                                return holder != bot && !(holder && PlayerbotAI::IsTank(holder) &&
                                                          !IsBossTank(holder));
                            });
}

Unit* RedirectDump(Player* bot)
{
    Unit* target = FaerlinaTarget(bot);
    return IsWorshipper(target) ? nullptr : target;
}

Player* RedirectTank(Player* bot)
{
    Unit* dump = RedirectDump(bot);
    Player* holder = dump ? HeldBy(dump) : nullptr;
    if (!dump || (holder && PlayerbotAI::IsTank(holder)))
        return holder;

    std::vector<Player*> const& tanks = ViewOf(bot).tanks;
    return TankAt(tanks, dump != ViewOf(bot).boss && tanks.size() > 2 ? 2 : 0);
}

bool RedirectDue(Player* bot)
{
    bool const redirects = bot->getClass() == CLASS_HUNTER || bot->getClass() == CLASS_ROGUE;
    return redirects && Fighting(bot) && RedirectTank(bot);
}

bool VetoWorshipperSplash(Player* bot, Action* action, RaidSplashCache& splash)
{
    auto const& worshippers = ViewOf(bot).worshippers;
    if (worshippers.empty() || (IsWorshipperTank(bot) && LooseAdd(bot)) || !IsRaidAreaDamage(AiOf(bot), action, splash))
        return false;

    RaidSplashCache::Facts& facts = splash.Of(action);
    uint32 const spellId = facts.cast ? facts.spellId.Get(AiOf(bot), facts.cast) : 0;
    SpellInfo const* spell = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (facts.heal || (spell && spell->IsPositive() && !facts.summon))
        return false;

    Unit* target = spell && spell->GetMaxRange(false, bot) > 0.0f && !facts.summon ? CurrentTargetOf(bot) : nullptr;
    Point const centre = At(target ? target : bot);
    float const yards = (spell && !facts.summon ? SplashYards(bot, spell) : UNKNOWN_SPLASH) + SPLASH_MARGIN;
    return std::any_of(worshippers.begin(), worshippers.end(),
                       [=](Creature* worshipper) { return Distance(centre, At(worshipper)) <= yards; });
}

bool VetoWorshipperDot(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    Unit* target = Fighting(bot) ? action->GetTarget() : nullptr;
    return IsWorshipper(target) && target != SacrificeOf(bot);
}
}
