/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideState.h"

#include <algorithm>
#include <iterator>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Creature.h"
#include "ICCData.h"
#include "ICCScripts.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "PutricideAbomination.h"
#include "PutricideCovers.h"
#include "PutricideDodge.h"
#include "PutricideHeals.h"
#include "PutricideKite.h"
#include "PutricidePlague.h"
#include "PutricideStack.h"
#include "PutricideStands.h"
#include "PutricideStateWrite.h"
#include "PutricideTanks.h"
#include "PutricideTargets.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "Timer.h"

namespace IccPutricide
{
namespace
{
constexpr float SCAN_RANGE = 110.0f;
constexpr uint32 SCAN_MS = 200;
constexpr uint32 DUTY_REFRESH_MS = 200;
constexpr uint32 BOMB_LIFETIME_MS = 10000;
constexpr float GOO_SPEED = 6.0f;
constexpr uint32 GOO_GRACE_MS = 400;
constexpr uint32 GOO_RETENTION_MS = 16000;
constexpr uint32 EXPERIMENT_SEEN_MS = 5000;
constexpr uint32 RESUME_WALK_CAP_MS = 10000;
constexpr uint32 ADD_KILL_MIN_MS = 5000;
constexpr uint32 BOSS_LOSS_WINDOW_MS = 20000;
constexpr int32 CLOUD_HIT_MS = 1500;

using IcecrownHelpers::IsHeroic;
using IcecrownHelpers::DescribeGuid;

int32 BloatElapsedMs(Creature* cloud, uint32 bloat)
{
    for (CurrentSpellTypes slot : {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL})
    {
        Spell* cast = cloud->GetCurrentSpell(slot);
        if (cast && cast->getState() == SPELL_STATE_PREPARING && cast->GetSpellInfo()->Id == bloat)
            return cast->GetCastTime() - cast->GetCastTimeRemaining();
    }

    return 0;
}

void TrackAddKills(PpState& st, std::vector<Creature*> const& adds, uint32 now)
{
    for (Creature* add : adds)
        st.addSeen.emplace(add->GetGUID(), AddSeen{now, add->GetMaxHealth()});

    for (auto seen = st.addSeen.begin(); seen != st.addSeen.end();)
    {
        ObjectGuid const guid = seen->first;
        if (std::any_of(adds.begin(), adds.end(), [guid](Creature* add) { return add->GetGUID() == guid; }))
        {
            ++seen;
            continue;
        }

        uint32 const lived = getMSTimeDiff(seen->second.sinceMs, now);
        if (lived >= ADD_KILL_MIN_MS)
            st.addKillPerMs = static_cast<float>(seen->second.maxHealth) / static_cast<float>(lived);

        seen = st.addSeen.erase(seen);
    }
}

void TrackBossLoss(PpState& st, uint32 health, uint32 now)
{
    if (st.bossHealthMs && st.raidOnHim && health <= st.bossHealth)
    {
        HealthLoss const loss{getMSTimeDiff(st.bossHealthMs, now), st.bossHealth - health};
        st.bossLoss.push_back(loss);
        st.bossLossMs += loss.ms;
        st.bossLossHp += loss.lost;
        while (st.bossLossMs > BOSS_LOSS_WINDOW_MS && st.bossLoss.size() > 1)
        {
            st.bossLossMs -= st.bossLoss.front().ms;
            st.bossLossHp -= st.bossLoss.front().lost;
            st.bossLoss.pop_front();
        }
    }

    st.bossHealth = health;
    st.bossHealthMs = now;
}

void Scan(PpState& st, Player* bot, Creature* boss, uint32 now)
{
    if (st.scanned && getMSTimeDiff(st.scanMs, now) < SCAN_MS)
        return;

    st.scanned = true;
    st.scanMs = now;
    st.heroic = IsHeroic(bot);
    st.phase = std::max(st.phase, PhaseOf(boss));
    bool const passive = boss->GetReactState() == REACT_PASSIVE;
    if (st.passive && !passive)
        st.resumedMs = now;

    st.passive = passive;
    Unit* victim = boss->GetVictim();
    if (passive)
        st.backInMeleeMs = 0;
    else if (!st.backInMeleeMs && ((victim && boss->IsWithinMeleeRange(victim)) ||
                                   (st.resumedMs && getMSTimeDiff(st.resumedMs, now) >= RESUME_WALK_CAP_MS)))
        st.backInMeleeMs = now;
    st.healthPct = boss->GetHealthPct();
    st.bossMaxHealth = boss->GetMaxHealth();
    TrackBossLoss(st, boss->GetHealth(), now);
    if (!st.engageMs)
        st.engageMs = now;
    if (st.phase == 2 && !st.phase2Ms)
        st.phase2Ms = now;

    Spell const* cast = boss->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (cast && cast->GetSpellInfo()->Id == sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_UNSTABLE_EXPERIMENT, boss) &&
        (!st.experimentMs || getMSTimeDiff(st.experimentMs, now) > EXPERIMENT_SEEN_MS))
        st.experimentMs = now;

