/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakBurrowers.h"

#include <algorithm>
#include <iterator>
#include <unordered_map>
#include <vector>

#include "AnubarakCommon.h"
#include "Creature.h"
#include "Group.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ToCData.h"
#include "ToCSharedHelpers.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
namespace
{
constexpr uint32 ANUBARAK_HUMAN_PICKUP_GRACE_MS = 5000;

struct OwnerMemo
{
    bool valid = false;
    uint32 instanceId = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, uint8> owners;
};

void ComputeStrikeDuties(Player* bot, AnubarakState& state)
{
    state.strikes.clear();

    std::vector<Creature*> casters;
    for (Creature* burrower : ResolveAlive(bot, state.burrowers))
        if (burrower->FindCurrentSpellBySpellId(SPELL_SHADOW_STRIKE))
            casters.push_back(burrower);

    if (casters.empty())
        return;

    std::sort(casters.begin(), casters.end(),
              [](Creature* a, Creature* b) { return a->GetGUID() < b->GetGUID(); });

    auto const picked = [&state](ObjectGuid guid)
    {
        return std::any_of(state.strikes.begin(), state.strikes.end(),
                           [guid](StrikeDuty const& duty) { return duty.interrupter == guid; });
    };

    std::vector<Creature*> open;
    for (Creature* caster : casters)
    {
        Unit* victim = caster->GetVictim();
        Player* victimPlayer = victim ? victim->ToPlayer() : nullptr;
        if (victimPlayer && victimPlayer->IsAlive() && !victimPlayer->HasAura(SPELL_MARK) &&
            !picked(victimPlayer->GetGUID()) && AnubarakReadyInterrupt(victimPlayer, caster))
            state.strikes.push_back({caster->GetGUID(), victimPlayer->GetGUID()});
        else
            open.push_back(caster);
    }

    if (open.empty())
        return;

    std::vector<Player*> members;
    ForEachGroupMember(bot, [&](Player* member)
    {
        if (member->IsAlive() && !member->HasAura(SPELL_MARK))
            members.push_back(member);

        return false;
    });

    std::sort(members.begin(), members.end(), [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); });

    ObjectGuid const pickup = PickupGuid(bot, state);
    auto const holdsJob = [&state, &pickup](ObjectGuid guid)
    {
        return guid == pickup || guid == state.sideTanks[0] || guid == state.sideTanks[1];
    };

    for (Creature* caster : open)
    {
        for (Player* member : members)
        {
            if (picked(member->GetGUID()) || holdsJob(member->GetGUID()) ||
                !member->IsWithinDistInMap(caster, ANUBARAK_INTERRUPT_RANGE) || !AnubarakReadyInterrupt(member, caster))
                continue;

            state.strikes.push_back({caster->GetGUID(), member->GetGUID()});
            break;
        }
    }
}

int32 FreeMsLeft(AnubarakState const& state, Creature* burrower, uint32 now)
{
    auto const exit = state.exits.find(burrower->GetGUID());
    if (exit == state.exits.end() || exit->second.down || burrower->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) ||
        UnitOnPermafrost(burrower))
        return -1;

    uint32 const up = getMSTimeDiff(exit->second.upMs, now);
    return up < ANUBARAK_BURROWER_FREE_MS ? static_cast<int32>(ANUBARAK_BURROWER_FREE_MS - up) : -1;
}

bool HeldByTank(Creature* burrower, bool& stacked)
{
    Unit* victim = burrower->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    bool const held = holder && IsAnubarakTankPlayer(holder) && burrower->GetExactDist2d(holder) <= ANUBARAK_FOCUS_SETTLE;
    stacked = held &&
              holder->GetAuraCount(sSpellMgr->GetSpellIdForDifficulty(SPELL_EXPOSE_WEAKNESS, holder)) >=
                  ANUBARAK_FOCUS_STACKS;
    return held;
}

bool BurrowerSettled(Player* bot, AnubarakState const& state, Creature* burrower)
{
    bool stacked = false;
    bool const held = HeldByTank(burrower, stacked);
    if (stacked)
        return true;

    if (held)
    {
        auto const watch = state.settles.find(burrower->GetGUID());
        if (watch != state.settles.end() &&
            getMSTimeDiff(watch->second.sinceMs, getMSTime()) >= ANUBARAK_FOCUS_SETTLE_MS)
            return true;
    }

    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, state);
    auto const owner = owners.find(burrower->GetGUID());
    return owner != owners.end() && !UsableSideTank(bot, state, owner->second);
}

