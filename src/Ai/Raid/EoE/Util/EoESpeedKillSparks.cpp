/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "EoEEncounter_SpeedKill.h"
#include "EoESpeedKillState.h"

#include "EncounterHelpers.h"
#include "Group.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "StringFormat.h"
#include "Timer.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <set>

namespace EoESpeedKill
{
namespace
{
struct LiveSpark
{
    Unit* unit = nullptr;
    ObjectGuid guid;
    SparkTrack* track = nullptr;
    float bossFlat = 0.0f;
};

struct Plan
{
    Player* bot = nullptr;
    State& state;
    Unit* boss = nullptr;
    Places places;
    uint32 now = 0;
    std::vector<LiveSpark> live;
    std::set<ObjectGuid> busy;
    bool walking = false;
};

std::string SparkId(ObjectGuid const& guid) { return RaidObs::DescribeAssignment(guid); }

Aura* BanishOn(Unit* spark)
{
    if (Aura* aura = spark->GetAura(SPELL_BANISH_RANK_2))
        return aura;
    return spark->GetAura(SPELL_BANISH_RANK_1);
}

uint32 SpellNamed(PlayerbotAI* botAI, char const* name)
{
    return botAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
}

uint32 BanishCastMs(Player* warlock)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(BanishSpell(warlock));
    return info ? info->CalcCastTime(warlock) : 0;
}

bool OwnBanishOutlasts(Player* warlock, Unit* spark, uint32 ms)
{
    Aura const* own = spark->GetAura(BanishSpell(warlock), warlock->GetGUID());
    return own && own->GetDuration() > static_cast<int32>(ms);
}

bool CastingBanishOn(Player* warlock, ObjectGuid const& spark, uint32& leftMs)
{
    Spell* spell = warlock->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (!spell || spell->GetSpellInfo()->Id != BanishSpell(warlock) || spell->m_targets.GetUnitTargetGUID() != spark)
        return false;

    leftMs = static_cast<uint32>(std::max(0, spell->GetCastTimeRemaining()));
    return true;
}

bool FrostRuneBy(Player* knight, uint32 at, uint32 now)
{
    int32 const wait = std::max(0, Until(at, now));
    for (uint8 i = 0; i < MAX_RUNES; ++i)
    {
        RuneType const rune = knight->GetCurrentRune(i);
        if ((rune == RUNE_FROST || rune == RUNE_DEATH) && static_cast<int32>(knight->GetRuneCooldown(i)) <= wait)
            return true;
    }
    return false;
}

bool ReadyBy(Player* caster, uint32 spellId, uint32 at, uint32 now)
{
    int32 const left = static_cast<int32>(caster->GetSpellHistory()->GetRemainingCooldown(spellId));
    return left <= std::max(0, Until(at, now)) + static_cast<int32>(SPEED_KILL_GRIP_WAIT_MS);
}

float EntryDistance(Unit* boss, Unit* spark, Spot const& from, float reach)
{
    float const bossX = boss->GetPositionX();
    float const bossY = boss->GetPositionY();
    float const dx = spark->GetPositionX() - bossX;
    float const dy = spark->GetPositionY() - bossY;
    float const flat = std::hypot(dx, dy);
    if (flat < EOE_DIRECTION_EPSILON)
        return 0.0f;

    float const offX = bossX - from.first;
    float const offY = bossY - from.second;
    float const along = (dx * offX + dy * offY) / flat;
    float const root = along * along - (offX * offX + offY * offY - reach * reach);
    return root <= 0.0f ? 0.0f : std::max(0.0f, std::sqrt(root) - along);
}

float WalkedIn(uint32 ms) { return SPEED_KILL_SPARK_TOP_SPEED * static_cast<float>(ms) / IN_MILLISECONDS; }

uint32 WalkMs(float from, float to)
{
    return static_cast<uint32>(std::max(0.0f, from - to) / SPEED_KILL_SPARK_SPEED * IN_MILLISECONDS);
}

Spot PositionOf(Unit* unit) { return {unit->GetPositionX(), unit->GetPositionY()}; }

Spot OnLine(Unit* boss, LiveSpark const& spark, float distance)
{
    float const part = distance / std::max(spark.bossFlat, EOE_DIRECTION_EPSILON);
    return {boss->GetPositionX() + (spark.unit->GetPositionX() - boss->GetPositionX()) * part,
            boss->GetPositionY() + (spark.unit->GetPositionY() - boss->GetPositionY()) * part};
}

void StepToward(Order& order, Spot const& home, Spot const& point, float reach)
{
    float const dx = point.first - home.first;
    float const dy = point.second - home.second;
    float const distance = std::hypot(dx, dy);
    if (distance <= reach)
        return;

    float const part = 1.0f - reach / distance;
    order.forward = true;
    order.stand = {home.first + dx * part, home.second + dy * part};
}

bool IsPlaced(Player* knight, Order const& order, Places const& places)
{
    Spot const& stand = order.forward ? order.stand : places.knight;
    return knight->GetExactDist2d(stand.first, stand.second) <= SPEED_KILL_GRIP_STAND;
}

bool IsGripFlying(Unit* spark)
{
    return spark->GetMotionMaster()->GetMotionSlotType(MOTION_SLOT_CONTROLLED) == EFFECT_MOTION_TYPE;
}

bool AtSpot(SparkTrack const& track, uint32 now)
{
    return track.spotDist <= SPEED_KILL_SPOT_RADIUS ||
           (track.grippedAt && getMSTimeDiff(track.grippedAt, now) < SPEED_KILL_GRIP_FLIGHT_MS);
}

void NoteHeld(Plan const& plan, ObjectGuid const& guid, SparkTrack const& track, uint32 leftMs)
{
    if (!RaidObs::Active())
        return;

    Player* holder = ObjectAccessor::GetPlayer(*plan.bot, track.warlock);
    std::string text = Acore::StringFormat("spark={} ms={} at={} dist={:.1f}", SparkId(guid), leftMs,
                                           AtSpot(track, plan.now) ? "spot" : "walk", track.bossDist);
    if (track.freedAt)
        text += Acore::StringFormat(" late={}", getMSTimeDiff(track.freedAt, plan.now));
    Note(holder ? holder : plan.bot, "malygos.sk.hold", text);
}

void UpdateHeld(Plan& plan, ObjectGuid const& guid, SparkTrack& track, Unit* spark)
{
    Aura* banish = BanishOn(spark);
    if (banish)
    {
        uint32 const leftMs = static_cast<uint32>(std::max(0, banish->GetDuration()));
        uint32 const endsAt = plan.now + leftMs;
        bool const fresh = !track.held || Until(endsAt, track.endsAt) > static_cast<int32>(IN_MILLISECONDS);
        track.warlock = banish->GetCasterGUID();
        track.endsAt = endsAt;
        track.held = true;
        track.doomed = false;
        track.stray = false;
        if (fresh)
        {
            NoteHeld(plan, guid, track, leftMs);
            track.freedAt = 0;
            track.looseAt = 0;
            track.next.Clear();
            track.fetcher.Clear();
            track.why = nullptr;
            if (plan.state.ending == guid)
                plan.state.ending.Clear();
        }
        return;
    }

    if (!track.held)
        return;

    int32 const leftMs = Until(track.endsAt, plan.now);
    bool const early = leftMs > static_cast<int32>(SPEED_KILL_EARLY_END_MS);
    track.held = false;
    track.freedAt = plan.now;
    if (!track.next.IsEmpty())
    {
        track.warlock = track.next;
        track.next.Clear();
    }
    Note(plan.bot, "malygos.sk.free",
         Acore::StringFormat("spark={} left={} why={} dist={:.1f}", SparkId(guid), std::max(0, leftMs),
                             !early ? "end" : track.why ? track.why : "early", track.bossDist));
}

void UpdateTracks(Plan& plan)
{
    State& state = plan.state;
    std::vector<Unit*> seen;
    GetEoECreatures(plan.bot, NPC_POWER_SPARK, seen);
    for (Unit* unit : seen)
    {
        SparkTrack& track = state.sparks[unit->GetGUID()];
        if (!track.seenAt)
            track.seenAt = plan.now;
    }

    for (auto& [guid, track] : state.sparks)
    {
        if (track.dead || track.gone)
            continue;

        Unit* spark = ObjectAccessor::GetUnit(*plan.bot, guid);
        if (!spark || !spark->IsAlive())
        {
            track.gone = true;
            track.held = false;
            bool const reached = track.bossDist <= SPEED_KILL_LEAK_DISTANCE;
            Note(plan.bot, reached ? "malygos.sk.leak" : "malygos.sk.lost",
                 Acore::StringFormat("spark={} hp={:.2f} half={} dist={:.1f}", SparkId(guid),
                                     plan.boss->GetHealthPct(), state.halfAt ? 1 : 0, track.bossDist));
        }
        else
        {
            track.bossDist = spark->GetExactDist(plan.boss);
            track.spotDist = spark->GetExactDist2d(plan.places.pool.first, plan.places.pool.second);
            if (!IsLivePowerSpark(spark))
            {
                track.dead = true;
                track.held = false;
                Note(plan.bot, "malygos.sk.kill",
                     Acore::StringFormat("spark={} pool={:.1f} dist={:.1f}", SparkId(guid), track.spotDist,
                                         track.bossDist));
            }
        }

        if (track.dead || track.gone)
        {
            if (state.ending == guid)
                state.ending.Clear();
            continue;
        }

        uint32 const sinceGrip = track.grippedAt ? getMSTimeDiff(track.grippedAt, plan.now) : 0;
        if (sinceGrip >= SPEED_KILL_GRIP_FLIGHT_MS || (sinceGrip >= SPEED_KILL_GRIP_MISS_MS && !IsGripFlying(spark)))
        {
            if (track.spotDist > SPEED_KILL_SPOT_RADIUS)
                Note(plan.bot, "malygos.sk.miss", Acore::StringFormat("spark={}", SparkId(guid)));
            track.grippedAt = 0;
        }

        UpdateHeld(plan, guid, track, spark);
        plan.live.push_back({spark, guid, &track, spark->GetExactDist2d(plan.boss)});
    }

    std::sort(plan.live.begin(), plan.live.end(), [](LiveSpark const& left, LiveSpark const& right)
    {
        return left.bossFlat < right.bossFlat;
    });

    state.alert = (state.releasedAt && !state.burnAt) || !state.ending.IsEmpty();
    for (LiveSpark const& spark : plan.live)
    {
        if (spark.track->held)
            continue;

        state.alert = true;
        if (!AtSpot(*spark.track, plan.now))
            plan.walking = true;
    }
}

Order& Give(Plan& plan, Player* who, Job job, LiveSpark const& spark, uint32 at)
{
    plan.busy.insert(who->GetGUID());
    Order& order = plan.state.orders[who->GetGUID()];
    order = Order();
    order.job = job;
    order.spark = spark.guid;
    order.at = at;
    return order;
}

Player* PickKnight(Plan const& plan, uint32 at, ObjectGuid const& preferred)
{
    Player* best = nullptr;
    for (ObjectGuid const& guid : plan.state.knights)
    {
        if (plan.busy.count(guid))
            continue;

        Player* knight = ActingMember(plan.bot, guid);
        if (!knight || !ReadyBy(knight, SPELL_DEATH_GRIP, at, plan.now))
            continue;

        if (guid == preferred)
            return knight;
        if (!best)
            best = knight;
    }
    return best;
}

bool OwnsAnother(State const& state, ObjectGuid const& warlock, ObjectGuid const& spark)
{
    for (auto const& [guid, track] : state.sparks)
    {
        if (guid != spark && !track.dead && !track.gone && track.warlock == warlock)
            return true;
    }
    return false;
}

Player* AssignWarlock(Plan& plan, LiveSpark const& spark)
{
    SparkTrack& track = *spark.track;
    if (!track.warlock.IsEmpty() && (track.held || !OwnsAnother(plan.state, track.warlock, spark.guid)))
    {
        Player* warlock = ActingMember(plan.bot, track.warlock);
        if (warlock && IsListed(plan.state.warlocks, warlock) && !plan.busy.count(track.warlock))
            return warlock;
    }

    Player* best = nullptr;
    float bestDist = 0.0f;
    for (ObjectGuid const& guid : plan.state.warlocks)
    {
        if (plan.busy.count(guid) || OwnsAnother(plan.state, guid, spark.guid))
            continue;

        Player* warlock = ActingMember(plan.bot, guid);
        if (!warlock)
            continue;

        float const dist = warlock->GetExactDist2d(spark.unit);
        if (!best || dist < bestDist)
        {
            best = warlock;
            bestDist = dist;
        }
    }

    if (best || !track.held)
        track.warlock = best ? best->GetGUID() : ObjectGuid::Empty;
    return best;
}

Player* SpareWarlock(Plan const& plan, LiveSpark const& spark, uint32 at)
{
    for (ObjectGuid const& guid : plan.state.warlocks)
    {
        if (plan.busy.count(guid) || guid == spark.track->warlock || OwnsAnother(plan.state, guid, spark.guid))
            continue;

        Player* warlock = ActingMember(plan.bot, guid);
        SpellInfo const* info = warlock ? sSpellMgr->GetSpellInfo(BanishSpell(warlock)) : nullptr;
        if (!info || !EncounterHelpers::IsInSpellReach(warlock, spark.unit, info->Id))
            continue;

        int32 const startIn = Until(at + SPEED_KILL_REFRESH_LAG_MS - BanishCastMs(warlock), plan.now);
        if (static_cast<int32>(warlock->GetSpellHistory()->GetRemainingGlobalCooldown(info)) <= std::max(0, startIn))
            return warlock;
    }
    return nullptr;
}

bool CanChainBy(Player* knight, LiveSpark const& spark, uint32 at, uint32 now)
{
    SpellInfo const* chains = sSpellMgr->GetSpellInfo(SPELL_CHAINS_OF_ICE);
    bool const inReach = spark.track->grippedAt || knight->GetExactDist2d(spark.unit) <= SPEED_KILL_CHAINS_REACH;
    return chains && knight->HasSpell(SPELL_CHAINS_OF_ICE) && inReach && FrostRuneBy(knight, at, now) &&
           static_cast<int32>(knight->GetSpellHistory()->GetRemainingGlobalCooldown(chains)) <=
               std::max(0, Until(at, now)) + static_cast<int32>(SPEED_KILL_EARLY_END_MS);
}

bool AnyChainBy(Plan const& plan, LiveSpark const& spark, uint32 at)
{
    return std::any_of(plan.state.knights.begin(), plan.state.knights.end(), [&](ObjectGuid const& guid)
    {
        Player* knight = plan.busy.count(guid) ? nullptr : ActingMember(plan.bot, guid);
        return knight && CanChainBy(knight, spark, at, plan.now);
    });
}

void Restrain(Plan& plan, LiveSpark const& spark, uint32 at, bool withHelpers)
{
    if (!spark.track->held && (spark.unit->HasAura(SPELL_CHAINS_OF_ICE) || spark.unit->HasRootAura() ||
                               spark.unit->HasStunAura()))
        return;

    std::vector<ObjectGuid> knights = plan.state.knights;
    std::stable_partition(knights.begin(), knights.end(),
                          [&spark](ObjectGuid const& guid) { return guid == spark.track->gripper; });
    for (ObjectGuid const& guid : knights)
    {
        Player* knight = plan.busy.count(guid) ? nullptr : ActingMember(plan.bot, guid);
        if (!knight || !CanChainBy(knight, spark, at, plan.now))
            continue;

        Give(plan, knight, Job::Chains, spark, at);
        return;
    }

    if (!withHelpers || spark.track->held || Until(at, plan.now) > 0 || IsGripFlying(spark.unit))
        return;

    for (ObjectGuid const& guid : plan.state.helpers)
    {
        Player* helper = plan.busy.count(guid) ? nullptr : ActingMember(plan.bot, guid);
        PlayerbotAI* helperAI = helper ? GET_PLAYERBOT_AI(helper) : nullptr;
        bool const paladin = helper && helper->IsClass(CLASS_PALADIN);
        if (!helperAI ||
            helper->GetExactDist2d(spark.unit) > (paladin ? SPEED_KILL_STUN_REACH : SPEED_KILL_NOVA_REACH))
            continue;

        uint32 const spellId = SpellNamed(helperAI, paladin ? "hammer of justice" : "frost nova");
        if (!spellId || helper->GetSpellHistory()->HasCooldown(spellId))
            continue;

        Give(plan, helper, paladin ? Job::Stun : Job::Nova, spark, plan.now);
        return;
    }
}

bool RaidOnSpot(Plan const& plan)
{
    Group* group = plan.bot->GetGroup();
    if (!group)
        return false;

    uint32 there = 0;
    uint32 total = 0;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !GET_PLAYERBOT_AI(member) || !member->IsAlive() || !member->IsInMap(plan.bot) ||
            !IsRaidDpsBot(member) || (member->IsClass(CLASS_HUNTER) && PlayerbotAI::IsRanged(member)))
            continue;