    st.oozes.clear();
    st.clouds.clear();
    st.puddles.clear();
    st.bombs.clear();
    st.goo.clear();
    st.carriers.clear();
    st.sick.clear();
    st.mutated.clear();
    st.sinceAppMs = -1;
    st.abomination.Clear();
    st.abomEnergy = 0;
    st.abomMaxEnergy = 0;

    uint32 const adhesive = sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_ADHESIVE, boss);
    uint32 const bloat = sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_GASEOUS_BLOAT, boss);
    uint32 const mutated = sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_MUTATED_PLAGUE, boss);
    uint32 const unbound = sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_UNBOUND_PLAGUE, boss);
    uint32 const sickness = sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_PLAGUE_SICKNESS, boss);
    bool const heroic = st.heroic;

    std::unordered_map<ObjectGuid, std::pair<ObjectGuid, uint8>> victims;
    for (Player* member : MembersOnMap(bot))
    {
        ObjectGuid const guid = member->GetGUID();
        if (Aura const* aura = member->GetAura(adhesive))
            victims[aura->GetCasterGUID()] = {guid, 0};
        if (Aura const* aura = member->GetAura(bloat))
            victims[aura->GetCasterGUID()] = {guid, aura->GetStackAmount()};

        if (Aura const* aura = member->GetAura(mutated, boss->GetGUID()))
        {
            st.mutated[guid] = aura->GetStackAmount();
            int32 const since = aura->GetMaxDuration() - aura->GetDuration();
            st.sinceAppMs = st.sinceAppMs < 0 ? since : std::min(st.sinceAppMs, since);
        }

        if (!heroic)
            continue;

        if (member->HasAura(unbound))
            st.carriers.push_back(guid);
        if (member->HasAura(sickness) || member->HasAura(SPELL_PP_BOUNCE_PROTECTION))
            st.sick.insert(guid);
    }

    std::vector<Creature*> const oozes = IccGetCreaturesByEntries(boss, {NPC_PP_VOLATILE_OOZE}, SCAN_RANGE);
    std::vector<Creature*> const clouds = IccGetCreaturesByEntries(boss, {NPC_PP_GAS_CLOUD}, SCAN_RANGE);
    std::vector<Creature*> adds(oozes);
    adds.insert(adds.end(), clouds.begin(), clouds.end());
    TrackAddKills(st, adds, now);

    for (Creature* ooze : oozes)
    {
        auto const hit = victims.find(ooze->GetGUID());
        st.oozes.push_back({ooze->GetGUID(), hit != victims.end() ? hit->second.first : ObjectGuid::Empty, 0});
    }

    for (Creature* cloud : clouds)
    {
        auto const hit = victims.find(cloud->GetGUID());
        Add add{cloud->GetGUID(), ObjectGuid::Empty, 0};
        if (hit != victims.end())
        {
            add.victim = hit->second.first;
            add.stacks = hit->second.second;
            st.pickedClouds.insert(add.guid);
        }
        else if (!st.pickedClouds.count(add.guid))
            add.hitLeftMs = std::max(0, CLOUD_HIT_MS - BloatElapsedMs(cloud, bloat));

        st.clouds.push_back(add);
    }

    for (auto dir = st.kiteDir.begin(); dir != st.kiteDir.end();)
        dir = IsVictimOf(st.clouds, dir->first) ? std::next(dir) : st.kiteDir.erase(dir);

    for (auto spit = st.spitLandsMs.begin(); spit != st.spitLandsMs.end();)
    {
        ObjectGuid const cloud = spit->first;
        bool const live =
            std::any_of(st.clouds.begin(), st.clouds.end(), [cloud](Add const& add) { return add.guid == cloud; });
        spit = live && static_cast<int32>(spit->second - now) > 0 ? std::next(spit) : st.spitLandsMs.erase(spit);
    }

    std::unordered_map<ObjectGuid, uint32> puddleBornMs;
    for (Creature* puddle : IccGetCreaturesByEntries(boss, {NPC_PP_PUDDLE}, SCAN_RANGE))
    {
        auto const seen = st.puddleBornMs.find(puddle->GetGUID());
        uint32 const bornMs = seen != st.puddleBornMs.end() ? seen->second : now;
        if (seen == st.puddleBornMs.end())
            st.pairLandedMs = now;

        puddleBornMs[puddle->GetGUID()] = bornMs;
        st.puddles.push_back(
            {puddle->GetGUID(), puddle->GetPosition(), PP_PUDDLE_SCALE_RADIUS * puddle->GetObjectScale(), bornMs});
    }
    st.puddleBornMs = std::move(puddleBornMs);

    for (Creature* bomb : IccGetCreaturesByEntries(boss, {NPC_PP_GAS_BOMB}, SCAN_RANGE))
    {
        TempSummon* summon = bomb->ToTempSummon();
        uint32 const timer = summon ? summon->GetTimer() : BOMB_LIFETIME_MS;
        st.bombs.push_back({bomb->GetPosition(), timer < BOMB_LIFETIME_MS ? BOMB_LIFETIME_MS - timer : 0});
    }

    uint32 const instanceId = bot->GetInstanceId();
    st.gooOrigins.erase(std::remove_if(st.gooOrigins.begin(), st.gooOrigins.end(), [now](GooOrigin const& origin)
                                       { return getMSTimeDiff(origin.castMs, now) > GOO_RETENTION_MS; }),
                        st.gooOrigins.end());
    if (!IcecrownHelpers::ActiveGooPositions(instanceId, GOO_RETENTION_MS).empty())
        for (IcecrownHelpers::MalleableGooImpact const& impact : IcecrownHelpers::IccState(instanceId).malleableGoo)
        {
            if (getMSTimeDiff(impact.castTime, now) > GOO_RETENTION_MS)
                continue;

            auto origin = std::find_if(st.gooOrigins.begin(), st.gooOrigins.end(),
                                       [&impact](GooOrigin const& seen)
                                       {
                                           return seen.castMs == impact.castTime &&
                                                  seen.at.GetExactDist2d(impact.position) < 0.1f;
                                       });
            if (origin == st.gooOrigins.end())
                origin = st.gooOrigins.insert(st.gooOrigins.end(),
                                              {impact.castTime, impact.position, boss->GetPosition()});

            uint32 const flightMs =
                static_cast<uint32>(origin->from.GetExactDist2d(impact.position) / GOO_SPEED * 1000.0f);
            uint32 const landsMs = impact.castTime + flightMs + GOO_GRACE_MS;
            if (static_cast<int32>(landsMs - now) > 0)
                st.goo.push_back({impact.position, landsMs});
        }

    for (Creature* abo : IccGetCreaturesByEntries(boss, {NPC_PP_ABOMINATION_10, NPC_PP_ABOMINATION_25}, SCAN_RANGE))
    {
        st.abomination = abo->GetGUID();
        st.abomEnergy = abo->GetPower(POWER_ENERGY);
        st.abomMaxEnergy = abo->GetMaxPower(POWER_ENERGY);
    }
}

