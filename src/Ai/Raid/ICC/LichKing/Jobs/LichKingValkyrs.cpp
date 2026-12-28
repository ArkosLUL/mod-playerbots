/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingValkyrs.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <tuple>
#include <unordered_set>
#include <utility>
#include <vector>

#include "Creature.h"
#include "GameObject.h"
#include "ICCSharedHelpers.h"
#include "LichKingControl.h"
#include "LichKingDefile.h"
#include "LichKingReturns.h"
#include "LichKingTanks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidObs.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr uint32 CONTROL_LEAD_MS = 500;
constexpr uint32 CONTROL_FLIGHT_MS = 1000;
constexpr float RESCUE_R = 47.0f;
constexpr float LOST_R = 50.0f;
constexpr float CARRY_SPEED = 3.0f;
constexpr float RANGED_WALK_FROM = 38.0f;
constexpr float FOLLOW_SLACK = 10.0f;
constexpr float EDGE_CASTER_R = 36.0f;
constexpr float EDGE_BEARING_MIN = 4.0f;
constexpr float EDGE_RELATCH = 4.0f;
constexpr float EDGE_SLIDE_MAX = 8.0f;
constexpr float EDGE_SPACING_DEG = 10.0f;
constexpr uint32 EDGE_BACK_MS = 3000;
constexpr float LEDGE_R = 43.0f;
constexpr float LEDGE_SLACK = 4.0f;
constexpr float BACK_MIN = 12.0f;
constexpr float CIRCLE_REACH = 40.0f;
constexpr uint32 WAVE_GAP_MS = 20000;
constexpr uint8 INFERNO_WAVES = 3;
constexpr uint32 GRAB_MS = 2900;
constexpr uint32 LAST_WAVE_HEROIC_MS = 20000;
constexpr uint32 LAST_WAVE_NORMAL_MS = 12000;
constexpr uint32 PACE_MIN_DEALER_MS = 100000;
constexpr float PACE_SHARE = 0.8f;
constexpr float PHASE_END_PCT = 40.0f;
constexpr uint32 HAMMER_FROM_MS = 800;
constexpr uint32 HAMMER_UNTIL_MS = 4000;

uint32 AuraLeft(Unit* unit, AuraType type)
{
    int32 left = 0;
    for (AuraEffect const* effect : unit->GetAuraEffectsByType(type))
    {
        Aura const* aura = effect->GetBase();
        if (aura && effect->GetCasterGUID() != unit->GetGUID())
            left = std::max(left, aura->GetDuration());
    }

    return left > 0 ? static_cast<uint32>(left) : 0;
}

char const* ClassTauntName(Player* bot)
{
    switch (bot->getClass())
    {
        case CLASS_WARRIOR:
            return "taunt";
        case CLASS_PALADIN:
            return "hand of reckoning";
        case CLASS_DEATH_KNIGHT:
            return "dark command";
        case CLASS_DRUID:
            return "growl";
        default:
            return nullptr;
    }
}

bool TauntedBy(Unit* unit, Player* bot)
{
    for (AuraEffect const* effect : unit->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT))
        if (effect->GetCasterGUID() == bot->GetGUID())
            return true;

    return false;
}

float SpareSeconds(Player* bot, ValkyrInfo const& info, size_t dealers)
{
    Creature* valkyr = CreatureOf(bot, info.guid);
    float const over = std::max(0.0f, info.healthPct - (IsHeroic(bot) ? HEROIC_DROP_PCT : 0.0f));
    float const toDeal = valkyr ? static_cast<float>(valkyr->GetMaxHealth()) * over / 100.0f : 0.0f;
    float const room = std::max(0.0f, RESCUE_R - info.pos.GetExactDist2d(LK_CENTER)) / CARRY_SPEED;
    return room - toDeal / (static_cast<float>(std::max<size_t>(dealers, 1)) * DEALER_DPS);
}

