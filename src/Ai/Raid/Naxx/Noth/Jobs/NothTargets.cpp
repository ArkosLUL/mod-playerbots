/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NothTargets.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "NothBlink.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidSplash.h"
#include "Timer.h"
#include <utility>

namespace NaxxNoth
{
namespace
{
constexpr uint32 KEEP_FROM_MS = 95000;
constexpr float DIES_FIRST_PCT = 10.0f;

template <class Pick>
Creature* FirstOfKind(FightView const& view, Pick const& pick)
{
    for (std::vector<Creature*> const& adds : view.adds)
        if (Creature* add = pick(adds))
            return add;

    return nullptr;
}

Creature* NearestAdd(Player* bot, bool looseOnly)
{
    return FirstOfKind(ViewOf(bot),
                       [=](std::vector<Creature*> const& adds)
                       {
                           return NearestOrCurrent(bot, adds,
                                                   [=](Creature* add) { return !looseOnly || !HeldByTank(add); });
                       });
}

Creature* LowestAdd(FightView const& view, bool tankedOnly)
{
    return FirstOfKind(view,
                       [=](std::vector<Creature*> const& adds)
                       {
                           auto const wanted = [=](Creature* add) { return !tankedOnly || HeldByTank(add); };
                           auto const tankedFirst = [](Creature* add)
                           { return std::make_pair(!HeldByTank(add), add->GetGUID()); };
                           return Lowest(adds, wanted, tankedFirst);
                       });
}

Creature* SharedAdd(FightView const& view)
{
    Creature* tanked = view.balcony ? LowestAdd(view, true) : nullptr;
    return tanked ? tanked : LowestAdd(view, false);
}

Unit* TankPick(Player* bot)
{
    FightView const& view = ViewOf(bot);
    Creature* boss = view.balcony ? nullptr : view.boss;
    bool const bossTank = BossTank(bot) == bot;
    if (!OwnsAdds(bot) || (bossTank && NothStateOf(bot).blinkHold.Get()))
        return boss ? boss : SharedAdd(view);

    if (Creature* loose = NearestAdd(bot, true))
        return loose;
    if (boss && bossTank)
        return boss;

    Creature* nearest = NearestAdd(bot, false);
    return nearest ? nearest : boss;
}

Unit* PickTarget(Player* bot)
{
    if (PlayerbotAI::IsTank(bot))
        return TankPick(bot);

    FightView const& view = ViewOf(bot);
    bool const bossOpen = !view.balcony && !HoldsFire(bot);
    Unit* skull = GetRaidHumanSkull(AiOf(bot), &IsFightUnit);
    if (skull && (skull != view.boss || bossOpen))
        return skull;
    if (bossOpen && !StandsOff(bot))
        return view.boss;

    Creature* add = SharedAdd(view);
    return add || !bossOpen ? add : view.boss;
}
}

Unit* NothTarget(Player* bot)
{
    if (!PicksTarget(bot))
        return nullptr;

    Unit* target = Once(ViewOf(bot).pick, [bot] { return PickTarget(bot); });
    NoteDerivedUnit(bot, "noth.target", "", target);
    return target;
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

bool LeavesTaunts(Player* bot)
{
    return Fighting(bot) && bot != BossTank(bot) && NothTarget(bot) == ViewOf(bot).boss && HeldByTank(ViewOf(bot).boss);
}

bool VetoBurst(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    return Fighting(bot) && NothStateOf(bot).burstHeld.Get() && EncounterHelpers::IsDpsCooldownAction(bot, action);
}

void UpdateBurst(NothEncounterState& state, FightView const& view, uint32 now)
{
    bool const leavesSoon =
        getMSTimeDiff(state.phaseMs, now) >= KEEP_FROM_MS && view.boss->GetHealthPct() > DIES_FIRST_PCT;
    state.burstHeld = view.balcony || leavesSoon;
}
}