        ++total;
        if (member->GetExactDist2d(plan.places.pool.first, plan.places.pool.second) <= SPEED_KILL_ON_SPOT_RADIUS)
            ++there;
    }
    return total && static_cast<float>(there) >= SPEED_KILL_ON_SPOT_SHARE * static_cast<float>(total);
}

bool TryRelease(Plan& plan)
{
    State& state = plan.state;
    if (state.releasedAt)
        return true;
    if (!state.halfAt && (!state.holdAt || state.vortex))
        return false;

    uint32 held = 0;
    uint32 away = 0;
    uint32 loose = 0;
    for (LiveSpark const& spark : plan.live)
    {
        bool const atSpot = AtSpot(*spark.track, plan.now);
        if (spark.track->held)
            ++(atSpot ? held : away);
        else if (atSpot)
            ++loose;
    }

    uint32 grips = 0;
    for (ObjectGuid const& guid : state.knights)
    {
        Player* knight = ActingMember(plan.bot, guid);
        if (knight && ReadyBy(knight, SPELL_DEATH_GRIP, plan.now, plan.now))
            ++grips;
    }

    uint32 const pools = CountPools(plan.bot, plan.places.pool, SPEED_KILL_POOL_LEFT_MS);
    int32 const vortexIn = Until(state.nextVortexAt, plan.now);
    if (!state.halfAt)
    {
        if (vortexIn < static_cast<int32>(SPEED_KILL_RELEASE_VORTEX_MS))
            return false;

        uint32 const have = held + loose + pools + std::min(away, grips);
        uint32 need = SPEED_KILL_FLOOR_POOLS;
        if (state.warlocks.size() >= SPEED_KILL_FULL_WARLOCKS)
        {
            bool const canWait = plan.walking && vortexIn > static_cast<int32>(SPEED_KILL_ARRIVAL_WAIT_MS +
                                                                              SPEED_KILL_RELEASE_VORTEX_MS);
            if (!state.waitedVortex || canWait)
                ++need;
        }

        if (have < need || !RaidOnSpot(plan))
            return false;
    }

    state.releasedAt = plan.now;
    for (auto& [guid, track] : state.sparks)
        track.doomed = track.stray = false;

    uint32 turnAt = plan.now;
    for (LiveSpark const& spark : plan.live)
    {
        if (!spark.track->held)
            continue;

        spark.track->turnAt = turnAt;
        turnAt += state.halfAt ? 0 : SPEED_KILL_RELEASE_GAP_MS;
    }

    Note(plan.bot, "malygos.sk.release",
         Acore::StringFormat("hp={:.2f} held={} away={} loose={} pools={} warlocks={} vortex={}",
                             plan.boss->GetHealthPct(), held, away, loose, pools, state.warlocks.size(), vortexIn));
    NoteSpentCooldowns(plan.bot);
    return true;
}

