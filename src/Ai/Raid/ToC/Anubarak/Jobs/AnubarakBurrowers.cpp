/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakBurrowers.h"

#include <algorithm>
#include <iterator>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "AnubarakCommon.h"
#include "AnubarakPhases.h"
#include "Creature.h"
#include "Group.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Spell.h"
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
constexpr size_t ANUBARAK_SIDE_MELEE_PER_SIDE = 2;

char const* const ANUBARAK_KICKS[] = {"kick", "pummel", "shield bash", "counterspell", "wind shear", "mind freeze"};
char const* const ANUBARAK_STUNS[] = {"hammer of justice", "holy wrath", "shockwave", "concussion blow",
                                      "bash",              "war stomp",  "shadowfury"};

enum class AreaStunShape : uint8
{
    Caster,
    Cone,
    Target,
};

struct AreaStun
{
    char const* name;
    AreaStunShape shape;
    float radius;
};

constexpr AreaStun ANUBARAK_AREA_STUNS[] = {
    {"holy wrath", AreaStunShape::Caster, 10.0f},
    {"shockwave", AreaStunShape::Cone, 10.0f},
    {"shadowfury", AreaStunShape::Target, 8.0f},
};

constexpr float ANUBARAK_AREA_STUN_MARGIN = 0.5f;
constexpr float ANUBARAK_AREA_STUN_CONE = 90.0f * static_cast<float>(M_PI) / 180.0f;
constexpr int32 ANUBARAK_STRIKE_STOP_LEAD_MS = 2000;

bool CastsStoppable(Creature* burrower)
{
    return burrower->FindCurrentSpellBySpellId(SPELL_SHADOW_STRIKE) ||
           burrower->FindCurrentSpellBySpellId(SPELL_BURROWER_SUBMERGE);
}

bool CastingPast(Player* member, Creature* caster)
{
    Spell* cast = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    return cast && cast->getState() == SPELL_STATE_PREPARING &&
           cast->GetCastTimeRemaining() > AnubarakStrikeStopInMs(caster);
}

Creature* DutyCaster(Player* bot, uint32 spellId, char const* key, char const* areaKey, char const** areaStun)
{
    if (areaStun)
        *areaStun = nullptr;

    AnubarakState const* state = bot ? StateOf(GET_PLAYERBOT_AI(bot)) : nullptr;
    if (!state)
        return nullptr;

    for (StrikeDuty const& duty : state->strikes)
    {
        if (duty.interrupter != bot->GetGUID())
            continue;

        Creature* caster = ResolveCreature(bot, duty.caster);
        if (caster && caster->IsAlive() && caster->FindCurrentSpellBySpellId(spellId))
        {
            if (areaStun)
                *areaStun = duty.areaStun;

            RaidObs::NoteDerived(bot, key, "1");
            if (areaKey)
                RaidObs::NoteDerived(bot, areaKey, duty.areaStun ? duty.areaStun : "0");

            return caster;
        }
    }

    RaidObs::NoteDerived(bot, key, "0");
    if (areaKey)
        RaidObs::NoteDerived(bot, areaKey, "0");

    return nullptr;
}

bool InsideAreaStun(Player* member, AreaStun const& stun, Creature* centre, Creature* unit, float margin)
{
    float const reach = stun.radius + unit->GetCombatReach() + margin;
    switch (stun.shape)
    {
        case AreaStunShape::Caster:
            return member->GetExactDist2d(unit) <= reach;
        case AreaStunShape::Cone:
            return member->GetExactDist2d(unit) <= reach && member->HasInArc(ANUBARAK_AREA_STUN_CONE, unit);
        default:
            return Dist2d(centre->GetPosition(), unit->GetPosition()) <= reach;
    }
}

