/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThaddiusTargets.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "ThaddiusSplit.h"

namespace NaxxThaddius
{
namespace
{
constexpr float REDIRECT_FROM_PCT = 95.0f;

Unit* PickTarget(Player* bot)
{
    if (HeldAdd(bot) || AwaitsAddTank(bot))
        return nullptr;

    Unit* skull = PlayerbotAI::IsTank(bot) ? nullptr : GetRaidHumanSkull(AiOf(bot), &IsFightUnit);
    if (skull)
        return skull;

    FightView const& view = ViewOf(bot);
    return view.phase == Phase::Adds       ? AddOf(bot, SideOf(bot))
           : view.phase == Phase::Thaddius ? view.boss
                                           : nullptr;
}
}

Unit* ThaddiusTarget(Player* bot)
{
    if (!PicksTarget(bot))
        return nullptr;

    Unit* target = Once(ViewOf(bot).pick, [bot] { return PickTarget(bot); });
    NoteDerivedUnit(bot, "thaddius.target", "", target);
    return target;
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

bool LeavesTaunts(Player* bot) { return Fighting(bot) && (!InPhase(bot, Phase::Thaddius) || BossTank(bot) != bot); }

Unit* RedirectDump(Player* bot) { return InPhase(bot, Phase::Adds) ? AddOf(bot, SideOf(bot)) : nullptr; }

Player* RedirectTank(Player* bot)
{
    return InPhase(bot, Phase::Adds) ? AddTank(bot, SideOf(bot)) : BossTank(bot);
}

bool RedirectDue(Player* bot)
{
    bool const redirects = bot->getClass() == CLASS_HUNTER || bot->getClass() == CLASS_ROGUE;
    Unit* target = redirects ? ThaddiusTarget(bot) : nullptr;
    return target && target->GetHealthPct() > REDIRECT_FROM_PCT && RedirectTank(bot);
}
}
