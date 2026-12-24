/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TrashTanks.h"

#include <algorithm>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSMinibossRows.h"
#include "TrashPack.h"

using namespace RsMiniboss;

namespace RsTrash
{
namespace
{
constexpr float COMMANDER_CLEAR_OF_AREA_TAUNT = 15.0f;

Creature* PackLead(std::vector<Creature*> const& mobs, ObjectGuid const& second)
{
    Creature* lead = nullptr;
    for (Creature* mob : mobs)
    {
        if (mob->GetGUID() == second)
            continue;

        Player* holder = TankHolding(mob);
        if (holder && !IsDutyBot(holder))
            return mob;

        if (!lead)
            lead = mob;
    }

    return lead;
}

bool MayAreaTaunt(TrashState const& state, Player* bot)
{
    Creature* second = CreatureOf(bot, state.second);
    return !second || state.secondSeat.tank == state.packSeat.tank ||
           second->GetExactDist2d(bot) > COMMANDER_CLEAR_OF_AREA_TAUNT;
}

bool HelpsPackTank(TrashState const& state, Player* bot)
{
    auto const duty = state.duty.find(bot->GetGUID());
    Player* owner = PlayerOf(bot, state.packSeat.tank);
    return duty != state.duty.end() && duty->second == TRASH_DUTY_FREE &&
           !(owner && IsDutyBot(owner) && TauntUsable(owner));
}
}

void SeatTrashTanks(TrashState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    std::vector<Player*> const tanks = TankOrder(members);
    std::vector<Creature*> const mobs = TrashMobs(state, bot);
    Creature* second = CreatureOf(bot, state.second);

    std::vector<ObjectGuid> onSecond;
    Player* holder = TankHolding(second);
    if (holder && !IsDutyBot(holder))
        onSecond.push_back(holder->GetGUID());

    SeatTank(state.packSeat, PackLead(mobs, state.second), tanks, onSecond, now);
    if (second)
        SeatTank(state.secondSeat, second, tanks, {state.packSeat.tank}, now);
    else if (state.split.empty())
        state.secondSeat = TankSeat();

    std::vector<ObjectGuid> gone;
    for (auto const& [guid, duty] : state.duty)
        if (std::none_of(tanks.begin(), tanks.end(), [&guid](Player* tank) { return tank->GetGUID() == guid; }))
            gone.push_back(guid);
    for (ObjectGuid const& guid : gone)
        state.duty.erase(guid);

    for (Player* tank : tanks)
        state.duty.Set(tank->GetGUID(), tank->GetGUID() == state.packSeat.tank     ? TRASH_DUTY_PACK
                                        : tank->GetGUID() == state.secondSeat.tank ? TRASH_DUTY_SECOND
                                                                                   : TRASH_DUTY_FREE);
}

bool OwnsTrashMob(TrashState const& state, Player* tank, Creature* mob)
{
    ObjectGuid const guid = mob->GetGUID();
    bool const splitOff = std::find(state.split.begin(), state.split.end(), guid) != state.split.end();
    bool const onSecond = state.secondSeat.tank && (guid == state.second || splitOff);
    return (onSecond ? state.secondSeat.tank : state.packSeat.tank) == tank->GetGUID();
}

Creature* GetTrashTaunt(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    TrashState const* state = bot->IsAlive() && IsDutyTank(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return nullptr;

    bool const area = state->packSeat.tank == bot->GetGUID() && MayAreaTaunt(*state, bot);
    bool const helps = HelpsPackTank(*state, bot);
    Creature* fromOther = nullptr;
    Creature* loose = nullptr;
    for (Creature* mob : TrashMobs(*state, bot))
    {
        bool const held = TankHolding(mob) != nullptr;
        bool const owned = OwnsTrashMob(*state, bot, mob);
        if ((!owned && (held || !helps)) || !TauntDue(bot, mob, area && !held))
            continue;

        if (owned && !held)
            return mob;

        Creature*& slot = owned ? fromOther : loose;
        if (!slot)
            slot = mob;
    }

    return fromOther ? fromOther : loose;
}

bool GetTrashRedirect(PlayerbotAI* botAI, RsRedirect& redirect)
{
    Player* bot = botAI->GetBot();
    TrashState const* state = bot->IsAlive() ? StateOf(bot) : nullptr;
    redirect.tank = state ? PlayerOf(bot, state->packSeat.tank) : nullptr;
    if (!redirect.tank)
        return false;

    for (Creature* mob : TrashMobs(*state, bot))
    {
        if (mob->GetGUID() != state->second && !TankHolding(mob))
        {
            redirect.dump = mob;
            return true;
        }
    }

    return false;
}
}
