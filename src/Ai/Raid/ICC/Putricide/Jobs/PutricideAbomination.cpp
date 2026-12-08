/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideAbomination.h"

#include <algorithm>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "GameObject.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "PutricidePlague.h"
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
constexpr float CROWD_REACH = 22.0f;
constexpr int32 HEROIC_HOLD_PCT = 85;
constexpr uint32 PASSIVE_GRACE_MS = 2000;

bool HeroicRideHeld(PpState const& st, Player* bot, Creature* boss)
{
    if (!IcecrownHelpers::IsHeroic(bot))
        return false;

    if (st.phase == 1)
        return !boss->HealthAbovePct(HEROIC_HOLD_PCT);

    // he turns passive only on the first hit after 80%, so a scan can read phase 2 before that
    return st.phase == 2 && (st.passive || getMSTimeDiff(st.phase2Ms, getMSTime()) < PASSIVE_GRACE_MS);
}

bool PuddleCrowds(PpState const& st)
{
    return std::any_of(st.puddles.begin(), st.puddles.end(), [&st](Puddle const& puddle)
                       { return puddle.at.GetExactDist2d(st.spotPos) - puddle.radius <= CROWD_REACH; });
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
    if (holder && IsTankPlayer(holder))
        return false;

    std::vector<Player*> const members = MembersOnMap(bot);
    return std::none_of(members.begin(), members.end(), [bot](Player* member)
                        { return member != bot && IsTankPlayer(member) && !RiddenAbomination(member); });
}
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

    if (!st.abomination.IsEmpty() || !PuddleCrowds(st))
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
    if (st.driver.Get().IsEmpty())
    {
        st.eating.Clear();
        return;
    }

    bool const alive = std::any_of(st.puddles.begin(), st.puddles.end(),
                                   [&st](Puddle const& puddle) { return puddle.guid == st.eating; });
    if (alive)
        return;

    st.eating.Clear();
    float best = 0.0f;
    for (Puddle const& puddle : st.puddles)
    {
        float const crowd = puddle.at.GetExactDist2d(st.spotPos) - puddle.radius;
        if (st.eating.IsEmpty() || crowd < best)
        {
            st.eating = puddle.guid;
            best = crowd;
        }
    }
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
    bool spitHeld = false;
    bool spitInFlight = false;
    if (spit && spit->PowerType == POWER_ENERGY)
    {
        int32 const cost = spit->CalcPowerCost(abo, spit->GetSchoolMask());
        int32 const energy = static_cast<int32>(abo->GetPower(POWER_ENERGY));
        uint32 const slowId = sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_REGURGITATED_OOZE, abo);
        Creature* cloud = nullptr;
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
            if (!cloud && !CloudRepicking(add) && !unit->HasAura(SPELL_PP_TEAR_GAS_CREATURE) &&
                abo->GetExactDist(unit) <= SPIT_RANGE && abo->IsWithinLOSInMap(unit))
                cloud = unit;
        }

        spitHeld = energy >= cost && (cloudOpen || !cloudCovered);
        spitInFlight = abo->GetSpellHistory()->HasCooldown(spitId);
        if (!spitInFlight)
        {
            Creature* ooze = nullptr;
            for (Creature* unit : Resolve(bot, st->oozes))
                if (!ooze && !unit->HasAura(slowId) && abo->GetExactDist(unit) <= SPIT_RANGE &&
                    abo->IsWithinLOSInMap(unit))
                    ooze = unit;

            bool const cloudsOnly = st->phase == 1 && IcecrownHelpers::IsHeroic(bot);
            Unit* pick = cloud && energy >= cost ? cloud : nullptr;
            if (!pick && ooze && !cloudsOnly && (energy >= 2 * cost || (!spitHeld && energy >= cost)))
                pick = ooze;

            if (pick)
            {
                plan.duty = PpAbomDuty::Spit;
                plan.target = pick;
                plan.cast = true;
                return true;
            }
        }
    }

    // exiting dismisses the abomination, which cancels a spit still in flight
    if (st->puddles.empty() && !spitHeld && !spitInFlight && !HeroicRideHeld(*st, bot, boss))
    {
        plan.duty = PpAbomDuty::Exit;
        plan.cast = true;
        return true;
    }

    bool const passing = IsCarrier(*st, bot) && PassDue(bot, boss);
    for (Puddle const& puddle : st->puddles)
    {
        if (passing || puddle.guid != st->eating)
            continue;

        Creature* unit = bot->GetMap()->GetCreature(puddle.guid);
        if (!unit || !unit->IsAlive())
            break;

        uint32 const eatId = context->GetValue<uint32>("vehicle spell id", "Eat Ooze")->Get();
        float const inside = std::max(1.0f, puddle.radius - EAT_INSIDE);
        plan.duty = PpAbomDuty::Eat;
        plan.target = unit;
        plan.spot = puddle.at;
        plan.walk = abo->GetExactDist2d(puddle.at) > inside;
        plan.cast = eatId && !abo->GetSpellHistory()->HasCooldown(eatId) &&
                    abo->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_SLIME_PUDDLE, abo));
        return true;
    }

    Unit* target = KillPick(bot, st->oozes);
    if (!target)
        target = KillPick(bot, st->clouds);
    if (!target && !st->passive)
        target = boss;
    if (!target)
        return false;

    uint32 const slashId = context->GetValue<uint32>("vehicle spell id", "Mutated Slash")->Get();
    plan.duty = PpAbomDuty::Slash;
    plan.target = target;
    plan.spot = target->GetPosition();
    plan.walk = !abo->IsWithinMeleeRange(target);
    plan.cast = !plan.walk && slashId && !abo->GetSpellHistory()->HasCooldown(slashId);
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
        case PpAbomDuty::Slash:
            return "slash";
        case PpAbomDuty::Exit:
            return "exit";
        default:
            return "none";
    }
}
}
