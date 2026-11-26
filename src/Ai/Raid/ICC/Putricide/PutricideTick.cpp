/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideState.h"

#include <algorithm>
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
#include "PutricidePlague.h"
#include "PutricideStack.h"
#include "PutricideStands.h"
#include "PutricideStateWrite.h"
#include "PutricideTanks.h"
#include "PutricideTargets.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "SpellAuras.h"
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

bool IsHeroic(Player* bot)
{
    Difficulty const difficulty = GetRaidMapDifficulty(bot);
    return difficulty == RAID_DIFFICULTY_10MAN_HEROIC || difficulty == RAID_DIFFICULTY_25MAN_HEROIC;
}

std::string DescribeGuid(Unit* unit) { return unit ? RaidObs::DescribeAssignment(unit->GetGUID()) : "none"; }

void Scan(PpState& st, Player* bot, Creature* boss, uint32 now)
{
    if (st.scanned && getMSTimeDiff(st.scanMs, now) < SCAN_MS)
        return;

    st.scanned = true;
    st.scanMs = now;
    st.phase = PhaseOf(boss);
    st.passive = boss->GetReactState() == REACT_PASSIVE;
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

    uint32 const adhesive = sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_ADHESIVE, boss);
    uint32 const bloat = sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_GASEOUS_BLOAT, boss);
    uint32 const mutated = sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_MUTATED_PLAGUE, boss);
    uint32 const unbound = sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_UNBOUND_PLAGUE, boss);
    uint32 const sickness = sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_PLAGUE_SICKNESS, boss);
    bool const heroic = IsHeroic(bot);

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

    for (Creature* ooze : IccGetCreaturesByEntries(boss, {NPC_PP_VOLATILE_OOZE}, SCAN_RANGE))
    {
        auto const hit = victims.find(ooze->GetGUID());
        st.oozes.push_back({ooze->GetGUID(), hit != victims.end() ? hit->second.first : ObjectGuid::Empty, 0});
    }

    for (Creature* cloud : IccGetCreaturesByEntries(boss, {NPC_PP_GAS_CLOUD}, SCAN_RANGE))
    {
        auto const hit = victims.find(cloud->GetGUID());
        Add add{cloud->GetGUID(), ObjectGuid::Empty, 0};
        if (hit != victims.end())
        {
            add.victim = hit->second.first;
            add.stacks = hit->second.second;
        }

        st.clouds.push_back(add);
    }

    for (Creature* puddle : IccGetCreaturesByEntries(boss, {NPC_PP_PUDDLE}, SCAN_RANGE))
        st.puddles.push_back(
            {puddle->GetGUID(), puddle->GetPosition(), PP_PUDDLE_SCALE_RADIUS * puddle->GetObjectScale()});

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
        st.abomination = abo->GetGUID();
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
    UpdateSpot(st, boss);
    AssignSlots(st, members, now);
    UpdateDriver(st, boss, members);
    UpdateEating(st);
    UpdateReceivers(st, boss, members);
    UpdateHolder(st, boss, now);
    UpdateRings(st, boss);
}

void NoteDuties(PpState const& st, PlayerbotAI* botAI)
{
    if (!RaidObs::Active())
        return;

    Player* bot = botAI->GetBot();
    if (bot->GetGUID() == st.driver.Get() || RiddenAbomination(bot))
    {
        PpAbomPlan plan;
        GetPpAbomPlan(botAI, plan);
        NoteDerived(bot, "pp.abom",
                    plan.target ? std::string(PpAbomDutyName(plan.duty)) + " " + DescribeGuid(plan.target)
                                : PpAbomDutyName(plan.duty));
    }

    Player* victim = StackDuty(st, bot) ? StackVictim(st, bot) : nullptr;
    NoteDerived(bot, "pp.stack", DescribeGuid(victim));

    Position spot;
    char const* branch = IsCarrier(st, bot) ? "hold" : "none";
    GetPpPlagueWalk(botAI, spot, branch);
    NoteDerived(bot, "pp.plague", branch);
}
}

void TickPpEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    Creature* putricide = PutricideUnit(bot);
    if (!putricide || !putricide->IsAlive() || !putricide->IsInCombat())
    {
        if (ppStates.Find(bot->GetInstanceId()))
            ppStates.Reset(bot->GetInstanceId());
        return;
    }

    Creature* boss = GetPpBoss(botAI);
    if (!boss)
        return;

    PpState& st = ppStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    IccPutricidePhase(bot, boss);
    Scan(st, bot, boss, now);
    RefreshDuties(st, bot, boss, now);
    UpdateBrake(st, bot, boss);
    UpdateStand(st, bot, boss);
    CallHumanTank(st, bot, boss, now);
    NoteDuties(st, botAI);
}
}