void PlanRelease(Plan& plan)
{
    std::map<ObjectGuid, uint32> freeAt;
    for (LiveSpark const& spark : plan.live)
    {
        SparkTrack& track = *spark.track;
        Player* warlock = ActingMember(plan.bot, track.warlock);
        uint32 castLeftMs = 0;
        bool const casting = warlock && CastingBanishOn(warlock, spark.guid, castLeftMs);
        if (track.held)
        {
            track.why = "release";
            if (warlock && IsListed(plan.state.warlocks, warlock))
            {
                Order& order = Give(plan, warlock, Job::Banish, spark, track.turnAt);
                order.endsHold = true;
                StepToward(order, plan.places.pool, PositionOf(spark.unit), SPEED_KILL_BANISH_STAND_REACH);
            }
            uint32 const endsIn = static_cast<uint32>(std::max(0, Until(track.endsAt, plan.now)));
            if (casting || endsIn <= SPEED_KILL_RELEASE_GAP_MS)
                freeAt[spark.guid] = plan.now + (casting ? std::min(castLeftMs, endsIn) : endsIn);
        }
        else
        {
            freeAt[spark.guid] = plan.now;
            if (casting)
                warlock->InterruptNonMeleeSpells(false);
        }

        if (!AtSpot(track, plan.now))
        {
            if (Player* knight = PickKnight(plan, plan.now, track.gripper))
                StepToward(Give(plan, knight, Job::Grip, spark, plan.now), plan.places.knight, PositionOf(spark.unit),
                           SPEED_KILL_GRIP_STAND_REACH);
        }
    }

    for (bool const held : {false, true})
    {
        for (LiveSpark const& spark : plan.live)
        {
            auto const free = freeAt.find(spark.guid);
            if (spark.track->held != held || !AtSpot(*spark.track, plan.now) || free == freeAt.end())
                continue;

            bool const close = spark.track->bossDist < SPEED_KILL_RELEASE_GRIP_DISTANCE && !spark.track->grippedAt;
            if (Player* knight = close ? PickKnight(plan, free->second, spark.track->gripper) : nullptr)
                Give(plan, knight, Job::Grip, spark, free->second);
            else
                Restrain(plan, spark, free->second, true);
        }
    }
}