bool AreaStunFits(Player* member, AreaStun const& stun, std::vector<Creature*> const& casters,
                  AliveCreatures const& burrowers)
{
    Creature* centre = casters.front();
    for (Creature* caster : casters)
        if (!InsideAreaStun(member, stun, centre, caster, -ANUBARAK_AREA_STUN_MARGIN))
            return false;

    Unit* holder = centre->GetVictim();
    for (Creature* burrower : burrowers)
    {
        if (burrower->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) ||
            std::find(casters.begin(), casters.end(), burrower) != casters.end() ||
            (holder && burrower->GetVictim() == holder))
            continue;

        if (InsideAreaStun(member, stun, centre, burrower, ANUBARAK_AREA_STUN_MARGIN))
            return false;
    }

    return true;
}

char const* ReadyAreaStun(Player* member, std::vector<Creature*> const& casters, AliveCreatures const& burrowers)
{
    PlayerbotAI* botAI = GET_PLAYERBOT_AI(member);
    if (!botAI || casters.empty())
        return nullptr;

    Creature* centre = casters.front();
    for (AreaStun const& stun : ANUBARAK_AREA_STUNS)
    {
        if (!AreaStunFits(member, stun, casters, burrowers) || !botAI->CanCastSpell(stun.name, centre))
            continue;

        float stop = 0.0f;
        if (stun.shape != AreaStunShape::Target || AnubarakSpellInReach(botAI, member, centre, stun.name, stop))
            return stun.name;
    }

    return nullptr;
}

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

    AliveCreatures const burrowers = ResolveAlive(bot, state.burrowers);
    std::vector<Creature*> casters;
    for (Creature* burrower : burrowers)
        if (CastsStoppable(burrower))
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

    auto const assignAreaStun = [&state, &burrowers](Player* member, std::vector<Creature*> const& group)
    {
        char const* stun = CastingPast(member, group.front()) ? nullptr : ReadyAreaStun(member, group, burrowers);
        if (!stun)
            return false;

        for (Creature* caster : group)
            state.strikes.push_back({caster->GetGUID(), member->GetGUID(), stun});

        return true;
    };

    std::vector<std::pair<Player*, std::vector<Creature*>>> held;
    std::vector<std::pair<ObjectGuid, std::vector<Creature*>>> loose;
    for (Creature* caster : casters)
    {
        Unit* victim = caster->GetVictim();
        Player* victimPlayer = victim ? victim->ToPlayer() : nullptr;
        if (!victimPlayer || !victimPlayer->IsAlive() || victimPlayer->HasAura(SPELL_MARK))
        {
            ObjectGuid const victimGuid = victim ? victim->GetGUID() : ObjectGuid::Empty;
            auto const group = std::find_if(loose.begin(), loose.end(),
                                            [&victimGuid](auto const& entry) { return entry.first == victimGuid; });
            if (group == loose.end())
                loose.push_back({victimGuid, {caster}});
            else
                group->second.push_back(caster);

            continue;
        }

        auto const group = std::find_if(held.begin(), held.end(),
                                        [victimPlayer](auto const& entry) { return entry.first == victimPlayer; });
        if (group == held.end())
            held.push_back({victimPlayer, {caster}});
        else
            group->second.push_back(caster);
    }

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

    auto const memberAreaStun = [&](std::vector<Creature*> const& group)
    {
        for (Player* member : members)
            if (!picked(member->GetGUID()) && !holdsJob(member->GetGUID()) &&
                member->IsWithinDistInMap(group.front(), ANUBARAK_INTERRUPT_RANGE) && assignAreaStun(member, group))
                return true;

        return false;
    };

    for (auto const& [victim, group] : held)
    {
        if (assignAreaStun(victim, group) || memberAreaStun(group))
            continue;

        std::vector<Creature*> rest;
        for (Creature* caster : group)
        {
            if (!picked(victim->GetGUID()) && !CastingPast(victim, caster) && AnubarakReadyInterrupt(victim, caster))
                state.strikes.push_back({caster->GetGUID(), victim->GetGUID()});
            else
                rest.push_back(caster);
        }

        if (!rest.empty())
            loose.push_back({victim->GetGUID(), rest});
    }

    std::vector<Creature*> open;
    for (auto const& entry : loose)
        if (!memberAreaStun(entry.second))
            open.insert(open.end(), entry.second.begin(), entry.second.end());

    std::sort(open.begin(), open.end(), [](Creature* a, Creature* b) { return a->GetGUID() < b->GetGUID(); });

    for (Creature* caster : open)
    {
        for (Player* member : members)
        {
            if (picked(member->GetGUID()) || holdsJob(member->GetGUID()) ||
                !member->IsWithinDistInMap(caster, ANUBARAK_INTERRUPT_RANGE) || CastingPast(member, caster) ||
                !AnubarakReadyInterrupt(member, caster))
                continue;

            state.strikes.push_back({caster->GetGUID(), member->GetGUID()});
            break;
        }
    }
}