bool IsFocusableBurrower(Player* bot, AnubarakState const& state, Creature* burrower, uint32 now)
{
    if (!burrower || !burrower->IsAlive() || burrower->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
        return false;

    if (burrower->GetHealthPct() < ANUBARAK_FOCUS_OFF_FROST_PCT)
        return true;

    return BurrowerSettled(bot, state, burrower) &&
           (UnitOnPermafrost(burrower) || FreeMsLeft(state, burrower, now) >= 0);
}
}

std::unordered_map<ObjectGuid, uint8> const& BurrowerOwners(Player* bot, AnubarakState const& state)
{
    thread_local OwnerMemo memo;
    uint32 const now = getMSTime();
    if (memo.valid && memo.instanceId == bot->GetInstanceId() && memo.ms == now)
        return memo.owners;

    memo.valid = true;
    memo.instanceId = bot->GetInstanceId();
    memo.ms = now;
    std::unordered_map<ObjectGuid, uint8>& owners = memo.owners;
    owners.clear();

    bool usable[2];
    bool human[2];
    for (uint8 side = 0; side < 2; ++side)
    {
        Player* tank = UsableSideTank(bot, state, side);
        usable[side] = tank != nullptr;
        human[side] = tank && !GET_PLAYERBOT_AI(tank);
    }

    AliveCreatures burrowers = ResolveAlive(bot, state.burrowers);
    std::sort(burrowers.begin(), burrowers.end(), [](Creature* a, Creature* b) { return a->GetGUID() < b->GetGUID(); });

    uint8 count[2] = {0, 0};
    std::vector<Creature*> free;
    std::vector<Creature*> onTank[2];
    for (Creature* burrower : burrowers)
    {
        Unit* victim = burrower->GetVictim();
        ObjectGuid const victimGuid = victim ? victim->GetGUID() : ObjectGuid::Empty;
        int8 const onSide = victimGuid.IsEmpty()            ? -1
                            : victimGuid == state.sideTanks[0] ? 0
                            : victimGuid == state.sideTanks[1] ? 1
                                                               : -1;
        if (onSide >= 0 && usable[onSide])
            onTank[onSide].push_back(burrower);
        else
            free.push_back(burrower);
    }

    std::vector<Creature*> extra[2];
    for (uint8 side = 0; side < 2; ++side)
    {
        std::vector<Creature*>& held = onTank[side];
        if (usable[1 - side] && held.size() > ANUBARAK_BURROWERS_PER_SIDE)
        {
            auto const ownExit = [&](Creature* burrower)
            {
                auto const exit = state.exits.find(burrower->GetGUID());
                return exit != state.exits.end() && exit->second.side == side;
            };

            std::stable_partition(held.begin(), held.end(), ownExit);
            extra[side].assign(held.begin() + ANUBARAK_BURROWERS_PER_SIDE, held.end());
            held.resize(ANUBARAK_BURROWERS_PER_SIDE);
        }

        for (Creature* burrower : held)
            owners[burrower->GetGUID()] = side;

        count[side] = static_cast<uint8>(held.size());
    }

    for (uint8 side = 0; side < 2; ++side)
        for (Creature* burrower : extra[side])
        {
            uint8 const owner = count[1 - side] < ANUBARAK_BURROWERS_PER_SIDE ? 1 - side : side;
            owners[burrower->GetGUID()] = owner;
            ++count[owner];
        }

    for (Creature* burrower : free)
    {
        auto const exit = state.exits.find(burrower->GetGUID());
        bool const known = exit != state.exits.end();
        uint8 owner = known ? exit->second.side : 0;
        if (!usable[owner] && usable[1 - owner])
            owner = 1 - owner;
        else if (usable[0] && usable[1] && count[owner] >= ANUBARAK_BURROWERS_PER_SIDE &&
                 count[1 - owner] < ANUBARAK_BURROWERS_PER_SIDE)
            owner = 1 - owner;

        if (human[owner] && usable[1 - owner] && !human[1 - owner] && known &&
            getMSTimeDiff(exit->second.seenMs, now) >= ANUBARAK_HUMAN_PICKUP_GRACE_MS)
            owner = 1 - owner;

        owners[burrower->GetGUID()] = owner;
        ++count[owner];
    }

    return owners;
}