void WakeDuties(PpState const& st, std::vector<Player*> const& members)
{
    for (Player* member : members)
    {
        if (IsSlotHealer(st, member) && InEruptionReach(st, member))
            WakeFromCast(member, 0);

        ObjectGuid const guid = member->GetGUID();
        bool const kiter = IsVictimOf(st.clouds, guid);
        if (!IsDutyBot(member) || (!kiter && !IsVictimOf(st.oozes, guid)))
            continue;

        PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
        Position toward;
        if (memberAI && (kiter || GetPpFeignSpell(memberAI) || GetPpVictimBlink(memberAI, toward)))
            WakeFromCast(member, kiter ? PpKiterCastSlackMs(st, member) : 0);
    }
}

void RefreshDuties(PpState& st, Player* bot, Creature* boss, uint32 now)
{
    if (st.dutiesRan && getMSTimeDiff(st.dutyMs, now) < DUTY_REFRESH_MS)
        return;

    st.dutiesRan = true;
    st.dutyMs = now;
    if (st.phase == 3 && !st.phase3Ms)
        st.phase3Ms = now;

    std::vector<Player*> const members = MembersOnMap(bot);
    UpdateGate(st, IsHeroic(bot), now);
    UpdateHolder(st, boss, now);
    UpdateWaiter(st, members);
    UpdateSpot(st, boss, now);
    UpdateSlotHealers(st, members);
    AssignSlots(st, members, now);
    UpdateRising(st, bot, now);
    UpdateDriver(st, boss, members);
    UpdateEating(st);
    UpdateRejuver(st, members);
    UpdateStoners(st, members);
    UpdateReceivers(st, boss, members);
    UpdateCovers(st, boss, members);
    UpdateRings(st, boss);
    WakeDuties(st, members);
}

