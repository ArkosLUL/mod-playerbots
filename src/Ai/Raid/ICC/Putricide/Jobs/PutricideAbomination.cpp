/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideAbomination.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Creature.h"
#include "GameObject.h"
#include "Group.h"
#include "GroupReference.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "PutricidePlague.h"
#include "PutricideTargets.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccPutricide
{
namespace
{
constexpr float DRINK_REACH = 2.0f;
constexpr float SPIT_RANGE = 45.0f;
constexpr float EAT_INSIDE = 1.5f;
constexpr uint32 EAT_ENERGY = 4;
constexpr uint32 PAIR_SPREAD_MS = 6000;
constexpr uint32 RISE_WAIT_MS = 3000;
constexpr float DRIVE_CLEAR = 1.0f;
constexpr float DRIVE_ARRIVED = 1.0f;
constexpr float DRIVE_RING_STEP = 2.0f;
constexpr float DRIVE_RING_MAX = 16.0f;
constexpr uint8 DRIVE_ANGLES = 16;
constexpr float SLASH_INSIDE = 1.0f;
constexpr float RESERVE_LEFTOVER = 5.0f;
constexpr float HALF_STACK = 0.25f;

bool NewestPair(PpState const& st, Puddle const& puddle)
{
    return getMSTimeDiff(puddle.bornMs, st.pairLandedMs) <= PAIR_SPREAD_MS;
}

bool MayEat(PpState const& st, Puddle const& puddle, bool overflows)
{
    if (puddle.guid == st.reserve.Get())
        return st.phase == 1 ? !st.reserveTrimmed : !overflows;

    return !overflows || NewestPair(st, puddle) || st.spentReserves.count(puddle.guid);
}

bool Edible(PpState const& st, Puddle const& puddle)
{
    bool const overflows = !st.abomination.IsEmpty() && st.abomEnergy + EAT_ENERGY > st.abomMaxEnergy;
    return MayEat(st, puddle, overflows);
}

bool BornLater(Puddle const& puddle, Puddle const& than)
{
    int32 const after = static_cast<int32>(puddle.bornMs - than.bornMs);
    return after > 0 || (after == 0 && than.guid < puddle.guid);
}

void UpdateReserve(PpState& st)
{
    auto const live = [&st](ObjectGuid guid)
    {
        return std::any_of(st.puddles.begin(), st.puddles.end(),
                           [guid](Puddle const& puddle) { return puddle.guid == guid; });
    };

    for (auto spent = st.spentReserves.begin(); spent != st.spentReserves.end();)
        spent = live(*spent) ? std::next(spent) : st.spentReserves.erase(spent);

    ObjectGuid reserve = st.reserve.Get();
    if (st.phase == 3 || !live(reserve))
        reserve.Clear();

    if (st.heroic && st.phase == 1 && st.gateSinceMs)
    {
        Puddle const* newest = nullptr;
        for (Puddle const& puddle : st.puddles)
            if (static_cast<int32>(puddle.bornMs - st.gateSinceMs) >= 0 && (!newest || BornLater(puddle, *newest)))
                newest = &puddle;

        if (newest && newest->guid != reserve)
        {
            if (!reserve.IsEmpty())
                st.spentReserves.insert(reserve);

            st.spentReserves.erase(newest->guid);
            reserve = newest->guid;
            st.reserveTrimmed = false;
        }
    }

    if (reserve.IsEmpty())
        st.reserveTrimmed = false;
    else if (st.phase == 1)
        for (Puddle const& puddle : st.puddles)
            if (puddle.guid == reserve && puddle.radius < RESERVE_LEFTOVER + HALF_STACK)
                st.reserveTrimmed = true;

    if (st.phase == 3)
        st.spentReserves.clear();

    st.reserve = reserve;
}

bool FreeOfPuddles(PpState const& st, Position const& at, Puddle const* eaten, float margin)
{
    for (Puddle const& puddle : st.puddles)
    {
        if (eaten && puddle.guid == eaten->guid)
            continue;

        float const dist = puddle.at.GetExactDist2d(at);
        if (dist < puddle.radius + PUDDLE_GROWTH + margin || (eaten && dist <= eaten->at.GetExactDist2d(at)))
            return false;
    }

    return true;
}

bool ClearDriveSpot(PpState const& st, Position const& centre, float reach, Position const& from, Puddle const* eaten,
                    Position& spot)
{
    bool found = false;
    float best = 0.0f;
    auto const consider = [&](float x, float y)
    {
        Position const at(x, y, centre.GetPositionZ());
        if (at.GetExactDist2d(ICC_PP_CENTER) > PP_KITE_RADIUS || !FreeOfPuddles(st, at, eaten, DRIVE_CLEAR))
            return;

        float const dist = from.GetExactDist2d(at);
        if (!found || dist < best)
        {
            found = true;
            best = dist;
            spot = at;
        }
    };

    consider(centre.GetPositionX(), centre.GetPositionY());
    for (float radius = std::min(DRIVE_RING_STEP, reach); radius <= reach; radius += DRIVE_RING_STEP)
        for (uint8 step = 0; step < DRIVE_ANGLES; ++step)
        {
            float const angle = 2.0f * PI_F * step / DRIVE_ANGLES;
            consider(centre.GetPositionX() + radius * std::cos(angle), centre.GetPositionY() + radius * std::sin(angle));
        }

    return found;
}

float OtherPuddleClearance(PpState const& st, Position const& at, Puddle const& eaten)
{
    float clearance = 2.0f * PP_KITE_RADIUS;
    for (Puddle const& puddle : st.puddles)
        if (puddle.guid != eaten.guid)
            clearance = std::min(clearance, puddle.at.GetExactDist2d(at) - puddle.radius);

    return clearance;
}

bool EatsMeal(PpState const& st, Position const& at, Puddle const& eaten, float inside)
{
    float const own = eaten.at.GetExactDist2d(at);
    return own <= inside && at.GetExactDist2d(ICC_PP_CENTER) <= PP_KITE_RADIUS &&
           std::none_of(st.puddles.begin(), st.puddles.end(), [&](Puddle const& puddle)
                        { return puddle.guid != eaten.guid && puddle.at.GetExactDist2d(at) <= own; });
}

Position LeastFouledMealSpot(PpState const& st, Puddle const& eaten, float inside, Position const& here)
{
    Position best = eaten.at;
    float bestClear = OtherPuddleClearance(st, best, eaten);
    float radius = 0.0f;
    do
    {
        radius = std::min(radius + DRIVE_RING_STEP, inside);
        for (uint8 step = 0; step < DRIVE_ANGLES; ++step)
        {
            float const angle = 2.0f * PI_F * step / DRIVE_ANGLES;
            Position const at(eaten.at.GetPositionX() + radius * std::cos(angle),
                              eaten.at.GetPositionY() + radius * std::sin(angle), eaten.at.GetPositionZ());
            float const clear = OtherPuddleClearance(st, at, eaten);
            if (clear > bestClear && EatsMeal(st, at, eaten, inside))
            {
                best = at;
                bestClear = clear;
            }
        }
    } while (radius < inside);

    if (EatsMeal(st, here, eaten, inside))
    {
        float const clear = OtherPuddleClearance(st, here, eaten);
        if (clear > 0.0f || clear >= bestClear - DRIVE_ARRIVED)
            return here;
    }

    return best;
}

bool LeavePuddles(PpState const& st, Creature* abo, PpAbomPlan& plan)
{
    Position const here = abo->GetPosition();
    if (FreeOfPuddles(st, here, nullptr, 0.0f) || !ClearDriveSpot(st, here, DRIVE_RING_MAX, here, nullptr, plan.spot))
        return false;

    plan.duty = PpAbomDuty::Leave;
    plan.walk = true;
    return true;
}

bool RisingTank(Player* member)
{
    return !member->IsAlive() && IsTankPlayer(member) &&
           (member->GetUInt32Value(PLAYER_SELF_RES_SPELL) || member->isResurrectRequested());
}

bool TankRising(PpState const& st, Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return false;

    uint32 const now = getMSTime();
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!IccSameInstance(bot, member) || !RisingTank(member))
            continue;

        auto const seen = st.risingSinceMs.find(member->GetGUID());
        if (seen == st.risingSinceMs.end() || getMSTimeDiff(seen->second, now) < RISE_WAIT_MS)
            return true;
    }

    return false;
}

