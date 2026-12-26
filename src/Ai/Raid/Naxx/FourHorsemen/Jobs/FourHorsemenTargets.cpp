/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenTargets.h"
#include "AiObjectContext.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "FourHorsemenBaiters.h"
#include "FourHorsemenTanks.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidSplash.h"

namespace NaxxFourHorsemen
{
namespace
{
Unit* PickTarget(Player* bot)
{
    if (Creature* own = OwnBoss(bot))
        return own;

    if (Creature* bait = BaitOf(bot))
        return bait;

    Unit* skull = GetRaidHumanSkull(AiOf(bot), &IsFightUnit);
    if (skull)
        return skull;

    FightView const& view = ViewOf(bot);
    for (Creature* boss : {view.thane, view.baron, view.lady})
        if (boss)
            return boss;

    return view.sir;
}
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

Unit* HorsemenTarget(Player* bot)
{
    if (!PicksTarget(bot))
        return nullptr;

    Unit* target = Once(ViewOf(bot).pick, [bot] { return PickTarget(bot); });
    NoteDerivedUnit(bot, "horsemen.target", "", target);
    return target;
}

Unit* RedirectDump(Player* bot)
{
    Unit* target = HorsemenTarget(bot);
    FightView const& view = ViewOf(bot);
    return target && (target == view.thane || target == view.baron) ? target : nullptr;
}

Player* RedirectTank(Player* bot)
{
    Unit* dump = RedirectDump(bot);
    if (!dump)
        return nullptr;

    HorsemenState const& state = HorsemenStateOf(bot);
    ObjectGuid const tank = dump == ViewOf(bot).thane ? state.thaneTank.Get() : state.baronTank.Get();
    return ObjectAccessor::GetPlayer(*bot, tank);
}

bool RedirectDue(Player* bot)
{
    bool const redirects = bot->getClass() == CLASS_HUNTER || bot->getClass() == CLASS_ROGUE;
    return redirects && RedirectTank(bot);
}

bool VetoEarlyBurst(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    return Fighting(bot) && !HorsemenStateOf(bot).tanksHold && EncounterHelpers::IsDpsCooldownAction(bot, action);
}

bool ReleaseThreat(Player* bot, Action* /*action*/, RaidSplashCache& /*splash*/)
{
    if (Fighting(bot))
        AiOf(bot)->GetAiObjectContext()->GetValue<bool>("neglect threat")->Set(true);

    return false;
}
}