void CarryOnEnding(Plan& plan, LiveSpark const& spark, Player* warlock, uint32 castLeftMs)
{
    SparkTrack const& track = *spark.track;
    Spot const at = PositionOf(spark.unit);
    uint32 const endsAt = plan.now + castLeftMs;
    Give(plan, warlock, Job::Banish, spark, plan.now).endsHold = true;

    Player* knight = plan.busy.count(track.fetcher) ? nullptr : ActingMember(plan.bot, track.fetcher);
    if (knight && ReadyBy(knight, SPELL_DEATH_GRIP, endsAt, plan.now))
        StepToward(Give(plan, knight, Job::Grip, spark, endsAt), plan.places.knight, at, SPEED_KILL_GRIP_STAND_REACH);
    else
        knight = nullptr;

    if (Player* next = plan.busy.count(track.next) ? nullptr : ActingMember(plan.bot, track.next))
    {
        uint32 const lagMs = SPEED_KILL_REFRESH_LAG_MS + (knight ? SPEED_KILL_GRIP_LAND_MS : 0);
        StepToward(Give(plan, next, Job::Banish, spark, endsAt + lagMs - BanishCastMs(next)), plan.places.pool, at,
                   SPEED_KILL_BANISH_STAND_REACH);
    }

    if (!knight)
        Restrain(plan, spark, endsAt, false);
}

