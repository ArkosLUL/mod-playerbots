/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BaltharusDefensives.h"

#include "BaltharusCommon.h"
#include "BaltharusTanks.h"
#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RSMinibossRows.h"
#include "RaidTankDefensive.h"

using namespace RsMiniboss;

namespace RsBaltharus
{
namespace
{
constexpr float TEMPEST_REACH = 15.25f;
constexpr uint32 SIPHON_STACKS = 15;
constexpr float HOT_LEAD_PCT = 4.0f;

char const* DefensiveNeed(Player* tank, Creature* unit)
{
    if (unit && tank->GetExactDist2d(unit) <= TEMPEST_REACH &&
        (unit->HasAura(SPELL_BAL_BLADE_TEMPEST) || Casting(unit, {SPELL_BAL_BLADE_TEMPEST})))
        return "Blade Tempest";

    if (unit && Stacks(unit, SPELL_BAL_SIPHONED_MIGHT) >= SIPHON_STACKS)
        return "Siphoned Might is high";

    return tank->GetHealthPct() < RS_TANK_DEFENSIVE_PCT ? "you are low" : nullptr;
}

bool SplitIsNear(Creature* boss)
{
    auto const isNear = [boss](float threshold)
    { return boss->GetHealthPct() > threshold && boss->GetHealthPct() <= threshold + HOT_LEAD_PCT; };
    return boss->GetMap()->Is25ManRaid() ? isNear(66.0f) || isNear(33.0f) : isNear(50.0f);
}

char const* HotName(Player* healer)
{
    switch (healer->getClass())
    {
        case CLASS_DRUID:
            return "rejuvenation";
        case CLASS_PRIEST:
            return "renew";
        case CLASS_SHAMAN:
            return "riptide";
        default:
            return nullptr;
    }
}
}

void CallBaltharusHumanTank(BaltharusState const& state, Player* sender, Creature* boss)
{
    std::vector<Creature*> units = {boss};
    for (ObjectGuid const& guid : state.clones)
        if (Creature* clone = CreatureOf(sender, guid))
            units.push_back(clone);

    for (Creature* unit : units)
    {
        Player* holder = TankHolding(unit);
        char const* why = holder && !IsDutyBot(holder) ? DefensiveNeed(holder, unit) : nullptr;
        if (why && CallHumanTank(sender, holder, ReadyTankDefensiveSpell(holder, true, 0, 0), why, "bal.humancall"))
            return;
    }
}

bool GetBaltharusDefensive(PlayerbotAI* botAI, RsCast& cast)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetBaltharus(botAI);
    BaltharusState const* state = boss && bot->IsAlive() && IsDutyTank(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return false;

    if (!DefensiveNeed(bot, BaltharusUnitHeldBy(*state, bot, boss)))
    {
        NoteDerived(bot, "bal.defensive", "idle");
        return false;
    }

    cast.spellId = NextTankDefensive(botAI, bot, "bal.defensive", true);
    cast.target = bot;
    return cast.spellId != 0;
}

bool IsBaltharusDefensiveHeld(PlayerbotAI* botAI)
{
    return IsBaltharusLive(botAI) && botAI->GetBot()->GetHealthPct() >= RS_TANK_LAST_RESORT_PCT;
}

bool GetBaltharusTankHot(PlayerbotAI* botAI, RsCast& cast)
{
    Player* bot = botAI->GetBot();
    char const* hot = IsHealer(bot) ? HotName(bot) : nullptr;
    Creature* boss = hot && bot->IsAlive() ? GetBaltharus(botAI) : nullptr;
    if (!boss)
        return false;

    if (!SplitIsNear(boss))
    {
        NoteDerived(bot, "bal.hot", "none");
        return false;
    }

    BaltharusState const* state = StateOf(bot);
    uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", hot)->Get();
    if (!state || !spellId)
        return false;

    for (auto const& [guid, duty] : state->duty)
    {
        Player* tank = PlayerOf(bot, guid);
        if (!tank || tank->HasAura(spellId, bot->GetGUID()) || !botAI->CanCastSpell(spellId, tank))
            continue;

        NoteDerived(bot, "bal.hot", tank->GetName());
        cast.spellId = spellId;
        cast.target = tank;
        return true;
    }

    return false;
}
}