bool DriverCandidate(Player* member, PpState const& st, Unit* victim)
{
    return IsDutyBot(member) && !PlayerbotAI::IsHeal(member) && member != victim &&
           !IsVictimOf(st.oozes, member->GetGUID()) && !IsVictimOf(st.clouds, member->GetGUID());
}

uint8 DriverRank(Player* member)
{
    if (IsTankPlayer(member))
        return PlayerbotAI::IsAssistTank(member) ? 0 : 1;

    if (PlayerbotAI::IsRanged(member))
        return 4;

    return IsTauntDps(member) ? 3 : 2;
}

bool RiderExits(PpState const& st, Player* bot, Creature* boss)
{
    if (st.passive || st.phase == 3 || !IsTankPlayer(bot))
        return false;

    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    if ((holder && IsTankPlayer(holder)) || TankRising(st, bot))
        return false;

    std::vector<Player*> const members = MembersOnMap(bot);
    return std::none_of(members.begin(), members.end(), [bot](Player* member)
                        { return member != bot && IsTankPlayer(member) && !RiddenAbomination(member); });
}

Unit* SlashInReach(PpState const& st, Player* bot, Creature* abo, Creature* boss, Unit* target)
{
    if (target && abo->IsWithinMeleeRange(target))
        return target;

    for (Creature* ooze : Resolve(bot, st.oozes))
        if (abo->IsWithinMeleeRange(ooze))
            return ooze;

    for (Creature* cloud : Resolve(bot, st.clouds))
        if (abo->IsWithinMeleeRange(cloud))
            return cloud;

    return !st.passive && !IsPpGateHolding(st) && abo->IsWithinMeleeRange(boss) ? boss : nullptr;
}
}