bool HeldByTank(Creature* burrower, bool& stacked)
{
    Unit* victim = burrower->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    bool const held = holder && IsAnubarakTankPlayer(holder) && burrower->IsWithinMeleeRange(holder);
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
}

bool IsFocusableBurrower(Player* bot, AnubarakState const& state, Creature* burrower)
{
    if (!burrower || !burrower->IsAlive() || burrower->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
        return false;

    if (burrower->GetHealthPct() < ANUBARAK_FOCUS_OFF_FROST_PCT)
        return true;

    return BurrowerSettled(bot, state, burrower) && UnitOnPermafrost(burrower);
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

    ObjectGuid const holders[2] = {SideHolderGuid(state, 0), SideHolderGuid(state, 1)};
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
        int8 const onSide = victimGuid.IsEmpty()     ? -1
                            : victimGuid == holders[0] ? 0
                            : victimGuid == holders[1] ? 1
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
    ObjectGuid const guid = burrower->GetGUID();
    return state.lateLeft.count(guid) ||
           (state.swarm && state.waveLeave && AnubarakHeroic(bot) && !state.swarmBurrowers.count(guid));
}

Creature* SideFocus(Player* bot, AnubarakState& state, uint8 side)
{
    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, state);
    auto const onSide = [&](Creature* burrower)
    {
        auto const owner = burrower ? owners.find(burrower->GetGUID()) : owners.end();
        return owner != owners.end() && owner->second == side;
    };

    Creature* best = nullptr;
    for (Creature* burrower : ResolveAlive(bot, state.burrowers))
    {
        if (!onSide(burrower) || LeftToSideTank(bot, state, burrower) || !IsFocusableBurrower(bot, state, burrower))
            continue;

        float const pct = burrower->GetHealthPct();
        if (!best || pct < best->GetHealthPct() ||
            (!(best->GetHealthPct() < pct) && burrower->GetGUID() < best->GetGUID()))
            best = burrower;
    }

    RaidObs::ObsValue<ObjectGuid>& latch = side == 0 ? state.focus0 : state.focus1;
    Creature* latched = ResolveCreature(bot, latch.Get());
    if (onSide(latched) && IsFocusableBurrower(bot, state, latched))
        return latched;

    latch = best ? best->GetGUID() : ObjectGuid::Empty;
    return best;
}

