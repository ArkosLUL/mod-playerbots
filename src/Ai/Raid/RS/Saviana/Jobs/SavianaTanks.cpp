/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SavianaTanks.h"

#include <algorithm>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "RSMinibossRows.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "SavianaCommon.h"

using namespace RsMiniboss;

namespace RsSaviana
{
void SeatSavianaTanks(SavianaState& state, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    std::vector<Player*> const tanks = TankOrder(members);
    std::vector<ObjectGuid> outOfAction;
    for (Player* tank : tanks)
        if (tank->HasAura(SPELL_FLAME_BEACON) || tank->HasAura(SPELL_SAV_BLAST))
            outOfAction.push_back(tank->GetGUID());

    bool const air = state.phase.Get() == SAV_PHASE_AIR;
    SeatTank(state.seat, air ? nullptr : boss, tanks, outOfAction, now);

    std::vector<ObjectGuid> gone;
    for (auto const& [guid, duty] : state.duty)
        if (std::none_of(tanks.begin(), tanks.end(), [&guid](Player* tank) { return tank->GetGUID() == guid; }))
            gone.push_back(guid);
    for (ObjectGuid const& guid : gone)
        state.duty.erase(guid);

    for (Player* tank : tanks)
        state.duty.Set(tank->GetGUID(), tank->GetGUID() == state.seat.tank ? SAV_DUTY_BOSS : SAV_DUTY_SECOND);
}

void UpdateSavianaYield(SavianaState& state, Player* bot, Creature* boss)
{
    ObjectGuid const guid = bot->GetGUID();
    bool const yields = bot->IsAlive() && IsDutyTank(bot) && state.seat.tank != guid &&
                        OverThreat(bot, boss, state.yields.count(guid) != 0);
    if (yields)
        state.yields.insert(guid);
    else
        state.yields.erase(guid);
}

Creature* GetSavianaTaunt(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    SavianaState const* state = IsDutyTank(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return nullptr;

    if (state->seat.tank == bot->GetGUID())
    {
        Creature* boss = state->phase.Get() == SAV_PHASE_GROUND ? GetSaviana(botAI) : nullptr;
        return boss && TauntDue(bot, boss) ? boss : nullptr;
    }

    Creature* stray = CreatureOf(bot, state->stray);
    return stray && !TankHolding(stray) && TauntDue(bot, stray) ? stray : nullptr;
}

bool GetSavianaYield(PlayerbotAI* botAI, RsYield& yield)
{
    Player* bot = botAI->GetBot();
    SavianaState const* state = StateOf(bot);
    if (!state || !state->yields.count(bot->GetGUID()))
        return false;

    yield.unit = GetSaviana(botAI);
    yield.area = true;
    return yield.unit != nullptr;
}

Unit* GetSavianaTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = bot->IsAlive() ? GetSaviana(botAI) : nullptr;
    SavianaState const* state = boss ? StateOf(bot) : nullptr;
    bool const tank = IsTankPlayer(bot);
    if (!state || (!tank && !IsRaidDpsBot(bot)))
        return nullptr;

    bool const holds = tank && (state->seat.tank == bot->GetGUID() || boss->GetVictim() == bot);
    Creature* stray = holds || boss->GetHealthPct() <= RS_BOSS_BURN_PCT ? nullptr : CreatureOf(bot, state->stray);
    char const* why = "skull";
    Unit* pick = tank ? nullptr : GetRaidHumanSkull(botAI, &IsSavianaUnit);
    if (!pick)
    {
        why = stray ? "stray" : "boss";
        pick = stray ? stray : boss;
    }

    if (pick == boss && state->yields.count(bot->GetGUID()))
        pick = nullptr;

    NoteDerived(bot, "sav.target", pick ? why : "none");
    return pick;
}
}