void UpdateRising(PpState& st, Player* bot, uint32 now)
{
    std::unordered_map<ObjectGuid, uint32> rising;
    if (Group* group = bot->GetGroup())
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        {
            Player* member = ref->GetSource();
            if (!IccSameInstance(bot, member) || !RisingTank(member))
                continue;

            auto const seen = st.risingSinceMs.find(member->GetGUID());
            rising[member->GetGUID()] = seen != st.risingSinceMs.end() ? seen->second : now;
        }

    st.risingSinceMs = std::move(rising);
}

void UpdateDriver(PpState& st, Creature* boss, std::vector<Player*> const& members)
{
    if (st.phase == 3)
    {
        st.driver = ObjectGuid::Empty;
        st.eating.Clear();
        return;
    }

    for (Player* member : members)
        if (IsDutyBot(member) && RiddenAbomination(member))
        {
            st.driver = member->GetGUID();
            return;
        }

    if (!st.abomination.IsEmpty())
    {
        st.driver = ObjectGuid::Empty;
        return;
    }

    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    ObjectGuid const current = st.driver.Get();
    if (!holder || !IsTankPlayer(holder))
    {
        auto const driver = std::find_if(members.begin(), members.end(),
                                         [current](Player* member) { return member->GetGUID() == current; });
        bool const keep = driver != members.end() && *driver != holder && (st.passive || !IsTankPlayer(*driver));
        st.driver = keep ? current : ObjectGuid::Empty;
        return;
    }

    for (Player* member : members)
        if (member->GetGUID() == current && DriverCandidate(member, st, victim))
        {
            st.driver = current;
            return;
        }

    Player* pick = nullptr;
    for (Player* member : members)
    {
        if (!DriverCandidate(member, st, victim))
            continue;

        auto const rank = [](Player* player) { return std::make_tuple(DriverRank(player), player->GetGUID()); };
        if (!pick || rank(member) < rank(pick))
            pick = member;
    }

    st.driver = pick ? pick->GetGUID() : ObjectGuid::Empty;
}

void UpdateEating(PpState& st)
{
    UpdateReserve(st);
    if (st.driver.Get().IsEmpty())
    {
        st.eating.Clear();
        return;
    }

    bool const kept = std::any_of(st.puddles.begin(), st.puddles.end(), [&st](Puddle const& puddle)
                                  { return puddle.guid == st.eating && Edible(st, puddle); });
    if (kept)
        return;

    st.eating.Clear();
    Puddle const* pick = nullptr;
    auto const rank = [&st](Puddle const& puddle)
    { return std::make_pair(puddle.radius, puddle.at.GetExactDist2d(st.spotPos) - puddle.radius); };
    for (Puddle const& puddle : st.puddles)
        if (Edible(st, puddle) && (!pick || rank(puddle) < rank(*pick)))
            pick = &puddle;

    if (pick)
        st.eating = pick->guid;
}