char const* EndEarly(Plan& plan, LiveSpark const& spark, uint32 castMs, bool fetch, bool renew)
{
    SparkTrack& track = *spark.track;
    uint32 const endsAt = plan.now + castMs;
    char const* why = nullptr;
    Player* knight = nullptr;
    if (fetch && (renew || (!plan.walking && Until(plan.state.nextVortexAt, plan.now) >
                                                 static_cast<int32>(SPEED_KILL_FETCH_VORTEX_MS))))
    {
        knight = PickKnight(plan, endsAt, track.gripper);
        if (knight)
        {
            Order& order = Give(plan, knight, Job::Grip, spark, endsAt);
            StepToward(order, plan.places.knight, PositionOf(spark.unit), SPEED_KILL_GRIP_STAND_REACH);
            if (IsPlaced(knight, order, plan.places) && knight->GetExactDist2d(spark.unit) <= SPEED_KILL_GRIP_REACH)
                why = renew ? "vortex" : "fetch";
        }
    }

    Player* next = why || renew ? SpareWarlock(plan, spark, endsAt) : nullptr;
    if (!why && renew &&
        (next || AnyChainBy(plan, spark, endsAt) || spark.bossFlat - WalkedIn(castMs) >= SPEED_KILL_RENEW_FLOOR))
        why = "vortex";
    if (!why)
        return nullptr;

    track.next = next ? next->GetGUID() : ObjectGuid::Empty;
    track.fetcher = knight ? knight->GetGUID() : ObjectGuid::Empty;
    return why;
}

void PlanHeld(Plan& plan, LiveSpark const& spark)
{
    State& state = plan.state;
    SparkTrack& track = *spark.track;
    ObjectGuid const caster = track.warlock;
    Player* warlock = AssignWarlock(plan, spark);
    if (!warlock)
        return;

    int32 const left = Until(track.endsAt, plan.now);
    if (state.ending == spark.guid)
    {
        uint32 castLeftMs = 0;
        if (left > static_cast<int32>(SPEED_KILL_EARLY_END_MS) && CastingBanishOn(warlock, spark.guid, castLeftMs))
        {
            CarryOnEnding(plan, spark, warlock, castLeftMs);
            return;
        }
        state.ending.Clear();
        track.next.Clear();
        track.fetcher.Clear();
    }

    int32 const vortexIn = Until(state.nextVortexAt, plan.now);
    int32 const landsIn = left + static_cast<int32>(SPEED_KILL_REFRESH_LAG_MS);
    uint32 const castMs = BanishCastMs(warlock);
    Spot const at = PositionOf(spark.unit);
    bool const atSpot = AtSpot(track, plan.now);
    bool const fetch = (!atSpot || track.bossDist < SPEED_KILL_REGRIP_DISTANCE) &&
                       spark.unit->GetExactDist2d(plan.places.knight.first, plan.places.knight.second) <=
                           SPEED_KILL_GRIP_REACH + SPEED_KILL_GRIP_STEP;
    bool const renew = left < vortexIn + static_cast<int32>(SPEED_KILL_VORTEX_COVER_MS) &&
                       landsIn + static_cast<int32>(SPEED_KILL_VORTEX_GUARD_MS) > vortexIn &&
                       vortexIn <= static_cast<int32>(SPEED_KILL_VORTEX_RENEW_FROM_MS) &&
                       vortexIn > static_cast<int32>(SPEED_KILL_VORTEX_RENEW_UNTIL_MS);

    if (!state.vortex && state.ending.IsEmpty() && warlock->GetGUID() == caster &&
        left > static_cast<int32>(SPEED_KILL_FETCH_MIN_LEFT_MS) &&
        EncounterHelpers::IsInSpellReach(warlock, spark.unit, BanishSpell(warlock)))
    {
        if (char const* why = EndEarly(plan, spark, castMs, fetch, renew))
        {
            state.ending = spark.guid;
            track.why = why;
            Order& order = Give(plan, warlock, Job::Banish, spark, plan.now);
            order.endsHold = true;
            StepToward(order, plan.places.pool, at, SPEED_KILL_BANISH_STAND_REACH);
            return;
        }
    }

    bool const nearEnd = left < static_cast<int32>(SPEED_KILL_RUNE_LEAD_MS);
    if (fetch && nearEnd)
    {
        if (Player* knight = PickKnight(plan, track.endsAt, track.gripper))
        {
            StepToward(Give(plan, knight, Job::Grip, spark, track.endsAt), plan.places.knight, at,
                       SPEED_KILL_GRIP_STAND_REACH);
            Give(plan, warlock, Job::Ready, spark, track.endsAt);
            return;
        }
    }

    Order& order = Give(plan, warlock, Job::Banish, spark, track.endsAt + SPEED_KILL_REFRESH_LAG_MS - castMs);
    if (!atSpot)
    {
        float const entry = EntryDistance(plan.boss, spark.unit, plan.places.knight,
                                          SPEED_KILL_GRIP_REACH + SPEED_KILL_GRIP_STEP);
        float const land = std::clamp(entry - 1.0f, SPEED_KILL_WALK_BANISH_NEAR, SPEED_KILL_WALK_BANISH_FAR);
        uint32 const walkMs = WalkMs(spark.bossFlat, land);
        order.at = track.endsAt + std::max(walkMs, SPEED_KILL_REFRESH_LAG_MS) - castMs;
        if (nearEnd || renew)
            StepToward(order, plan.places.pool, at, SPEED_KILL_BANISH_STAND_REACH);
    }
    else if (nearEnd)
        Restrain(plan, spark, track.endsAt, false);
}