void NoteDuties(PpState const& st, PlayerbotAI* botAI)
{
    if (!RaidObs::Active())
        return;

    Player* bot = botAI->GetBot();
    NoteDerived(bot, "pp.phase", std::to_string(st.phase));
    if (bot->GetGUID() == st.driver.Get() || RiddenAbomination(bot))
    {
        PpAbomPlan plan;
        GetPpAbomPlan(botAI, plan);
        char const* duty = PpAbomDutyName(plan.duty);
        NoteDerived(bot, "pp.abom", plan.target ? std::string(duty) + " " + DescribeGuid(plan.target) : duty);
    }

    Player* victim = StackDuty(st, bot) ? StackVictim(st, bot) : nullptr;
    NoteDerived(bot, "pp.stack", !victim && PreStacking(st, bot) ? std::string("pre") : DescribeGuid(victim));
    if (bot->getClass() == CLASS_HUNTER || bot->getClass() == CLASS_WARLOCK)
        NoteDerived(bot, "pp.pet", DescribeGuid(GetPpPetShare(botAI)));
    if (bot->getClass() == CLASS_WARLOCK)
        NoteDerived(bot, "pp.circle", HasPpCircle(bot) ? "1" : "0");
    if (IcecrownHelpers::IsHealer(bot))
        NoteDerived(bot, "pp.healfirst", DescribeGuid(GetPpHealFirst(botAI)));

    Position spot;
    char const* branch = IsCarrier(st, bot) ? (PlagueBounces(st) ? "bounce" : "hold") : "none";
    GetPpPlagueWalk(botAI, spot, branch);
    NoteDerived(bot, "pp.plague", branch);
}
}

void TickPpEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    Creature* boss = GetPpBoss(botAI);
    if (!boss)
        return;

    PpState& st = ppStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    Scan(st, bot, boss, now);
    RefreshDuties(st, bot, boss, now);
    UpdateBrake(st, bot, boss);
    UpdateStay(st, bot);
    UpdateStand(st, bot, boss);
    CallHumanTank(st, bot, boss, now);
    NoteDuties(st, botAI);
}

void ResetPpEncounter(PlayerbotAI* botAI) { ppStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