namespace
{
void TrackSideMelee(Player* bot, AnubarakState& state)
{
    uint32 const now = getMSTime();
    if (state.sideMeleeMemoValid && state.sideMeleeMemoMs == now)
        return;

    state.sideMeleeMemoValid = true;
    state.sideMeleeMemoMs = now;

    bool any[2] = {false, false};
    bool held[2] = {false, false};
    if (state.phaseValue == AnubarakPhase::Submerged && AnubarakHeroic(bot))
    {
        std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, state);
        for (Creature* burrower : ResolveAlive(bot, state.burrowers))
        {
            auto const owner = owners.find(burrower->GetGUID());
            if (owner == owners.end())
                continue;

            uint8 const side = owner->second;
            Unit* victim = burrower->GetVictim();
            any[side] = true;
            held[side] = held[side] || (victim && !burrower->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) &&
                                        victim->GetGUID() == SideHolderGuid(state, side));
        }
    }

    std::unordered_set<ObjectGuid> duty;
    for (uint8 side = 0; side < 2; ++side)
    {
        state.sideMeleeOn[side] = any[side] && (state.sideMeleeOn[side] || held[side]);
        if (!state.sideMeleeOn[side])
            continue;

        std::vector<Player*> melee;
        for (auto const& [guid, served] : state.dpsSide)
        {
            Player* member = served == static_cast<uint32>(side) ? ObjectAccessor::GetPlayer(*bot, guid) : nullptr;
            if (member && member->IsAlive() && PlayerbotAI::IsMelee(member))
                melee.push_back(member);
        }

        std::sort(melee.begin(), melee.end(), [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); });
        for (size_t i = 0; i < melee.size() && i < ANUBARAK_SIDE_MELEE_PER_SIDE; ++i)
            duty.insert(melee[i]->GetGUID());
    }

    std::vector<ObjectGuid> gone;
    for (ObjectGuid const& guid : state.sideMelee)
        if (!duty.count(guid))
            gone.push_back(guid);

    for (ObjectGuid const& guid : gone)
        state.sideMelee.erase(guid);

    for (ObjectGuid const& guid : duty)
        state.sideMelee.insert(guid);
}
}

void RefreshDpsFocus(Player* bot, AnubarakState& state)
{
    SideFocus(bot, state, 0);
    SideFocus(bot, state, 1);
    DpsSide(bot, state);
    TrackSideMelee(bot, state);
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

int32 AnubarakStrikeStopInMs(Creature* burrower)
{
    Spell* cast = burrower ? burrower->FindCurrentSpellBySpellId(SPELL_SHADOW_STRIKE) : nullptr;
    if (!cast || cast->GetCastTime() <= ANUBARAK_STRIKE_STOP_LEAD_MS)
        return 0;

    return std::max(0, cast->GetCastTimeRemaining() - ANUBARAK_STRIKE_STOP_LEAD_MS);
}

Creature* GetAnubarakShadowStrikeDuty(Player* bot, char const** areaStun)
{
    return DutyCaster(bot, SPELL_SHADOW_STRIKE, "anub.interrupter", "anub.areastun", areaStun);
}

Creature* GetAnubarakSubmergeDuty(Player* bot, char const** areaStun)
{
    return DutyCaster(bot, SPELL_BURROWER_SUBMERGE, "anub.stunner", nullptr, areaStun);
}

bool AnubarakSideTankKeepsShockwave(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !AnubarakEngaged(botAI) || !AnubarakHeroic(bot) || GetAnubarakBurrowerTankSide(bot) < 0 ||
        IsAnubarakPickupTank(bot))
        return false;

    AnubarakPhase const phase = GetAnubarakPhase(botAI);
    return phase == AnubarakPhase::Surface || phase == AnubarakPhase::Swarm;
}

char const* AnubarakReadyInterrupt(Player* bot, Unit* target)
{
    if (!bot || !target)
        return nullptr;

    PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
    if (!botAI)
        return nullptr;

    bool const submerge = target->FindCurrentSpellBySpellId(SPELL_BURROWER_SUBMERGE) != nullptr;
    if (!submerge)
        for (char const* kick : ANUBARAK_KICKS)
            if (botAI->CanCastSpell(kick, target))
                return kick;

    for (char const* stun : ANUBARAK_STUNS)
    {
        float stop = 0.0f;
        if (botAI->CanCastSpell(stun, target) && (!submerge || AnubarakSpellInReach(botAI, bot, target, stun, stop)))
            return stun;
    }

    return nullptr;
}
}