ObjectGuid PickFocus(LateState const& st, Player* bot, std::vector<Player*> const& members,
                     std::vector<ValkyrInfo const*> const& carriers, size_t dealers)
{
    auto const need = [&members](ValkyrInfo const* info)
    {
        bool const healer = std::any_of(members.begin(), members.end(),
                                        [info](Player* member)
                                        {
                                            Unit const* ride = member->GetVehicleBase();
                                            return ride && ride->GetGUID() == info->guid && IsLkHealer(member);
                                        });
        return std::make_pair(info->pos.GetExactDist2d(LK_CENTER) > RESCUE_R, !healer);
    };
    auto const rank = [&](ValkyrInfo const* info)
    { return std::make_tuple(need(info), std::fabs(SpareSeconds(bot, *info, dealers)), info->guid); };

    ValkyrInfo const* best = nullptr;
    ValkyrInfo const* current = nullptr;
    for (ValkyrInfo const* info : carriers)
    {
        if (info->pos.GetExactDist2d(LK_CENTER) > LOST_R)
            continue;

        if (info->guid == st.focus.Get())
            current = info;
        if (!best || rank(info) < rank(best))
            best = info;
    }

    if (current && need(current) == need(best))
        best = current;

    return best ? best->guid : ObjectGuid::Empty;
}

bool ControlDue(LateState const& st, bool stun, ObjectGuid const& guid, Creature* valkyr, uint32 now)
{
    if (AuraLeft(valkyr, stun ? SPELL_AURA_MOD_STUN : SPELL_AURA_MOD_DECREASE_SPEED) > CONTROL_LEAD_MS)
        return false;

    auto const& casts = stun ? st.stunCast : st.slowCast;
    auto const last = casts.find(guid);
    return last == casts.end() ||
           getMSTimeDiff(last->second.castMs, now) >= CONTROL_FLIGHT_MS + last->second.castTimeMs;
}

bool Elect(LateState& st, bool stun, ObjectGuid const& guid, Creature* valkyr, std::vector<Player*> const& duty,
           std::unordered_set<ObjectGuid>& busy)
{
    for (Player* member : duty)
    {
        if (busy.count(member->GetGUID()) || member->GetGUID() == st.holder ||
            !(stun ? LkReadySingleStun(member, valkyr) : LkReadySlow(member, valkyr)))
            continue;

        (stun ? st.stunner : st.slower)[member->GetGUID()] = guid;
        busy.insert(member->GetGUID());
        return true;
    }

    return false;
}

bool InWave(LateState const& st, ValkyrInfo const& info)
{
    return info.carrier || (info.coming && !st.carriedMs.count(info.guid));
}

std::vector<ObjectGuid> AreaStunCatch(LateState const& st, Player* member, Creature* target, uint32 spellId,
                                      std::unordered_set<ObjectGuid> const& covered, uint32 now)
{
    std::vector<ObjectGuid> caught;
    for (ValkyrInfo const& info : st.valkyrs)
    {
        bool const called = InWave(st, info) && !st.alone.count(info.guid);
        Creature* valkyr = called ? CreatureOf(member, info.guid) : nullptr;
        if (!valkyr || !LkAreaStunReaches(member, target, valkyr, spellId))
            continue;

        auto const since = st.carriedMs.find(info.guid);
        if (!info.carrier || covered.count(info.guid) || since == st.carriedMs.end() ||
            getMSTimeDiff(since->second, now) < HAMMER_FROM_MS || !ControlDue(st, true, info.guid, valkyr, now))
            return {};

        caught.push_back(info.guid);
    }

    return caught;
}

bool ElectAreaStun(LateState& st, ObjectGuid const& guid, Creature* valkyr, std::vector<Player*> const& duty,
                   std::unordered_set<ObjectGuid>& busy, std::unordered_set<ObjectGuid>& covered, uint32 now)
{
    Player* best = nullptr;
    std::vector<ObjectGuid> bestCaught;
    auto bestRank = std::make_pair(size_t{0}, 0);
    for (Player* member : duty)
    {
        uint32 const spellId = busy.count(member->GetGUID()) || member->GetGUID() == st.holder
                                   ? 0
                                   : LkReadyAreaStun(member, valkyr);
        if (!spellId)
            continue;

        std::vector<ObjectGuid> caught = AreaStunCatch(st, member, valkyr, spellId, covered, now);
        auto const rank = std::make_pair(caught.size(), sSpellMgr->GetSpellInfo(spellId)->GetDuration());
        if (caught.empty() || (best && rank <= bestRank))
            continue;

        best = member;
        bestCaught = std::move(caught);
        bestRank = rank;
    }

    if (!best)
        return false;

    st.stunner[best->GetGUID()] = guid;
    busy.insert(best->GetGUID());
    covered.insert(bestCaught.begin(), bestCaught.end());
    st.areaStun[best->GetGUID()] = std::move(bestCaught);
    return true;
}

