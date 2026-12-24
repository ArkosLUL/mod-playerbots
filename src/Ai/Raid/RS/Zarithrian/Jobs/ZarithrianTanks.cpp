/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ZarithrianTanks.h"

#include <algorithm>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSMinibossRows.h"
#include "ZarithrianCommon.h"

using namespace RsMiniboss;

namespace RsZarithrian
{
namespace
{
constexpr uint32 LATE_SWAP_STACKS = 3;
constexpr float SOLE_TANK_ADD_RANGE = 20.0f;

bool TakesOver(Player* tank, uint32 worn)
{
    uint32 const own = Stacks(tank, SPELL_ZAR_CLEAVE_ARMOR);
    return !own || (worn >= LATE_SWAP_STACKS && own < worn);
}

Player* Relief(ZarithrianState const& state, Player* holder, std::vector<Player*> const& tanks, bool humans)
{
    uint32 const worn = Stacks(holder, SPELL_ZAR_CLEAVE_ARMOR);
    if (worn < ZAR_SWAP_STACKS)
        return nullptr;

    Player* pick = nullptr;
    for (Player* tank : tanks)
    {
        if (tank == holder || IsDutyBot(tank) == humans || !TakesOver(tank, worn))
            continue;

        if (tank->GetGUID() == state.seat.tank)
            return tank;

        if (!pick || Stacks(tank, SPELL_ZAR_CLEAVE_ARMOR) < Stacks(pick, SPELL_ZAR_CLEAVE_ARMOR))
            pick = tank;
    }

    return pick;
}

std::vector<ObjectGuid> AddTanks(ZarithrianState const& state)
{
    std::vector<ObjectGuid> tanks;
    for (auto const& [guid, duty] : state.duty)
        if (duty == ZAR_DUTY_ADDS)
            tanks.push_back(guid);

    std::sort(tanks.begin(), tanks.end());
    return tanks;
}
}

void SeatZarithrianTanks(ZarithrianState& state, Player* bot, Creature* boss, std::vector<Player*> const& members,
                         uint32 now)
{
    std::vector<Player*> const tanks = TankOrder(members);
    Player* holder = TankHolding(boss);
    Player* relief = holder ? Relief(state, holder, tanks, false) : nullptr;
    if (relief)
    {
        if (state.seat.tank != relief->GetGUID())
        {
            state.seat = TankSeat();
            state.seat.tank = relief->GetGUID();
        }
    }
    else
    {
        SeatTank(state.seat, boss, tanks, {}, now);
        Player* human = holder ? Relief(state, holder, tanks, true) : nullptr;
        if (human)
            CallHumanTank(bot, human, HumanTauntSpell(human), "the other tank has lost his armor", "zar.humancall");
    }

    std::vector<ObjectGuid> gone;
    for (auto const& [guid, duty] : state.duty)
        if (std::none_of(tanks.begin(), tanks.end(), [&guid](Player* tank) { return tank->GetGUID() == guid; }))
            gone.push_back(guid);
    for (ObjectGuid const& guid : gone)
        state.duty.erase(guid);

    for (Player* tank : tanks)
        state.duty.Set(tank->GetGUID(), tank->GetGUID() == state.seat.tank ? ZAR_DUTY_BOSS : ZAR_DUTY_ADDS);
}

void UpdateZarithrianYield(ZarithrianState& state, Player* bot, Creature* boss)
{
    ObjectGuid const guid = bot->GetGUID();
    bool const yields = bot->IsAlive() && IsDutyTank(bot) && state.seat.tank != guid &&
                        OverThreat(bot, boss, state.yields.count(guid) != 0);
    if (yields)
        state.yields.insert(guid);
    else
        state.yields.erase(guid);
}

bool HoldsZarithrianAlone(ZarithrianState const& state, Player* tank)
{
    return state.seat.tank == tank->GetGUID() && state.duty.size() == 1;
}

Creature* ZarithrianLooseAdd(ZarithrianState const& state, Player* tank, Creature* boss)
{
    bool const alone = HoldsZarithrianAlone(state, tank);
    std::vector<ObjectGuid> const tanks = alone ? std::vector<ObjectGuid>{tank->GetGUID()} : AddTanks(state);
    auto const at = std::find(tanks.begin(), tanks.end(), tank->GetGUID());
    if (at == tanks.end())
        return nullptr;

    size_t const own = std::distance(tanks.begin(), at);
    Creature* other = nullptr;
    for (size_t i = 0; i < state.adds.size(); ++i)
    {
        Creature* add = CreatureOf(tank, state.adds[i]);
        if (!add || TankHolding(add) || (alone && add->GetExactDist2d(boss) > SOLE_TANK_ADD_RANGE))
            continue;

        if (i % tanks.size() == own)
            return add;

        if (!other)
            other = add;
    }

    return other;
}

Creature* GetZarithrianTaunt(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetZarithrian(botAI);
    ZarithrianState const* state = boss && IsDutyTank(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return nullptr;

    if (state->seat.tank == bot->GetGUID())
    {
        Player* holder = TankHolding(boss);
        bool const wornHuman = holder && !IsDutyBot(holder) && Stacks(holder, SPELL_ZAR_CLEAVE_ARMOR) >= ZAR_SWAP_STACKS;
        if (TauntDue(bot, boss, false, wornHuman))
            return boss;
    }

    Creature* add = ZarithrianLooseAdd(*state, bot, boss);
    return add && TauntDue(bot, add, true) ? add : nullptr;
}

bool GetZarithrianYield(PlayerbotAI* botAI, RsYield& yield)
{
    Player* bot = botAI->GetBot();
    ZarithrianState const* state = StateOf(bot);
    if (!state || !state->yields.count(bot->GetGUID()))
        return false;

    yield.unit = GetZarithrian(botAI);
    yield.area = true;
    return yield.unit != nullptr;
}

bool GetZarithrianRedirect(PlayerbotAI* botAI, RsRedirect& redirect)
{
    Player* bot = botAI->GetBot();
    ZarithrianState const* state = bot->IsAlive() ? StateOf(bot) : nullptr;
    if (!state)
        return false;

    for (ObjectGuid const& guid : state->adds)
    {
        Creature* add = CreatureOf(bot, guid);
        if (add && !TankHolding(add))
        {
            redirect.dump = add;
            break;
        }
    }

    if (!redirect.dump)
        return false;

    for (ObjectGuid const& guid : AddTanks(*state))
        if (Player* tank = PlayerOf(bot, guid))
        {
            redirect.tank = tank;
            return true;
        }

    return false;
}

bool IsZarithrianRedirecting(PlayerbotAI* botAI)
{
    uint8 const own = botAI->GetBot()->getClass();
    if (own != CLASS_HUNTER && own != CLASS_ROGUE)
        return false;

    ZarithrianState const* state = StateOf(botAI->GetBot());
    return state && !state->adds.empty();
}
}
