/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BaltharusTanks.h"

#include <algorithm>

#include "BaltharusCommon.h"
#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSMinibossRows.h"

using namespace RsMiniboss;

namespace RsBaltharus
{
namespace
{
constexpr size_t CLONES_10 = 1;
constexpr size_t CLONES_25 = 2;

bool Listed(std::vector<ObjectGuid> const& guids, ObjectGuid const& guid)
{
    return std::find(guids.begin(), guids.end(), guid) != guids.end();
}
}

void SeatBaltharusTanks(BaltharusState& state, Player* bot, Creature* boss, std::vector<Player*> const& members,
                        uint32 now)
{
    std::vector<Player*> const tanks = TankOrder(members);

    std::vector<Creature*> clones;
    std::vector<ObjectGuid> onClones;
    for (ObjectGuid const& guid : state.clones)
    {
        Creature* clone = CreatureOf(bot, guid);
        if (!clone)
            continue;

        clones.push_back(clone);
        Player* holder = TankHolding(clone);
        if (holder && !IsDutyBot(holder))
            onClones.push_back(holder->GetGUID());
    }

    SeatTank(state.bossSeat, boss, tanks, onClones, now);

    for (auto seat = state.cloneSeats.begin(); seat != state.cloneSeats.end();)
        seat = Listed(state.clones, seat->first) ? std::next(seat) : state.cloneSeats.erase(seat);

    std::vector<ObjectGuid> const onBoss = {state.bossSeat.tank};
    std::vector<ObjectGuid> taken = onBoss;
    for (Creature* clone : clones)
    {
        bool const spare = std::any_of(tanks.begin(), tanks.end(),
                                       [&taken](Player* tank) { return !Listed(taken, tank->GetGUID()); });
        TankSeat& seat = state.cloneSeats[clone->GetGUID()];
        SeatTank(seat, clone, tanks, spare ? taken : onBoss, now);
        taken.push_back(seat.tank);
    }

    state.waitingTank.Clear();
    if (clones.size() < (boss->GetMap()->Is25ManRaid() ? CLONES_25 : CLONES_10))
    {
        auto const free = std::find_if(tanks.begin(), tanks.end(),
                                       [&taken](Player* tank) { return !Listed(taken, tank->GetGUID()); });
        if (free != tanks.end())
            state.waitingTank = (*free)->GetGUID();
    }

    std::vector<ObjectGuid> gone;
    for (auto const& [guid, duty] : state.duty)
        if (std::none_of(tanks.begin(), tanks.end(), [&guid](Player* tank) { return tank->GetGUID() == guid; }))
            gone.push_back(guid);
    for (ObjectGuid const& guid : gone)
        state.duty.erase(guid);

    for (Player* tank : tanks)
    {
        ObjectGuid const guid = tank->GetGUID();
        state.duty.Set(guid, guid == state.bossSeat.tank ? BAL_DUTY_BOSS
                             : Listed(taken, guid)       ? BAL_DUTY_CLONE
                             : guid == state.waitingTank ? BAL_DUTY_WAIT
                                                         : BAL_DUTY_FREE);
    }
}

void UpdateBaltharusYield(BaltharusState& state, Player* bot, Creature* boss)
{
    ObjectGuid const guid = bot->GetGUID();
    bool const yields = bot->IsAlive() && IsDutyTank(bot) && state.bossSeat.tank != guid &&
                        OverThreat(bot, boss, state.yields.count(guid) != 0);
    if (yields)
        state.yields.insert(guid);
    else
        state.yields.erase(guid);
}

std::vector<Creature*> BaltharusClonesOf(BaltharusState const& state, Player* tank)
{
    std::vector<Creature*> clones;
    for (ObjectGuid const& guid : state.clones)
    {
        auto const seat = state.cloneSeats.find(guid);
        Creature* clone =
            seat != state.cloneSeats.end() && seat->second.tank == tank->GetGUID() ? CreatureOf(tank, guid) : nullptr;
        if (clone)
            clones.push_back(clone);
    }

    return clones;
}

Creature* BaltharusUnitHeldBy(BaltharusState const& state, Player* tank, Creature* boss)
{
    if (boss->GetVictim() == tank)
        return boss;

    for (ObjectGuid const& guid : state.clones)
    {
        Creature* clone = CreatureOf(tank, guid);
        if (clone && clone->GetVictim() == tank)
            return clone;
    }

    return nullptr;
}

Creature* GetBaltharusTaunt(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetBaltharus(botAI);
    BaltharusState const* state = boss && IsDutyTank(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return nullptr;

    if (state->bossSeat.tank == bot->GetGUID() && TauntDue(bot, boss))
        return boss;

    for (Creature* clone : BaltharusClonesOf(*state, bot))
        if (TauntDue(bot, clone))
            return clone;

    Creature* stray = state->bossSeat.tank != bot->GetGUID() ? CreatureOf(bot, state->stray) : nullptr;
    return stray && !TankHolding(stray) && TauntDue(bot, stray) ? stray : nullptr;
}

bool GetBaltharusYield(PlayerbotAI* botAI, RsYield& yield)
{
    Player* bot = botAI->GetBot();
    BaltharusState const* state = StateOf(bot);
    if (!state || !state->yields.count(bot->GetGUID()))
        return false;

    yield.unit = GetBaltharus(botAI);
    yield.area = true;
    return yield.unit != nullptr;
}
}