std::unordered_set<ObjectGuid> ElectHammers(LateState& st, Player* bot, std::vector<Player*> const& duty,
                                            std::unordered_set<ObjectGuid>& busy, uint32 now)
{
    std::unordered_set<ObjectGuid> kept;
    std::vector<ObjectGuid> owed;
    for (ValkyrInfo const& info : st.valkyrs)
    {
        Creature* valkyr = CreatureOf(bot, info.guid);
        if (valkyr && valkyr->HasAura(SPELL_HAMMER_OF_JUSTICE))
            st.hammered.insert(info.guid);

        auto const since = st.carriedMs.find(info.guid);
        bool const carried = since != st.carriedMs.end();
        if (!st.hammered.count(info.guid) && !st.alone.count(info.guid) &&
            (carried ? info.carrier && getMSTimeDiff(since->second, now) < HAMMER_UNTIL_MS : info.coming))
            owed.push_back(info.guid);
    }

    std::sort(owed.begin(), owed.end(),
              [&st](ObjectGuid const& a, ObjectGuid const& b)
              { return std::make_pair(a == st.focus.Get(), a) < std::make_pair(b == st.focus.Get(), b); });

    for (ObjectGuid const& guid : owed)
    {
        auto const since = st.carriedMs.find(guid);
        bool const carried = since != st.carriedMs.end();
        Creature* valkyr = CreatureOf(bot, guid);
        if (!valkyr)
            continue;

        Player* best = nullptr;
        for (Player* member : duty)
            if (!busy.count(member->GetGUID()) && member->GetGUID() != st.holder && !UnableToAct(member) &&
                LkReadyHammer(member, carried ? valkyr : nullptr, false) &&
                (!best || (best->IsNonMeleeSpellCast(false, false, true) &&
                           !member->IsNonMeleeSpellCast(false, false, true))))
                best = member;

        if (!best)
            continue;

        busy.insert(best->GetGUID());
        kept.insert(guid);
        if (carried && getMSTimeDiff(since->second, now) >= HAMMER_FROM_MS &&
            AuraLeft(valkyr, SPELL_AURA_MOD_STUN) <= CONTROL_LEAD_MS)
            st.hammerer[best->GetGUID()] = guid;
    }

    return kept;
}

void CountWaves(LateState& st, uint32 now)
{
    for (ValkyrInfo const& info : st.valkyrs)
    {
        if (!st.valkyrSeen.insert(info.guid).second)
            continue;

        if (!st.valkyrWave || getMSTimeDiff(st.valkyrWaveMs, now) > WAVE_GAP_MS)
        {
            ++st.valkyrWave;
            st.valkyrWaveMs = now;
        }
    }
}

void ElectInferno(LateState& st, ObjectGuid const& guid, Creature* valkyr, std::vector<Player*> const& duty,
                  std::unordered_set<ObjectGuid>& busy, std::unordered_set<ObjectGuid>& covered, uint32 now)
{
    if (!st.valkyrWave || st.valkyrWave > INFERNO_WAVES || st.infernoWave == st.valkyrWave || !st.inferno.empty())
        return;

    for (Player* member : duty)
    {
        if (busy.count(member->GetGUID()) || !LkReadyInferno(member, valkyr))
            continue;

        std::vector<ObjectGuid> caught = AreaStunCatch(st, member, valkyr, SPELL_LK_INFERNO, covered, now);
        if (caught.empty())
            return;

        st.inferno[member->GetGUID()] = guid;
        busy.insert(member->GetGUID());
        covered.insert(caught.begin(), caught.end());
        st.areaStun[member->GetGUID()] = std::move(caught);
        return;
    }
}

uint32 DealersOnFoot(std::vector<Player*> const& members)
{
    return static_cast<uint32>(
        std::count_if(members.begin(), members.end(), [](Player* member)
                      { return IsRaidDpsBot(member) && member->IsAlive() && !member->GetVehicleBase(); }));
}

void MeasurePace(LateState& st, Creature* boss, std::vector<Player*> const& members, bool calm, uint32 now)
{
    float const healthPct = boss->GetHealthPct();
    if (calm && st.valkyrWave && st.paceMs)
    {
        st.paceLostPct += std::max(0.0f, st.paceHealthPct - healthPct);
        st.paceDealerMs += DealersOnFoot(members) * getMSTimeDiff(st.paceMs, now);
    }

    st.paceHealthPct = healthPct;
    st.paceMs = now;
}