void PlanAtSpot(Plan& plan, LiveSpark const& spark)
{
    State& state = plan.state;
    SparkTrack& track = *spark.track;
    track.stray = false;

    Player* warlock = AssignWarlock(plan, spark);
    if (!warlock)
    {
        if (!track.looseAt)
            track.looseAt = plan.now;
        bool const spare = std::any_of(state.warlocks.begin(), state.warlocks.end(), [&](ObjectGuid const& guid)
        { return !OwnsAnother(state, guid, spark.guid); });
        bool const releasable = state.holdAt && !state.vortex &&
                                Until(state.nextVortexAt, plan.now) >= static_cast<int32>(SPEED_KILL_RELEASE_VORTEX_MS);
        if (!spare && (!releasable || getMSTimeDiff(track.looseAt, plan.now) > SPEED_KILL_DOOM_WAIT_MS))
            track.doomed = true;
        Restrain(plan, spark, plan.now, true);
        return;
    }

    track.doomed = false;
    uint32 landsIn = BanishCastMs(warlock);
    CastingBanishOn(warlock, spark.guid, landsIn);
    if (track.bossDist < SPEED_KILL_REGRIP_DISTANCE && !track.grippedAt && landsIn > SPEED_KILL_STAND_LEAD_MS)
    {
        if (Player* knight = PickKnight(plan, plan.now, track.gripper))
            Give(plan, knight, Job::Grip, spark, plan.now);
    }

    Give(plan, warlock, Job::Banish, spark, plan.now);
    Restrain(plan, spark, plan.now, landsIn > SPEED_KILL_HELPER_FROM_MS);
}

void PlanWalking(Plan& plan, LiveSpark const& spark)
{
    State const& state = plan.state;
    SparkTrack& track = *spark.track;
    Player* warlock = AssignWarlock(plan, spark);
    float const flat = spark.bossFlat;

    uint32 castMs = warlock ? BanishCastMs(warlock) : 0;
    if (warlock && CastingBanishOn(warlock, spark.guid, castMs) &&
        flat - WalkedIn(castMs) >= SPEED_KILL_WALK_BANISH_LATEST)
    {
        track.stray = false;
        Give(plan, warlock, Job::Banish, spark, plan.now);
        Player* fetcher = plan.busy.count(track.fetcher) ? nullptr : ActingMember(plan.bot, track.fetcher);
        if (fetcher && castMs >= SPEED_KILL_GRIP_LAND_MS && ReadyBy(fetcher, SPELL_DEATH_GRIP, plan.now, plan.now))
            StepToward(Give(plan, fetcher, Job::Grip, spark, plan.now), plan.places.knight, PositionOf(spark.unit),
                       SPEED_KILL_GRIP_STAND_REACH);
        return;
    }

    float entry = EntryDistance(plan.boss, spark.unit, plan.places.knight, SPEED_KILL_GRIP_REACH);
    if (entry - POWER_SPARK_BUFF_RADIUS < SPEED_KILL_GRIP_WINDOW)
        entry = EntryDistance(plan.boss, spark.unit, plan.places.knight, SPEED_KILL_GRIP_REACH + SPEED_KILL_GRIP_STEP);
    bool const wide = entry - POWER_SPARK_BUFF_RADIUS >= SPEED_KILL_GRIP_WINDOW;
    uint32 const arriveMs = WalkMs(flat, entry);

    castMs = warlock ? BanishCastMs(warlock) : 0;
    int32 const vortexIn = Until(state.nextVortexAt, plan.now);
    float const stopsAt = flat - SPEED_KILL_SPARK_SPEED *
                                     static_cast<float>(vortexIn + static_cast<int32>(SPEED_KILL_VORTEX_WALK_MS)) /
                                     IN_MILLISECONDS;
    if (warlock && !state.vortex && vortexIn < static_cast<int32>(SPEED_KILL_VORTEX_AHEAD_MS) &&
        stopsAt < SPEED_KILL_VORTEX_STOP_DISTANCE &&
        static_cast<int32>(arriveMs) > vortexIn - static_cast<int32>(SPEED_KILL_VORTEX_GRIP_MS))
    {
        int32 const startIn = std::max(0, vortexIn - static_cast<int32>(castMs + SPEED_KILL_VORTEX_LAND_MS));
        float const there = flat - SPEED_KILL_SPARK_SPEED * static_cast<float>(startIn) / IN_MILLISECONDS;
        if (there - WalkedIn(castMs) >= SPEED_KILL_WALK_BANISH_LATEST)
        {
            track.stray = false;
            StepToward(Give(plan, warlock, Job::Banish, spark, plan.now + startIn), plan.places.pool,
                       OnLine(plan.boss, spark, there), SPEED_KILL_BANISH_STAND_REACH);
            return;
        }
    }

    if (entry > POWER_SPARK_BUFF_RADIUS && (wide || flat <= entry + 1.0f || !warlock))
    {
        uint32 const arriveAt = plan.now + arriveMs;
        if (Player* knight = PickKnight(plan, arriveAt, track.gripper))
        {
            track.stray = false;
            Order& order = Give(plan, knight, Job::Grip, spark, arriveAt);
            if (flat <= SPEED_KILL_FORWARD_FROM)
                StepToward(order, plan.places.knight, OnLine(plan.boss, spark, std::min(flat, entry)),
                           SPEED_KILL_GRIP_STAND_REACH);
            if (warlock)
                Give(plan, warlock, Job::Ready, spark, arriveAt);
            return;
        }
    }

    if (warlock && flat - WalkedIn(castMs) >= SPEED_KILL_WALK_BANISH_LATEST)
    {
        float const start = std::clamp(entry - 1.0f, SPEED_KILL_WALK_BANISH_NEAR, SPEED_KILL_WALK_BANISH_FAR) +
                            WalkedIn(castMs);
        track.stray = false;
        Order& order = Give(plan, warlock, Job::Banish, spark, plan.now + WalkMs(flat, start));
        if (flat <= SPEED_KILL_FORWARD_FROM)
            StepToward(order, plan.places.pool, OnLine(plan.boss, spark, std::min(flat, start)),
                       SPEED_KILL_BANISH_STAND_REACH);
        return;
    }

    track.stray = flat <= SPEED_KILL_STRAY_DISTANCE;
}