bool IsPpDriver(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return st && IsDutyBot(bot) && (RiddenAbomination(bot) || bot->GetGUID() == st->driver.Get());
}

bool IsPpDriving(PlayerbotAI* botAI) { return IsPpLive(botAI) && RiddenAbomination(botAI->GetBot()); }

bool GetPpAbomPlan(PlayerbotAI* botAI, PpAbomPlan& plan)
{
    Creature* boss = nullptr;
    PpState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    plan = PpAbomPlan();
    if (!st || !IsPpDriver(botAI))
        return false;

    Creature* abo = RiddenAbomination(bot);
    if (!abo)
    {
        if (st->phase == 3 || !st->abomination.IsEmpty())
            return false;

        GameObject* table = bot->FindNearestGameObject(GO_PP_DRINK_ME, 100.0f);
        if (!table || !table->isSpawned())
            return false;

        plan.duty = PpAbomDuty::Drink;
        plan.table = table;
        plan.spot = ICC_PP_DRINK_STAND;
        plan.walk = bot->GetExactDist2d(ICC_PP_DRINK_STAND) > DRINK_REACH;
        plan.cast = !plan.walk && !bot->HasAura(SPELL_PP_MUTATION_INIT);
        return true;
    }

    if (RiderExits(*st, bot, boss))
    {
        plan.duty = PpAbomDuty::Exit;
        plan.cast = true;
        return true;
    }

    AiObjectContext* context = botAI->GetAiObjectContext();
    uint32 const spitId = context->GetValue<uint32>("vehicle spell id", "Regurgitated Ooze")->Get();
    SpellInfo const* spit = spitId ? sSpellMgr->GetSpellInfo(spitId) : nullptr;
    if (spit && spit->PowerType == POWER_ENERGY)
    {
        int32 const cost = spit->CalcPowerCost(abo, spit->GetSchoolMask());
        int32 const energy = static_cast<int32>(abo->GetPower(POWER_ENERGY));
        uint32 const slowId = sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_REGURGITATED_OOZE, abo);
        Creature* cloud = nullptr;
        Creature* farCloud = nullptr;
        bool cloudCovered = false;
        bool cloudOpen = false;
        for (Add const& add : st->clouds)
        {
            Creature* unit = bot->GetMap()->GetCreature(add.guid);
            if (!unit || !unit->IsAlive() || !unit->IsInCombat())
                continue;

            if (Aura const* slow = unit->GetAura(slowId))
            {
                bool const covers = CloudSlowCovers(add, slow);
                cloudCovered = cloudCovered || covers;
                cloudOpen = cloudOpen || !covers;
                continue;
            }

            cloudOpen = true;
            if (CloudRepicking(add) || unit->HasAura(SPELL_PP_TEAR_GAS_CREATURE))
                continue;

            if (abo->GetExactDist(unit) <= SPIT_RANGE && abo->IsWithinLOSInMap(unit))
                cloud = cloud ? cloud : unit;
            else
                farCloud = farCloud ? farCloud : unit;
        }

        bool const spitHeld = energy >= cost && (cloudOpen || !cloudCovered);
        if (!abo->GetSpellHistory()->HasCooldown(spitId))
        {
            Creature* ooze = nullptr;
            for (Creature* unit : Resolve(bot, st->oozes))
                if (!ooze && !unit->HasAura(slowId) && abo->GetExactDist(unit) <= SPIT_RANGE &&
                    abo->IsWithinLOSInMap(unit))
                    ooze = unit;

            bool const oozeHeld =
                st->heroic && (st->phase == 1 || st->gate.Get() != PpGate::Off ||
                               (st->phase == 2 && (st->passive || !st->resumedMs || !st->backInMeleeMs)));
            Unit* pick = cloud && energy >= cost ? cloud : nullptr;
            if (!pick && ooze && !oozeHeld && (energy >= 2 * cost || (!spitHeld && energy >= cost)))
                pick = ooze;

            if (pick)
            {
                plan.duty = PpAbomDuty::Spit;
                plan.target = pick;
                plan.cast = true;
                return true;
            }

            if (farCloud && energy >= cost)
            {
                plan.duty = PpAbomDuty::Close;
                plan.target = farCloud;
                plan.spot = farCloud->GetPosition();
                plan.walk = true;
                return true;
            }
        }
    }

    Unit* target = KillPick(bot, st->oozes);
    if (!target)
        target = KillPick(bot, st->clouds);
    if (!target && !st->passive && !IsPpGateHolding(*st))
        target = boss;

    uint32 const slashId = context->GetValue<uint32>("vehicle spell id", "Mutated Slash")->Get();
    bool const slashReady = slashId && !abo->GetSpellHistory()->HasCooldown(slashId);
    bool const passing = IsCarrier(*st, bot) && PassDue(bot, boss);
    bool const overflows = abo->GetPower(POWER_ENERGY) + EAT_ENERGY > abo->GetMaxPower(POWER_ENERGY);
    for (Puddle const& puddle : st->puddles)
    {
        if (passing || puddle.guid != st->eating || !MayEat(*st, puddle, overflows))
            continue;

        Creature* unit = bot->GetMap()->GetCreature(puddle.guid);
        if (!unit || !unit->IsAlive())
            break;

        uint32 const eatId = context->GetValue<uint32>("vehicle spell id", "Eat Ooze")->Get();
        float const inside = std::max(1.0f, puddle.radius - EAT_INSIDE);
        Position const here = abo->GetPosition();
        float const reach = target ? std::max(1.0f, abo->GetMeleeRange(target) - SLASH_INSIDE) : 0.0f;
        Position byTarget;
        bool const both = target && ClearDriveSpot(*st, puddle.at, inside, target->GetPosition(), &puddle, byTarget) &&
                          byTarget.GetExactDist2d(target) <= reach;
        bool const settled = here.GetExactDist2d(puddle.at) <= inside && FreeOfPuddles(*st, here, &puddle, 0.0f);
        plan.duty = st->phase == 1 && puddle.guid == st->reserve.Get() ? PpAbomDuty::Trim : PpAbomDuty::Eat;
        plan.target = unit;
        if (settled && (!both || here.GetExactDist2d(target) <= reach))
            plan.spot = here;
        else if (both)
        {
            plan.spot = byTarget;
            plan.walk = here.GetExactDist2d(byTarget) > DRIVE_ARRIVED;
        }
        else if (ClearDriveSpot(*st, puddle.at, inside, here, &puddle, plan.spot))
            plan.walk = here.GetExactDist2d(plan.spot) > DRIVE_ARRIVED;
        else
        {
            plan.spot = LeastFouledMealSpot(*st, puddle, inside, here);
            plan.walk = here.GetExactDist2d(plan.spot) > DRIVE_ARRIVED;
        }

        plan.cast = eatId && !abo->GetSpellHistory()->HasCooldown(eatId) &&
                    abo->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_SLIME_PUDDLE, abo));
        plan.slash = slashReady ? SlashInReach(*st, bot, abo, boss, target) : nullptr;
        return true;
    }

    if (!target)
        return LeavePuddles(*st, abo, plan);

    Position const here = abo->GetPosition();
    bool const inReach = abo->IsWithinMeleeRange(target);
    float const reach = std::max(1.0f, abo->GetMeleeRange(target) - SLASH_INSIDE);
    plan.duty = PpAbomDuty::Slash;
    plan.target = target;
    if (inReach && FreeOfPuddles(*st, here, nullptr, 0.0f))
        plan.spot = here;
    else if (ClearDriveSpot(*st, target->GetPosition(), reach, here, nullptr, plan.spot) ||
             ClearDriveSpot(*st, target->GetPosition(), DRIVE_RING_MAX, target->GetPosition(), nullptr, plan.spot))
        plan.walk = here.GetExactDist2d(plan.spot) > DRIVE_ARRIVED;
    else
    {
        plan.spot = target->GetPosition();
        plan.walk = !inReach;
    }

    plan.cast = !plan.walk && inReach && slashId && !abo->GetSpellHistory()->HasCooldown(slashId);
    return true;
}

char const* PpAbomDutyName(PpAbomDuty duty)
{
    switch (duty)
    {
        case PpAbomDuty::Drink:
            return "drink";
        case PpAbomDuty::Spit:
            return "spit";
        case PpAbomDuty::Eat:
            return "eat";
        case PpAbomDuty::Trim:
            return "trim";
        case PpAbomDuty::Slash:
            return "slash";
        case PpAbomDuty::Exit:
            return "exit";
        case PpAbomDuty::Close:
            return "close";
        case PpAbomDuty::Leave:
            return "leave";
        default:
            return "none";
    }
}
}