void TraceBurrowerSides(Player* bot, AnubarakState& state)
{
    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, state);
    for (auto it = state.burrowerSide.begin(); it != state.burrowerSide.end();)
        it = owners.count(it->first) ? std::next(it) : state.burrowerSide.erase(it);

    for (auto const& [guid, owner] : owners)
        state.burrowerSide[guid] = owner;
}

void TrackSettles(Player* bot, AnubarakState& state)
{
    uint32 const now = getMSTime();
    for (Creature* burrower : ResolveAlive(bot, state.burrowers))
    {
        bool stacked = false;
        if (burrower->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) || !HeldByTank(burrower, stacked))
        {
            state.settles.erase(burrower->GetGUID());
            continue;
        }

        if (stacked)
            continue;

        auto const [watch, fresh] = state.settles.try_emplace(burrower->GetGUID());
        if (fresh)
            watch->second.sinceMs = now;
    }
}

int8 DpsSide(Player* bot, AnubarakState& state)
{
    uint32 const wave = state.wave.Get();
    if (!state.dpsSideValid || state.dpsSideWave != wave)
    {
        state.dpsSideValid = true;
        state.dpsSideWave = wave;

        std::vector<Player*> melee;
        std::vector<Player*> ranged;
        ForEachGroupMember(bot, [&](Player* member)
        {
            if (member->IsAlive() && GET_PLAYERBOT_AI(member) && IsToCDpsBot(member))
                (PlayerbotAI::IsMelee(member) ? melee : ranged).push_back(member);

            return false;
        });

        std::unordered_map<ObjectGuid, uint32> sides;
        for (std::vector<Player*>* role : {&melee, &ranged})
        {
            std::sort(role->begin(), role->end(), [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); });
            for (size_t i = 0; i < role->size(); ++i)
                sides[(*role)[i]->GetGUID()] = static_cast<uint32>(i % 2);
        }

        for (auto it = state.dpsSide.begin(); it != state.dpsSide.end();)
            it = sides.count(it->first) ? std::next(it) : state.dpsSide.erase(it);

        for (auto const& [guid, side] : sides)
            state.dpsSide.Set(guid, side);
    }

    auto const it = state.dpsSide.find(bot->GetGUID());
    return it == state.dpsSide.end() ? -1 : static_cast<int8>(it->second);
}

bool LeftToSideTank(Player* bot, AnubarakState const& state, Creature* burrower)
{
    return state.swarm && state.waveLeave && AnubarakHeroic(bot) && !state.swarmBurrowers.count(burrower->GetGUID());
}

Creature* SideFocus(Player* bot, AnubarakState& state, uint8 side)
{
    uint32 const now = getMSTime();
    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, state);
    auto const onSide = [&](Creature* burrower)
    {
        auto const owner = burrower ? owners.find(burrower->GetGUID()) : owners.end();
        return owner != owners.end() && owner->second == side;
    };

    Creature* best = nullptr;
    int32 bestFree = -1;
    for (Creature* burrower : ResolveAlive(bot, state.burrowers))
    {
        if (!onSide(burrower) || LeftToSideTank(bot, state, burrower) ||
            !IsFocusableBurrower(bot, state, burrower, now))
            continue;

        int32 const free = FreeMsLeft(state, burrower, now);
        float const pct = burrower->GetHealthPct();
        bool better = !best;
        if (best && (free >= 0) != (bestFree >= 0))
            better = free >= 0;
        else if (best && free >= 0 && free != bestFree)
            better = free < bestFree;
        else if (best)
            better = pct < best->GetHealthPct() ||
                     (!(best->GetHealthPct() < pct) && burrower->GetGUID() < best->GetGUID());

        if (better)
        {
            best = burrower;
            bestFree = free;
        }
    }

    RaidObs::ObsValue<ObjectGuid>& latch = side == 0 ? state.focus0 : state.focus1;
    Creature* latched = ResolveCreature(bot, latch.Get());
    if (onSide(latched) && IsFocusableBurrower(bot, state, latched, now) &&
        (bestFree < 0 || FreeMsLeft(state, latched, now) >= 0))
        return latched;

    latch = best ? best->GetGUID() : ObjectGuid::Empty;
    return best;
}