void UpdateBurn(Plan& plan)
{
    State& state = plan.state;
    if (!state.releasedAt || state.burnAt)
        return;

    uint32 const since = getMSTimeDiff(state.releasedAt, plan.now);
    bool left = false;
    for (LiveSpark const& spark : plan.live)
        left = left || spark.track->held || AtSpot(*spark.track, plan.now);
    if (since < SPEED_KILL_BURN_MIN_MS || (left && since < SPEED_KILL_BURN_MAX_MS))
        return;

    state.burnAt = plan.now;
    state.burnSpot = plan.places.pool;
    uint8 const pools = CountPools(plan.bot, plan.places.pool, 0, &state.burnSpot);
    Note(plan.bot, "malygos.sk.burn",
         Acore::StringFormat("hp={:.2f} pools={} after={}", plan.boss->GetHealthPct(), pools, since));
}

bool CastDuty(PlayerbotAI* botAI, uint32 spellId, Unit* target)
{
    Player* bot = botAI->GetBot();
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    if (!info || bot->GetSpellHistory()->HasCooldown(spellId) ||
        bot->GetSpellHistory()->GetRemainingGlobalCooldown(info) > 0)
        return false;

    if (target != bot && !EncounterHelpers::IsInSpellReach(bot, target, spellId))
        return false;

    if (bot->IsNonMeleeSpellCast(false, false, true))
        bot->InterruptNonMeleeSpells(false);
    if (bot->isMoving() && info->CalcCastTime(bot) > 0)
        bot->StopMoving();

    return botAI->CastSpell(spellId, target);
}

void CarryOut(PlayerbotAI* botAI, State& state, Order const& order, uint32 now)
{
    Player* bot = botAI->GetBot();
    auto const found = state.sparks.find(order.spark);
    Unit* spark = ObjectAccessor::GetUnit(*bot, order.spark);
    Unit* boss = GetMalygos(bot);
    if (!boss || !spark || !IsLivePowerSpark(spark) || found == state.sparks.end())
        return;

    SparkTrack& track = found->second;
    bool const banished = IsHeldByBanish(spark);
    bool const due = Until(order.at, now) <= 0;
    switch (order.job)
    {
        case Job::Ready:
            break;
        case Job::Banish:
        {
            uint32 leftMs = 0;
            uint32 const landMs = BanishCastMs(bot) + (order.endsHold ? SPEED_KILL_REFRESH_LAG_MS : 0);
            if (due && !CastingBanishOn(bot, order.spark, leftMs) &&
                OwnBanishOutlasts(bot, spark, landMs) == order.endsHold)
                CastDuty(botAI, BanishSpell(bot), spark);
            break;
        }
        case Job::Grip:
        {
            bool const late = track.bossDist <= SPEED_KILL_LEAK_DISTANCE;
            if (banished || (!late && !IsPlaced(bot, order, GetPlaces(bot))) ||
                bot->GetExactDist2d(boss) < SPEED_KILL_GRIP_NEAREST)
                break;

            float const from = bot->GetExactDist2d(spark);
            if (CastDuty(botAI, SPELL_DEATH_GRIP, spark))
            {
                track.grippedAt = now;
                track.gripper = bot->GetGUID();
                Note(bot, "malygos.sk.grip",
                     Acore::StringFormat("spark={} from={:.1f} dist={:.1f}", SparkId(order.spark), from,
                                         track.bossDist));
            }
            break;
        }
        case Job::Chains:
            if (!banished && !spark->HasAura(SPELL_CHAINS_OF_ICE))
                CastDuty(botAI, SPELL_CHAINS_OF_ICE, spark);
            break;
        case Job::Stun:
            if (!banished)
                CastDuty(botAI, SpellNamed(botAI, "hammer of justice"), spark);
            break;
        case Job::Nova:
            if (!banished)
                CastDuty(botAI, SpellNamed(botAI, "frost nova"), bot);
            break;
    }
}

