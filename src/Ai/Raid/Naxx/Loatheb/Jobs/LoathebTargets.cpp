/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LoathebTargets.h"
#include "Action.h"
#include "AiObjectContext.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "LoathebSpores.h"
#include "LoathebState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include <set>
#include <string>

namespace NaxxLoatheb
{
namespace
{
constexpr uint32 REDIRECT_MS = 10000;

constexpr uint32 FIRST_SPORE_MS = 15000;
constexpr uint32 SPORE_EVERY_MS = 35000;
constexpr uint32 SPORE_WALK_MS = 45000;
constexpr uint32 HEROISM_FEEDS_10 = 2;

uint32 BuffLateMs(uint32 spore) { return FIRST_SPORE_MS + spore * SPORE_EVERY_MS + SPORE_WALK_MS; }

bool HoldsBurst(Player* bot)
{
    SeatGroup const seat = SeatOf(bot, bot);
    return seat != SeatGroup::None && !LoathebStateOf(bot).buffed.count(bot->GetGUID()) &&
           FightMs(bot) < BuffLateMs(static_cast<uint32>(seat) - 1);
}

Unit* PickTarget(Player* bot)
{
    if (PlayerbotAI::IsTank(bot))
        return ViewOf(bot).boss;
    if (Unit* skull = GetRaidHumanSkull(AiOf(bot), &IsFightUnit))
        return skull;

    Creature* spore = OpenSporeOf(bot);
    return spore && (!StandsOff(bot) || InSpellRange(bot, spore)) ? spore : ViewOf(bot).boss;
}
}

Unit* LoathebTarget(Player* bot)
{
    if (!PicksTarget(bot))
        return nullptr;

    Unit* target = Once(ViewOf(bot).pick, [bot] { return PickTarget(bot); });
    NoteDerivedUnit(bot, "loatheb.target", "", target);
    return target;
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

bool LeavesTaunts(Player* bot) { return Fighting(bot) && (HolderTank(bot) || BossTank(bot) != bot); }

bool RedirectDue(Player* bot)
{
    bool const redirects = bot->getClass() == CLASS_HUNTER || bot->getClass() == CLASS_ROGUE;
    return redirects && Fighting(bot) && FightMs(bot) < REDIRECT_MS && BossTank(bot) &&
           CurrentTargetOf(bot) == ViewOf(bot).boss;
}

Unit* RedirectDump(Player* bot) { return ViewOf(bot).boss; }

bool VetoBurst(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    if (!Fighting(bot))
        return false;

    // the threat multiplier clears this on every read, so it has to be set again for each action
    AiOf(bot)->GetAiObjectContext()->GetValue<bool>("neglect threat")->Set(true);
    if (!EncounterHelpers::IsDpsCooldownAction(bot, action))
        return false;

    std::string const name = action->getName();
    return name == "heroism" || name == "bloodlust" ? !LoathebStateOf(bot).heroismFree.Get() : HoldsBurst(bot);
}

void UpdateBurst(LoathebEncounterState& state, Player* bot)
{
    std::set<SeatGroup> groups;
    for (auto const& [guid, group] : state.seats)
        groups.insert(group);

    uint32 const feeds = TenPlayers(bot) ? HEROISM_FEEDS_10 : groups.size();
    state.heroismFree = state.feeds >= feeds || FightMs(bot) >= BuffLateMs(feeds - 1);
}
}