bool IsLastWave(LateState const& st, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    uint32 const dealers = DealersOnFoot(members);
    uint32 const carriers = boss->GetMap()->Is25ManRaid() ? CARRIERS_25 : CARRIERS_10;
    if (dealers <= carriers || st.paceDealerMs < PACE_MIN_DEALER_MS)
        return false;

    uint32 const shownMs = getMSTimeDiff(st.valkyrWaveMs, now);
    uint32 const limitMs = boss->GetMap()->IsHeroic() ? LAST_WAVE_HEROIC_MS : LAST_WAVE_NORMAL_MS;
    float const leftMs = static_cast<float>(limitMs + (shownMs < GRAB_MS ? GRAB_MS - shownMs : 0));
    float const lossPerMs =
        PACE_SHARE * static_cast<float>(dealers - carriers) * st.paceLostPct / static_cast<float>(st.paceDealerMs);
    return boss->GetHealthPct() - PHASE_END_PCT <= lossPerMs * leftMs;
}

bool EdgeCaster(Player* member)
{
    uint8 const cls = member->getClass();
    return IsRaidDpsBot(member) && (cls == CLASS_WARLOCK || cls == CLASS_HUNTER);
}

float EdgeTurn(Player* bot)
{
    std::vector<ObjectGuid> mates;
    for (Player* member : LkMembersOnMap(bot))
        if (IsLkDutyBot(member) && EdgeCaster(member) && OnPlatform(member))
            mates.push_back(member->GetGUID());

    std::sort(mates.begin(), mates.end());
    auto const mine = std::find(mates.begin(), mates.end(), bot->GetGUID());
    if (mates.size() < 2 || mine == mates.end())
        return 0.0f;

    float const rank = static_cast<float>(mine - mates.begin());
    return (rank - static_cast<float>(mates.size() - 1) / 2.0f) * EDGE_SPACING_DEG;
}

bool LedgeSpot(LateState const& st, Player* bot, Creature* valkyr, float reach, float spare, Position& out)
{
    Position const from = bot->GetPosition();
    Position const ledge =
        AtRadius(valkyr->GetPosition(), std::min(valkyr->GetExactDist2d(LK_CENTER), LEDGE_R));
    float const length = from.GetExactDist2d(ledge);
    for (float const slack : {spare, PARK})
    {
        Accept const accept = [&](Position const& p)
        { return valkyr->GetExactDist(p) <= reach - slack && PlatformAccepts(bot, p) && !PuddleFouls(st, p); };
        for (float step = 0.0f; step < length; step += SWEEP_STEP)
        {
            Position spot = Toward(from, ledge, step);
            spot.m_positionZ = FloorZ();
            if (accept(spot))
            {
                out = spot;
                return true;
            }
        }

        if (accept(ledge))
        {
            out = ledge;
            return true;
        }

        if (Sweep(ledge, std::vector<HazardCircle>(), EDGE_SLIDE_MAX, SWEEP_STEP, accept, &from, FloorZ(), out))
            return true;
    }

    return false;
}

void UpdateLedge(LateState const& st, LateBot& bs, Player* bot, Creature* valkyr, float spare)
{
    float const reach = PlayerbotAI::IsRanged(bot)
                            ? RANGED_REACH + bot->GetCombatReach() + valkyr->GetCombatReach()
                            : bot->GetMeleeRange(valkyr);
    bool const kept = bs.ledge && bot->GetExactDist2d(bs.ledgeSpot) > PARK &&
                      valkyr->GetExactDist(bs.ledgeSpot) <= reach && !PuddleFouls(st, bs.ledgeSpot);
    if (!kept && InReach(bot, valkyr) && !IsLkOffFloor(bot->GetPosition()))
    {
        bs.ledge = false;
        bs.chase = valkyr->GetGUID();
        return;
    }

    bs.ledge = (kept || LedgeSpot(st, bot, valkyr, reach, spare, bs.ledgeSpot)) &&
               PlanStep(st, bot, bs.ledgeSpot, bs.ledgeStep);
    if (bs.ledge)
        bs.chase = valkyr->GetGUID();
    else
        bs.chase.Clear();
}
}

