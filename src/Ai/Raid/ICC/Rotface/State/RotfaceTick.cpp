/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceState.h"

#include <algorithm>
#include <string>
#include <vector>

#include "Creature.h"
#include "ICCData.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "RotfaceCarriers.h"
#include "RotfaceCures.h"
#include "RotfaceDefensives.h"
#include "RotfaceKite.h"
#include "RotfacePlaces.h"
#include "RotfaceRaidCooldowns.h"
#include "RotfaceShields.h"
#include "RotfaceStands.h"
#include "RotfaceStateWrite.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "Timer.h"

namespace IccRotface
{
namespace
{
constexpr float SCAN_RANGE = 60.0f;
constexpr uint32 SCAN_MS = 200;
constexpr uint32 DUTY_REFRESH_MS = 200;
constexpr uint32 MARK_LIFETIME_MS = 60000;
constexpr uint32 MARK_GRACE_MS = 400;
constexpr uint32 MARK_FLIGHT_CAP_MS = 12000;
constexpr int32 FLOOD_ACTIVE_MS = 20000;

using IcecrownHelpers::IsHeroic;
using IcecrownHelpers::DescribeGuid;

int8 QuadrantOf(Position const& pos)
{
    return static_cast<int8>(std::min(3, static_cast<int32>(BearingDeg(pos) / 90.0f)));
}

void Scan(RfState& st, Player* bot, Creature* boss, uint32 now)
{
    if (st.scanned && getMSTimeDiff(st.scanMs, now) < SCAN_MS)
        return;

    st.scanned = true;
    st.scanMs = now;
    st.bigOozes.clear();
    st.littleOozes.clear();
    st.sticky.clear();
    st.marks.clear();
    st.wet.clear();
    st.gasCarriers.clear();

    for (Creature* ooze : IccGetCreaturesByEntries(boss, {NPC_RF_BIG_OOZE}, SCAN_RANGE))
    {
        if (!ooze->IsVisible())
            continue;

        if (ooze->FindCurrentSpellBySpellId(SPELL_RF_UNSTABLE_OOZE_EXPLOSION))
            st.burstFrom[ooze->GetGUID()] = ooze->GetPosition();

        st.bigOozes.push_back(ooze->GetGUID());
    }

    for (Creature* ooze : IccGetCreaturesByEntries(boss, {NPC_RF_LITTLE_OOZE}, SCAN_RANGE))
        st.littleOozes.push_back(ooze->GetGUID());

    for (Creature* puddle : IccGetCreaturesByEntries(boss, {NPC_RF_STICKY_OOZE}, SCAN_RANGE))
        st.sticky.push_back(puddle->GetPosition());

    for (Creature* stalker : IccGetCreaturesByEntries(boss, {NPC_RF_EXPLOSION_STALKER}, SCAN_RANGE))
    {
        TempSummon* summon = stalker->ToTempSummon();
        if (!summon)
            continue;

        uint32 const timer = summon->GetTimer();
        uint32 const age = timer < MARK_LIFETIME_MS ? MARK_LIFETIME_MS - timer : 0;
        uint32 flightMs = MARK_FLIGHT_CAP_MS;
        auto const origin = st.burstFrom.find(summon->GetSummonerGUID());
        if (origin != st.burstFrom.end())
            flightMs = static_cast<uint32>(origin->second.GetExactDist(stalker) / RF_MARK_SPEED * 1000.0f);
        else if (Creature* source = bot->GetMap()->GetCreature(summon->GetSummonerGUID()))
            flightMs = static_cast<uint32>(source->GetExactDist(stalker) / RF_MARK_SPEED * 1000.0f);

        flightMs = std::min(flightMs, MARK_FLIGHT_CAP_MS);
        if (age >= flightMs + MARK_GRACE_MS)
            continue;

        st.marks.push_back({stalker->GetPosition(), now + flightMs + MARK_GRACE_MS - age});
    }

    int8 warnedQuadrant = -1;
    int8 floodingQuadrant = -1;
    for (Creature* stalker : IccGetCreaturesByEntries(boss, {NPC_RF_PUDDLE_STALKER}, SCAN_RANGE))
    {
        Wet wet;
        wet.at = stalker->GetPosition();
        Aura const* active = stalker->GetAura(SPELL_RF_OOZE_FLOOD_ACTIVE);
        wet.flooding = active != nullptr;
        wet.floodLeftMs = active ? active->GetDuration() : 0;
        bool warned = false;
        for (uint32 spellId : SPELL_RF_OOZE_FLOOD_WARNINGS)
            if (Aura const* aura = stalker->GetAura(spellId))
            {
                warned = true;
                wet.warningLeftMs = aura->GetDuration();
                wet.floodLeftMs = std::max(wet.floodLeftMs, wet.warningLeftMs + FLOOD_ACTIVE_MS);
            }

        if (!wet.flooding && !warned)
            continue;

        st.wet.push_back(wet);
        (warned ? warnedQuadrant : floodingQuadrant) = QuadrantOf(wet.at);
    }

    int8 const quadrant = warnedQuadrant >= 0 ? warnedQuadrant : floodingQuadrant;
    st.flood = static_cast<uint8>(quadrant + 1);
    if (quadrant >= 0)
        st.lastWetQuadrant = quadrant;

    st.spray = boss->FindCurrentSpellBySpellId(SPELL_RF_SLIME_SPRAY) != nullptr;
    if (st.spray)
    {
        Creature* aim = nullptr;
        for (Creature* stalker : IccGetCreaturesByEntries(boss, {NPC_RF_SPRAY_STALKER}, SCAN_RANGE))
        {
            TempSummon* summon = stalker->ToTempSummon();
            if (summon && (!aim || summon->GetTimer() > aim->ToTempSummon()->GetTimer()))
                aim = stalker;
        }

        st.sprayAxis = aim ? boss->GetAngle(aim) : boss->GetOrientation();
    }

    if (IsHeroic(bot))
    {
        uint32 const gas = sSpellMgr->GetSpellIdForDifficulty(SPELL_RF_VILE_GAS, boss);
        for (Player* member : MembersOnMap(bot))
            if (member->HasAura(gas))
                st.gasCarriers.push_back(member->GetGUID());
    }
}

void RefreshDuties(RfState& st, Player* bot, Creature* boss, uint32 now)
{
    if (st.dutiesRan && getMSTimeDiff(st.dutyMs, now) < DUTY_REFRESH_MS)
        return;

    bool const first = !st.dutiesRan;
    st.dutiesRan = true;
    st.dutyMs = now;

    std::vector<Player*> const members = MembersOnMap(bot);

    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    bool const tankHeld = holder && IsTankPlayer(holder);
    st.holder = tankHeld && IsDutyBot(holder) ? holder->GetGUID() : ObjectGuid::Empty;
    if (first || tankHeld)
        st.tankHeldMs = now;

    Player* taker = ElectTaker(st, members, now);
    st.taker = taker ? taker->GetGUID() : ObjectGuid::Empty;

    ObjectGuid const lastKiter = st.kiter;
    Player* kiter = ElectKiter(st, members);
    st.kiter = kiter ? kiter->GetGUID() : ObjectGuid::Empty;
    if (st.kiter.Get() != lastKiter)
        st.kiteWading = false;

    st.carriers.clear();
    for (Player* member : members)
        if (IsDutyBot(member) && Infected(member, boss))
            st.carriers.insert(member->GetGUID());
    for (Creature* ooze : Resolve(bot, st.littleOozes))
        if (Player* carrier = LittleOozeVictim(ooze))
            if (IsDutyBot(carrier))
                st.carriers.insert(carrier->GetGUID());

    float const drift = boss->GetExactDist2d(ICC_RF_CENTER);
    if (!st.dragging && drift > RF_BOSS_DRIFT)
        st.dragging = true;
    else if (st.dragging && drift <= RF_BOSS_SETTLED)
        st.dragging = false;

    AssignPlaces(st, bot, boss, members, now);
    UpdateOozeSpot(st);
    UpdateShields(st, members, boss, now);
    UpdateDispel(st, members, boss, now);
    UpdateFreedom(st, bot, boss, members);
    UpdateSacrifice(st, bot, members, now);
}

void NoteDuties(RfState const& st, Player* bot, Creature* boss)
{
    if (!RaidObs::Active())
        return;

    if (IsKiterBot(bot, st))
    {
        Creature* ooze = nullptr;
        KiteMode const mode = ModeOf(bot, st, ooze);
        char const* name = ModeName(mode, st.kiteWading && KiterWet(st, bot));
        NoteDerived(bot, "rf.bigooze", ooze ? std::string(name) + " " + DescribeGuid(ooze) : name);
    }

    auto const walk = st.cureWalk.find(bot->GetGUID());
    NoteDerived(bot, "rf.curewalk", walk != st.cureWalk.end() ? RaidObs::DescribeAssignment(walk->second) : "none");

    if (!CarrierWalks(bot, st))
    {
        NoteDerived(bot, "rf.carrier", "none");
        return;
    }

    std::vector<Creature*> const bigs = MergeableOozes(bot, st);
    if (!bigs.empty())
    {
        NoteDerived(bot, "rf.carrier", CarrierWades(bot, st, boss) ? "wade" : "ooze");
        return;
    }

    bool const partner = std::any_of(st.littleOozes.begin(), st.littleOozes.end(),
                                     [&](ObjectGuid const& guid)
                                     {
                                         Creature* ooze = bot->GetMap()->GetCreature(guid);
                                         return ooze && LittleOozeVictim(ooze) != bot;
                                     });
    NoteDerived(bot, "rf.carrier", partner ? "little" : "spot");
}
}

void TickRfEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    Creature* boss = GetRfBoss(botAI);
    if (!boss)
        return;

    RfState& st = rfStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!st.engaged)
    {
        st.engaged = true;
        st.engagedMs = now;
    }

    Scan(st, bot, boss, now);
    RefreshDuties(st, bot, boss, now);
    CallHumanTank(st, bot, boss, now);
    UpdateFirstSpot(st, botAI, boss);
    NoteDuties(st, bot, boss);
    UpdateStand(st, bot, boss);
}

void ResetRfEncounter(PlayerbotAI* botAI) { rfStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