void ArmPulse(PlayerbotAI* botAI, State& state, uint32 delayMs);

void Pulse(Player* bot, uint32 token)
{
    if (!bot->IsInWorld() || bot->GetMapId() != EOE_MAP_ID || !bot->GetInstanceId())
        return;

    State* state = FindState(bot);
    PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
    if (!state || !botAI)
        return;

    auto const armed = state->pulses.find(bot->GetGUID());
    if (armed == state->pulses.end() || armed->second != token)
        return;

    state->pulses.erase(armed);
    RaidObs::BotContext const obsBot(bot);
    if (!MalygosSpeedKillRuns(bot))
        return;

    uint32 const now = getMSTime();
    uint32 delayMs = state->alert ? SPEED_KILL_PULSE_MS : SPEED_KILL_IDLE_PULSE_MS;
    auto const found = state->orders.find(bot->GetGUID());
    if (found != state->orders.end() && ActingMember(bot, bot->GetGUID()))
    {
        Order const order = found->second;
        if (order.job == Job::Grip || Until(order.at, now) <= static_cast<int32>(SPEED_KILL_PULSE_LEAD_MS))
        {
            delayMs = SPEED_KILL_PULSE_MS;
            CarryOut(botAI, *state, order, now);
        }
    }

    ArmPulse(botAI, *state, delayMs);
}

void ArmPulse(PlayerbotAI* botAI, State& state, uint32 delayMs)
{
    Player* bot = botAI->GetBot();
    uint32 const token = getMSTime() + delayMs;
    state.pulses[bot->GetGUID()] = token;
    botAI->AddTimedEvent([bot, token] { Pulse(bot, token); }, delayMs);
}
}

uint32 BanishSpell(Player* warlock)
{
    if (warlock->HasSpell(SPELL_BANISH_RANK_2))
        return SPELL_BANISH_RANK_2;
    return warlock->HasSpell(SPELL_BANISH_RANK_1) ? SPELL_BANISH_RANK_1 : 0;
}

bool IsHeldByBanish(Unit* spark) { return BanishOn(spark) != nullptr; }

uint8 CountPools(Player* bot, Spot const& spot, uint32 minLeftMs, Spot* centre)
{
    std::vector<Unit*> sparks;
    GetEoECreatures(bot, NPC_POWER_SPARK, sparks);

    uint8 pools = 0;
    float x = 0.0f;
    float y = 0.0f;
    for (Unit* corpse : sparks)
    {
        Aura const* pool = IsLivePowerSpark(corpse) ? nullptr : corpse->GetAura(SPELL_POWER_SPARK_GROUND_BUFF);
        if (!pool || pool->GetDuration() < static_cast<int32>(minLeftMs) ||
            corpse->GetExactDist2d(spot.first, spot.second) > SPEED_KILL_SPOT_RADIUS)
            continue;

        ++pools;
        x += corpse->GetPositionX();
        y += corpse->GetPositionY();
    }

    if (centre && pools)
        *centre = {x / pools, y / pools};
    return pools;
}

void PlanSparks(Player* bot, State& state, Unit* boss, uint32 now)
{
    Plan plan{bot, state, boss, GetPlaces(bot), now, {}, {}, false};
    state.orders.clear();
    UpdateTracks(plan);

    SpellInfo const* banish = sSpellMgr->GetSpellInfo(SPELL_BANISH_RANK_2);
    for (LiveSpark const& spark : plan.live)
    {
        if (banish && !spark.track->held && !spark.track->freedAt && spark.unit->IsImmunedToSpell(banish))
            state.banishRefused = true;
    }
    if (state.banishRefused)
        return;

    if (TryRelease(plan))
    {
        PlanRelease(plan);
        UpdateBurn(plan);
        return;
    }

    ObjectGuid const ending = state.ending;
    for (LiveSpark const& spark : plan.live)
    {
        if (spark.track->held && spark.guid == ending)
            PlanHeld(plan, spark);
    }

    for (LiveSpark const& spark : plan.live)
    {
        if (spark.track->held)
            continue;

        if (AtSpot(*spark.track, now))
            PlanAtSpot(plan, spark);
        else
            PlanWalking(plan, spark);
    }

    std::vector<LiveSpark> held;
    std::copy_if(plan.live.begin(), plan.live.end(), std::back_inserter(held), [&ending](LiveSpark const& spark)
    { return spark.track->held && spark.guid != ending; });
    std::sort(held.begin(), held.end(), [now](LiveSpark const& left, LiveSpark const& right)
    {
        bool const leftAt = AtSpot(*left.track, now);
        bool const rightAt = AtSpot(*right.track, now);
        return leftAt != rightAt ? !leftAt : Until(left.track->endsAt, right.track->endsAt) < 0;
    });
    for (LiveSpark const& spark : held)
        PlanHeld(plan, spark);
}

void KeepPulsing(PlayerbotAI* botAI, State& state, uint32 now)
{
    Player* bot = botAI->GetBot();
    if (!IsListed(state.knights, bot) && !IsListed(state.warlocks, bot) && !IsListed(state.helpers, bot))
        return;

    auto const armed = state.pulses.find(bot->GetGUID());
    if (armed == state.pulses.end() ||
        Until(armed->second, now) < -static_cast<int32>(SPEED_KILL_PULSE_LOST_MS))
        ArmPulse(botAI, state, SPEED_KILL_PULSE_MS);
}
}