void RefreshDpsFocus(Player* bot, AnubarakState& state)
{
    SideFocus(bot, state, 0);
    SideFocus(bot, state, 1);
    DpsSide(bot, state);
}

Creature* FocusOf(Player* bot, AnubarakState const& state, uint8 side)
{
    return ResolveCreature(bot, side == 0 ? state.focus0.Get() : state.focus1.Get());
}

int8 DpsSideOf(Player* bot, AnubarakState const& state)
{
    auto const it = state.dpsSide.find(bot->GetGUID());
    return it == state.dpsSide.end() ? -1 : static_cast<int8>(it->second);
}

bool AnubarakBurrowerNear(Player* bot, Position const& at, float range, bool waiting)
{
    AnubarakState const* state = bot ? StateOf(GET_PLAYERBOT_AI(bot)) : nullptr;
    if (!state)
        return false;

    for (Creature* burrower : ResolveAlive(bot, state->burrowers))
    {
        if (burrower->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) || Dist2d(burrower->GetPosition(), at) > range)
            continue;

        if (!waiting || (burrower->GetHealthPct() >= ANUBARAK_FOCUS_OFF_FROST_PCT && !BurrowerSettled(bot, *state, burrower)))
            return true;
    }

    return false;
}

bool AnubarakLooseBurrowerReaches(Player* bot, Position const& at, float radius, float seconds)
{
    AnubarakState const* state = bot ? StateOf(GET_PLAYERBOT_AI(bot)) : nullptr;
    if (!state)
        return false;

    for (Creature* burrower : ResolveAlive(bot, state->burrowers))
        if (!burrower->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) &&
            Dist2d(burrower->GetPosition(), at) <=
                radius + burrower->GetCombatReach() + burrower->GetSpeed(MOVE_RUN) * seconds &&
            !BurrowerSettled(bot, *state, burrower))
            return true;

    return false;
}

void RefreshStrikeDuties(Player* bot, AnubarakState* state)
{
    Group* group = bot->GetGroup();
    ObjectGuid const groupGuid = group ? group->GetGUID() : bot->GetGUID();
    uint32 const now = getMSTime();
    if (!state->strikeMemoValid || state->strikeMemoMs != now || state->strikeGroup != groupGuid)
    {
        state->strikeMemoValid = true;
        state->strikeMemoMs = now;
        state->strikeGroup = groupGuid;
        ComputeStrikeDuties(bot, *state);
    }
}

Creature* GetAnubarakShadowStrikeDuty(Player* bot)
{
    AnubarakState const* state = bot ? StateOf(GET_PLAYERBOT_AI(bot)) : nullptr;
    if (!state)
        return nullptr;

    for (StrikeDuty const& duty : state->strikes)
    {
        if (duty.interrupter != bot->GetGUID())
            continue;

        Creature* caster = ResolveCreature(bot, duty.caster);
        if (caster && caster->IsAlive() && caster->FindCurrentSpellBySpellId(SPELL_SHADOW_STRIKE))
        {
            RaidObs::NoteDerived(bot, "anub.interrupter", "1");
            return caster;
        }
    }

    RaidObs::NoteDerived(bot, "anub.interrupter", "0");
    return nullptr;
}

char const* AnubarakReadyInterrupt(Player* bot, Unit* target)
{
    if (!bot || !target)
        return nullptr;

    PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
    if (!botAI)
        return nullptr;

    static char const* const interrupts[] = {"kick",       "pummel",          "shield bash", "counterspell",
                                             "wind shear", "mind freeze",     "hammer of justice", "holy wrath",
                                             "shockwave",  "concussion blow", "bash",        "war stomp",
                                             "shadowfury"};

    for (char const* interrupt : interrupts)
        if (botAI->CanCastSpell(interrupt, target))
            return interrupt;

    return nullptr;
}
}