Creature* CarrierOf(LateState const& st, Player* bot, ObjectGuid const& guid)
{
    bool const carrier = std::any_of(st.valkyrs.begin(), st.valkyrs.end(), [&](ValkyrInfo const& valkyr)
                                     { return valkyr.guid == guid && valkyr.carrier; });
    return carrier ? CreatureOf(bot, guid) : nullptr;
}

Creature* FocusFor(LateState const& st, Player* bot)
{
    return IsRaidDpsBot(bot) ? CarrierOf(st, bot, st.focus.Get()) : nullptr;
}

Creature* EarlyFor(LateState const& st, Player* bot)
{
    return IsRaidDpsBot(bot) && !st.early.IsEmpty() ? CreatureOf(bot, st.early) : nullptr;
}

bool IsWaveToFree(LateState const& st)
{
    return std::any_of(st.valkyrs.begin(), st.valkyrs.end(),
                       [&st](ValkyrInfo const& info) { return InWave(st, info) && !st.alone.count(info.guid); });
}

void UpdateValkyrs(LateState& st, Player* bot, Creature* boss, std::vector<Player*> const& members,
                   IccLichKingPhaseId phase, uint32 now)
{
    st.stunner.clear();
    st.slower.clear();
    st.inferno.clear();
    st.hammerer.clear();
    st.areaStun.clear();
    st.early.Clear();
    CountWaves(st, now);

    std::unordered_set<ObjectGuid> present;
    for (ValkyrInfo const& info : st.valkyrs)
    {
        present.insert(info.guid);
        if (info.carrier)
            st.carriedMs.try_emplace(info.guid, now);
    }

    for (auto itr = st.carriedMs.begin(); itr != st.carriedMs.end();)
        itr = present.count(itr->first) ? std::next(itr) : st.carriedMs.erase(itr);

    for (auto* casts : {&st.stunCast, &st.slowCast})
        for (auto itr = casts->begin(); itr != casts->end();)
            itr = present.count(itr->first) ? std::next(itr) : casts->erase(itr);

    for (auto itr = st.siphonTaunted.begin(); itr != st.siphonTaunted.end();)
        itr = present.count(itr->first) ? std::next(itr) : st.siphonTaunted.erase(itr);

    st.alone = LeftAlone(st, members, phase);
    std::vector<ValkyrInfo const*> carriers;
    if (phase == IccLichKingPhaseId::Two)
        for (ValkyrInfo const& info : st.valkyrs)
            if (info.carrier && !st.alone.count(info.guid))
                carriers.push_back(&info);

    bool const two = phase == IccLichKingPhaseId::Two;
    bool const shown = std::any_of(st.valkyrs.begin(), st.valkyrs.end(), [&st](ValkyrInfo const& info)
                                   { return info.free && !st.carriedMs.count(info.guid); });
    bool const carried =
        std::any_of(st.valkyrs.begin(), st.valkyrs.end(), [](ValkyrInfo const& info) { return info.carrier; });
    MeasurePace(st, boss, members, two && !shown && carriers.empty(), now);
    bool const starts = carriers.empty() && (!boss->HealthAbovePct(PUSH_PCT) ||
                                             (shown && IsLastWave(st, boss, members, now)));
    st.push = two && ((st.push && (shown || carried)) || starts);
    if (carriers.empty() || st.push)
        st.focus = ObjectGuid::Empty;

    if (carriers.empty())
    {
        if (phase == IccLichKingPhaseId::Two && !st.push)
            for (ValkyrInfo const& info : st.valkyrs)
                if (info.coming && !st.carriedMs.count(info.guid) && (st.early.IsEmpty() || info.guid < st.early))
                    st.early = info.guid;

        return;
    }

    std::vector<Player*> duty;
    for (Player* member : members)
        if (IsLkDutyBot(member) && member->IsAlive() && OnPlatform(member))
            duty.push_back(member);

    std::sort(duty.begin(), duty.end(), IccGuidLess());

    if (!st.push)
        st.focus = PickFocus(st, bot, members, carriers, std::count_if(duty.begin(), duty.end(), &IsRaidDpsBot));

    std::sort(carriers.begin(), carriers.end(),
              [&st](ValkyrInfo const* a, ValkyrInfo const* b)
              {
                  return std::make_pair(a->guid == st.focus.Get(), a->guid) <
                         std::make_pair(b->guid == st.focus.Get(), b->guid);
              });

    std::unordered_set<ObjectGuid> busy;
    std::unordered_set<ObjectGuid> covered = ElectHammers(st, bot, duty, busy, now);
    for (ValkyrInfo const* info : carriers)
    {
        Creature* valkyr = covered.count(info->guid) ? nullptr : CreatureOf(bot, info->guid);
        if (!valkyr || !ControlDue(st, true, info->guid, valkyr, now))
            continue;

        if (!ElectAreaStun(st, info->guid, valkyr, duty, busy, covered, now) &&
            Elect(st, true, info->guid, valkyr, duty, busy))
            covered.insert(info->guid);
    }

    for (ValkyrInfo const* info : carriers)
        if (Creature* valkyr = CreatureOf(bot, info->guid); valkyr && ControlDue(st, false, info->guid, valkyr, now))
            Elect(st, false, info->guid, valkyr, duty, busy);

    for (ValkyrInfo const* info : carriers)
        if (Creature* valkyr = covered.count(info->guid) ? nullptr : CreatureOf(bot, info->guid))
            ElectInferno(st, info->guid, valkyr, duty, busy, covered, now);

    if (!sPlayerbotAIConfig.EnableICCBuffs || !IsHeroic(bot))
        return;

    for (ValkyrInfo const* info : carriers)
    {
        Creature* valkyr = CreatureOf(bot, info->guid);
        if (!valkyr || st.hammered.count(info->guid) || valkyr->HasAura(SPELL_HAMMER_OF_JUSTICE))
            continue;

        bot->AddAura(SPELL_HAMMER_OF_JUSTICE, valkyr);
        IccNoteCheat(bot, "lk.valkyrstun", valkyr);
        st.hammered.insert(info->guid);
    }
}

