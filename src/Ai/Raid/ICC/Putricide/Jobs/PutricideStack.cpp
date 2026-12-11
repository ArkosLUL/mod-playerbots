/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideStack.h"

#include <algorithm>
#include <cmath>

#include "Creature.h"
#include "Map.h"
#include "PetAI.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"

namespace IccPutricide
{
namespace
{
constexpr float STACK_OFFSET = 1.5f;
constexpr float STACK_PARK = 1.5f;
constexpr float PLAGUE_STACK = PP_CARRIER_CLEAR + 1.5f;
constexpr float PLAGUE_STACK_PARK = 1.5f;
constexpr float FEIGN_REACH = 12.0f;

bool StackRole(PpState const& st, Player* bot)
{
    if (!bot->IsAlive() || !IsDutyBot(bot) || IsTankHolder(bot, st) || RiddenAbomination(bot) || KiteCloud(st, bot) ||
        IsCarrier(st, bot) || bot->GetGUID() == st.driver.Get() || bot->GetGUID() == st.waiter.Get())
        return false;

    return PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsRanged(bot) || IsTankPlayer(bot);
}
}

Player* StackVictim(PpState const& st, Player* bot)
{
    Player* pick = nullptr;
    for (Add const& ooze : st.oozes)
    {
        Player* victim = MemberOf(bot, ooze.victim);
        if (victim && (!pick || victim->GetExactDist2d(bot) < pick->GetExactDist2d(bot)))
            pick = victim;
    }

    return pick;
}

bool StackDuty(PpState const& st, Player* bot)
{
    Player* victim = StackRole(st, bot) ? StackVictim(st, bot) : nullptr;
    return victim && victim != bot;
}

void UpdateStay(PpState& st, Player* bot)
{
    ObjectGuid const guid = bot->GetGUID();
    bool const role = StackRole(st, bot);
    if (Player* victim = role ? StackVictim(st, bot) : nullptr)
    {
        for (Add const& ooze : st.oozes)
            if (ooze.victim == victim->GetGUID())
                st.stay[guid] = ooze.guid;

        return;
    }

    auto const held = st.stay.find(guid);
    if (held == st.stay.end())
        return;

    ObjectGuid const ooze = held->second;
    bool const live =
        std::any_of(st.oozes.begin(), st.oozes.end(), [&ooze](Add const& add) { return add.guid == ooze; });
    if (!role || !live)
        st.stay.erase(guid);
}

bool IsStaying(PpState const& st, Player* bot) { return st.stay.count(bot->GetGUID()) != 0; }

bool GetPpStackWalk(PlayerbotAI* botAI, Position& spot)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !StackDuty(*st, bot))
        return false;

    Player* victim = StackVictim(*st, bot);
    if (IsCarrier(*st, victim))
    {
        Creature* ooze = nullptr;
        for (Add const& add : st->oozes)
            if (add.victim == victim->GetGUID())
                ooze = bot->GetMap()->GetCreature(add.guid);

        Position side = ooze && ooze->GetExactDist2d(victim) > 1.0f ? ooze->GetPosition() : bot->GetPosition();
        if (side.GetExactDist2d(victim) < 0.5f)
            side = ICC_PP_CENTER;

        float dx = side.GetPositionX() - victim->GetPositionX();
        float dy = side.GetPositionY() - victim->GetPositionY();
        float const length = std::sqrt(dx * dx + dy * dy);
        dx = length > 0.01f ? dx / length : 1.0f;
        dy = length > 0.01f ? dy / length : 0.0f;
        float x = victim->GetPositionX() + dx * PLAGUE_STACK;
        float y = victim->GetPositionY() + dy * PLAGUE_STACK;
        float const out = std::sqrt((x - ICC_PP_CENTER.GetPositionX()) * (x - ICC_PP_CENTER.GetPositionX()) +
                                    (y - ICC_PP_CENTER.GetPositionY()) * (y - ICC_PP_CENTER.GetPositionY()));
        if (out > ROOM_RADIUS)
        {
            x = ICC_PP_CENTER.GetPositionX() + (x - ICC_PP_CENTER.GetPositionX()) * ROOM_RADIUS / out;
            y = ICC_PP_CENTER.GetPositionY() + (y - ICC_PP_CENTER.GetPositionY()) * ROOM_RADIUS / out;
        }

        Position const at(x, y, victim->GetPositionZ());
        if (bot->GetExactDist2d(at) <= PLAGUE_STACK_PARK)
            return false;

        spot = at;
        return true;
    }

    float const toTable = victim->GetExactDist2d(ICC_PP_TABLE);
    float const dx = toTable > 0.01f ? (ICC_PP_TABLE.GetPositionX() - victim->GetPositionX()) / toTable : 0.0f;
    float const dy = toTable > 0.01f ? (ICC_PP_TABLE.GetPositionY() - victim->GetPositionY()) / toTable : 1.0f;
    Position const at(victim->GetPositionX() + dx * STACK_OFFSET, victim->GetPositionY() + dy * STACK_OFFSET,
                      victim->GetPositionZ());
    if (bot->GetExactDist2d(at) <= STACK_PARK)
        return false;

    spot = at;
    return true;
}

bool IsPpStacking(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    return st && StackDuty(*st, botAI->GetBot());
}

Creature* GetPpPetShare(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || !IsDutyBot(bot) || RiddenAbomination(bot) ||
        (bot->getClass() != CLASS_HUNTER && bot->getClass() != CLASS_WARLOCK))
        return nullptr;

    Guardian* pet = bot->GetGuardianPet();
    if (!pet || !pet->IsAlive() || pet->GetReactState() == REACT_PASSIVE || pet->GetEntry() == ENTRY_IMP)
        return nullptr;

    Creature* pick = nullptr;
    for (Add const& add : st->oozes)
    {
        Creature* ooze = add.victim.IsEmpty() ? nullptr : bot->GetMap()->GetCreature(add.guid);
        if (!ooze || !ooze->IsAlive() || !bot->IsValidAttackTarget(ooze))
            continue;

        if (!pick || pet->GetExactDist2d(ooze) < pet->GetExactDist2d(pick))
            pick = ooze;
    }

    return pick;
}

uint32 GetPpFeignSpell(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || bot->getClass() != CLASS_HUNTER || !IsDutyBot(bot) || !bot->IsAlive())
        return 0;

    for (Add const& add : st->oozes)
    {
        if (add.victim != bot->GetGUID())
            continue;

        Creature* ooze = bot->GetMap()->GetCreature(add.guid);
        if (!ooze || !ooze->IsAlive() || bot->GetExactDist2d(ooze) > FEIGN_REACH)
            return 0;

        uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", "feign death")->Get();
        return spellId && botAI->CanCastSpell(spellId, bot) ? spellId : 0;
    }

    return 0;
}
}