void UpdateChase(LateState const& st, LateBot& bs, Player* bot, IccLichKingPhaseId phase)
{
    Creature* valkyr = phase == IccLichKingPhaseId::Two ? FocusFor(st, bot) : nullptr;
    if (valkyr && IsLkRingDown(bot) && IsLkOffFloor(valkyr))
    {
        bs.follow = false;
        bs.roundValid = false;
        UpdateLedge(st, bs, bot, valkyr, LEDGE_SLACK);
        return;
    }

    if (!valkyr)
    {
        bs.ledge = false;
        bs.follow = false;
        bs.roundValid = false;
        bs.chase.Clear();
        return;
    }

    if (PlayerbotAI::IsRanged(bot))
    {
        bs.roundValid = false;
        bs.chase = valkyr->GetGUID();
        if (bs.follow || bot->GetExactDist(valkyr) > RANGED_WALK_FROM)
            UpdateLedge(st, bs, bot, valkyr, FOLLOW_SLACK);
        else
            bs.ledge = false;

        bs.follow = bs.ledge;
        return;
    }

    bs.ledge = false;

    Position const from = bot->GetPosition();
    if (InReach(bot, valkyr) || SegmentClear(st.puddles, from, valkyr->GetPosition()))
    {
        bs.roundValid = false;
        bs.chase = valkyr->GetGUID();
        return;
    }

    bool const kept = bs.roundValid && bot->GetExactDist2d(bs.roundStep) > PARK &&
                      SegmentClear(st.puddles, from, bs.roundStep) && !PuddleTrips(st, bs.roundStep);
    if (!kept)
    {
        Position const dest(valkyr->GetPositionX(), valkyr->GetPositionY(), FloorZ());
        Position step;
        bs.roundValid = PlanStep(st, bot, dest, step) && step.GetExactDist2d(dest) > SPOT_MOVED;
        if (bs.roundValid)
            bs.roundStep = step;
    }

    if (bs.roundValid)
        bs.chase = valkyr->GetGUID();
    else
        bs.chase.Clear();
}

void EdgeDuty(LateState const& st, LateBot& bs, Player* bot, Position const* home, IccLichKingPhaseId phase,
              uint32 now)
{
    bs.edgeCast = 0;
    uint8 const cls = bot->getClass();
    Creature* valkyr = phase == IccLichKingPhaseId::Two && EdgeCaster(bot) ? FocusFor(st, bot) : nullptr;
    Position const centre(LK_CENTER.GetPositionX(), LK_CENTER.GetPositionY(), FloorZ());
    float const dx = valkyr ? valkyr->GetPositionX() - centre.GetPositionX() : 0.0f;
    float const dy = valkyr ? valkyr->GetPositionY() - centre.GetPositionY() : 0.0f;
    bool const leaving =
        valkyr && ((bs.edge && bs.edgeFor == valkyr->GetGUID()) || bot->GetExactDist(valkyr) > RANGED_WALK_FROM);
    if (leaving && dx * dx + dy * dy >= EDGE_BEARING_MIN * EDGE_BEARING_MIN)
    {
        float const deg = Position::NormalizeOrientation(std::atan2(dy, dx)) * 180.0f / static_cast<float>(M_PI);
        Position const wanted = PointAt(centre, deg + EdgeTurn(bot), EDGE_CASTER_R);
        bool const moved = !bs.edgeValid || bs.edgeSpot.GetExactDist2d(wanted) > EDGE_RELATCH;
        bs.edge = true;
        bs.edgeFor = valkyr->GetGUID();
        if (moved)
        {
            Accept const accept = [&](Position const& p) { return PlatformAccepts(bot, p) && !PuddleFouls(st, p); };
            if (accept(wanted))
            {
                bs.edgeSpot = wanted;
                bs.edgeValid = true;
            }
            else
                bs.edgeValid = Sweep(wanted, std::vector<HazardCircle>(), EDGE_SLIDE_MAX, SWEEP_STEP, accept, &wanted,
                                     FloorZ(), bs.edgeSpot);
        }

        return;
    }

    if (bs.edge)
    {
        bs.edge = false;
        bs.edgeValid = false;
        bs.edgeBackMs = now;
    }

    if (valkyr)
    {
        bs.edgeBackMs = 0;
        return;
    }

    if (!home || !bs.edgeBackMs || getMSTimeDiff(bs.edgeBackMs, now) > EDGE_BACK_MS)
    {
        bs.edgeBackMs = 0;
        if (bs.circle && home && bot->GetExactDist2d(*home) <= UNPARK)
            bs.edgeCast = SPELL_DEMONIC_CIRCLE_SUMMON;

        return;
    }

    float const away = bot->GetExactDist2d(*home);
    if (away <= BACK_MIN || (st.defileActive && st.defileTarget == bot->GetGUID()))
        return;

    bs.edgeHome = *home;
    if (cls == CLASS_WARLOCK)
    {
        GameObject* circle = bot->GetGameObject(SPELL_DEMONIC_CIRCLE_SUMMON);
        if (circle && bot->GetExactDist2d(circle) <= CIRCLE_REACH &&
            circle->GetExactDist2d(*home) + BACK_MIN < away && KnownReady(bot, SPELL_DEMONIC_CIRCLE_TELEPORT))
            bs.edgeCast = SPELL_DEMONIC_CIRCLE_TELEPORT;
    }
    else if (cls == CLASS_HUNTER && bot->IsInCombat() && KnownReady(bot, SPELL_LK_DISENGAGE))
        bs.edgeCast = SPELL_LK_DISENGAGE;
}

uint32 GetLkEdgeCast(PlayerbotAI* botAI, Position& home)
{
    LateState const* st = LiveLateStateOf(botAI);
    Player* bot = botAI->GetBot();
    LateBot const* bs = st ? BotOf(*st, bot) : nullptr;
    if (!bs || !bs->edgeCast || !bot->IsAlive() || bot->GetVehicle() || UnableToAct(bot))
        return 0;

    home = bs->edgeHome;
    return bs->edgeCast;
}

void ValkyrDuty(LateState const& st, LateBot& bs, Player* bot, IccLichKingPhaseId phase, std::string& note)
{
    if (phase != IccLichKingPhaseId::Two)
        return;

    auto const hammer = st.hammerer.find(bot->GetGUID());
    if (hammer != st.hammerer.end())
    {
        note = "stun " + Counter(hammer->second);
        if (Creature* valkyr = CreatureOf(bot, hammer->second))
            if (uint32 const spellId = LkReadyHammer(bot, valkyr, true))
            {
                bs.controlSpell = spellId;
                bs.controlTarget = hammer->second;
                bs.controlStun = true;
            }

        return;
    }

    auto const inferno = st.inferno.find(bot->GetGUID());
    if (inferno != st.inferno.end())
    {
        note = "inferno " + Counter(inferno->second);
        if (Creature* valkyr = CreatureOf(bot, inferno->second))
            if (uint32 const spellId = LkReadyInferno(bot, valkyr))
            {
                bs.controlSpell = spellId;
                bs.controlTarget = inferno->second;
                bs.controlStun = true;
            }

        return;
    }

    for (bool const stun : {true, false})
    {
        auto const& elected = stun ? st.stunner : st.slower;
        auto const itr = elected.find(bot->GetGUID());
        if (itr == elected.end())
            continue;

        note = std::string(stun ? "stun " : "slow ") + Counter(itr->second);
        bool const area = stun && st.areaStun.count(bot->GetGUID());
        if (Creature* valkyr = CreatureOf(bot, itr->second))
            if (uint32 const spellId = area   ? LkReadyAreaStun(bot, valkyr)
                                       : stun ? LkReadySingleStun(bot, valkyr)
                                              : LkReadySlow(bot, valkyr))
            {
                bs.controlSpell = spellId;
                bs.controlTarget = itr->second;
                bs.controlStun = stun;
            }

        return;
    }

    if (Creature* valkyr = FocusFor(st, bot))
        note = std::string(bs.roundValid ? "round "
                           : bs.edge     ? "edge "
                           : bs.follow   ? "follow "
                           : bs.ledge    ? "ledge "
                                         : "dps ") +
               Counter(valkyr->GetGUID());
}

bool IsLkWaveStunHeld(PlayerbotAI* botAI)
{
    LateState const* st = LiveLateStateOf(botAI);
    LateBot const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->phase == IccLichKingPhaseId::Two && !st->push && IsLkDutyBot(botAI->GetBot()) &&
           std::any_of(st->valkyrs.begin(), st->valkyrs.end(),
                       [st](ValkyrInfo const& info) { return InWave(*st, info); });
}

Unit* GetLkSiphonTauntTarget(PlayerbotAI* botAI)
{
    LateState const* st = LiveLateStateOf(botAI);
    Player* bot = botAI->GetBot();
    LateBot const* bs = st ? BotOf(*st, bot) : nullptr;
    if (!bs || bs->phase != IccLichKingPhaseId::Two || st->freeTank != bot->GetGUID() || !IsLkDutyBot(bot) ||
        !IsHeroic(bot) || bot->GetVehicle() || !ClassTauntReady(botAI) || IsLkReaperTauntKept(botAI))
        return nullptr;

    char const* taunt = ClassTauntName(bot);
    uint32 const tauntId = taunt ? botAI->GetAiObjectContext()->GetValue<uint32>("spell id", taunt)->Get() : 0;
    SpellInfo const* tauntInfo = tauntId ? sSpellMgr->GetSpellInfo(tauntId) : nullptr;
    if (!tauntInfo)
        return nullptr;

    uint32 const now = getMSTime();
    Creature* best = nullptr;
    bool bestFresh = false;
    uint32 bestAge = 0;
    for (ValkyrInfo const& info : st->valkyrs)
    {
        if (!info.siphoner)
            continue;

        Creature* valkyr = CreatureOf(bot, info.guid);
        if (!valkyr || !valkyr->IsInCombat() || !bot->IsValidAttackTarget(valkyr) ||
            valkyr->IsImmunedToSpell(tauntInfo) || TauntedBy(valkyr, bot) || bot->GetExactDist(valkyr) > TAUNT_RANGE ||
            !bot->IsWithinLOSInMap(valkyr))
            continue;

        auto const last = st->siphonTaunted.find(info.guid);
        bool const fresh = last == st->siphonTaunted.end();
        uint32 const age = fresh ? 0 : getMSTimeDiff(last->second, now);
        bool better = !best;
        if (!better)
            better = fresh != bestFresh ? fresh : (fresh ? valkyr->GetGUID() < best->GetGUID() : age > bestAge);

        if (better)
        {
            best = valkyr;
            bestFresh = fresh;
            bestAge = age;
        }
    }

    return best;
}

Unit* GetLkValkyrControl(PlayerbotAI* botAI, uint32& spellId, bool& stun)
{
    spellId = 0;
    stun = false;
    LateState const* st = LiveLateStateOf(botAI);
    Player* bot = botAI->GetBot();
    LateBot const* bs = st ? BotOf(*st, bot) : nullptr;
    if (!bs || !bs->controlSpell)
        return nullptr;

    Creature* valkyr = CarrierOf(*st, bot, bs->controlTarget);
    if (!valkyr)
        return nullptr;

    spellId = bs->controlSpell;
    stun = bs->controlStun;
    return valkyr;
}
}
