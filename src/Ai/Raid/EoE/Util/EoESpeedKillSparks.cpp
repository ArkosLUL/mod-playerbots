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
#include <optional>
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
    bool swapping = false;
    uint8 pools = 0;
};

struct GripRoute
{
    Spot home;
    float entry = 0.0f;
    bool aside = false;
    bool walksIn = false;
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

float Apart(Spot const& left, Spot const& right)
{
    return std::hypot(left.first - right.first, left.second - right.second);
}

Spot Within(Spot const& spot, float radius)
{
    Spot const& centre = MALYGOS_CENTER_POSITION;
    float const out = Apart(spot, centre);
    if (out <= radius)
        return spot;

    float const part = radius / out;
    return {centre.first + (spot.first - centre.first) * part, centre.second + (spot.second - centre.second) * part};
}

float VortexRoom(Unit* boss, Unit* spark)
{
    return std::min(spark->GetExactDist2d(boss),
                    spark->GetExactDist2d(MALYGOS_CENTER_POSITION.first, MALYGOS_CENTER_POSITION.second));
}

bool FliesClear(Unit* boss, Spot const& from, Spot const& to, float slack = 0.0f)
{
    Spot const at = PositionOf(boss);
    float const dx = to.first - from.first;
    float const dy = to.second - from.second;
    float const along = (at.first - from.first) * dx + (at.second - from.second) * dy;
    float const part = std::clamp(along / std::max(dx * dx + dy * dy, EOE_DIRECTION_EPSILON), 0.0f, 1.0f);
    float const nearest = Apart({from.first + dx * part, from.second + dy * part}, at);
    return nearest >= std::min(SPEED_KILL_FLIGHT_CLEARANCE - slack, Apart(from, at) - 0.5f);
}

Spot SidePlace(Plan const& plan, Unit* spark)
{
    Spot const at = PositionOf(plan.boss);
    float const bearing = plan.places.bearing;
    float const lateral = (spark->GetPositionY() - at.second) * std::cos(bearing) -
                          (spark->GetPositionX() - at.first) * std::sin(bearing);
    float const angle = bearing + std::copysign(SPEED_KILL_SIDE_ANGLE, lateral);
    return Within({at.first + std::cos(angle) * SPEED_KILL_SIDE_DISTANCE,
                   at.second + std::sin(angle) * SPEED_KILL_SIDE_DISTANCE},
                  SPEED_KILL_SIDE_RADIUS);
}

GripRoute RouteFor(Plan const& plan, LiveSpark const& spark)
{
    Spot const& knight = plan.places.knight;
    float entry = EntryDistance(plan.boss, spark.unit, knight, SPEED_KILL_GRIP_REACH);
    if (entry - POWER_SPARK_BUFF_RADIUS < SPEED_KILL_GRIP_WINDOW)
        entry = EntryDistance(plan.boss, spark.unit, knight, SPEED_KILL_GRIP_REACH + SPEED_KILL_GRIP_STEP);
    if (entry - POWER_SPARK_BUFF_RADIUS >= SPEED_KILL_GRIP_WINDOW &&
        FliesClear(plan.boss, OnLine(plan.boss, spark, std::min(spark.bossFlat, entry)), knight))
        return {knight, entry, false};

    Spot const side = SidePlace(plan, spark.unit);
    return {side, EntryDistance(plan.boss, spark.unit, side, SPEED_KILL_GRIP_REACH), true};
}

std::optional<GripRoute> FetchRoute(Plan const& plan, LiveSpark const& spark, bool atSpot)
{
    Spot const at = PositionOf(spark.unit);
    float const reach = SPEED_KILL_GRIP_REACH + SPEED_KILL_GRIP_STEP;
    if (Apart(at, plan.places.knight) <= reach && FliesClear(plan.boss, at, plan.places.knight))
        return GripRoute{plan.places.knight, spark.bossFlat, false};
    if (atSpot)
        return std::nullopt;

    Spot const side = SidePlace(plan, spark.unit);
    float const off = Apart(at, side);
    if (off <= SPEED_KILL_SPOT_RADIUS || off > reach || !FliesClear(plan.boss, at, side))
        return std::nullopt;
    return GripRoute{side, spark.bossFlat, true};
}

std::optional<GripRoute> WalkInRoute(Plan const& plan, LiveSpark const& spark)
{
    GripRoute route = RouteFor(plan, spark);
    if (route.entry >= spark.bossFlat || route.entry - POWER_SPARK_BUFF_RADIUS < SPEED_KILL_GRIP_WINDOW ||
        !FliesClear(plan.boss, OnLine(plan.boss, spark, route.entry), route.home))
        return std::nullopt;

    route.walksIn = true;
    return route;
}

float WalkBanishAt(GripRoute const& route)
{
    return std::clamp(route.entry - 1.0f, SPEED_KILL_WALK_BANISH_NEAR, SPEED_KILL_WALK_BANISH_FAR);
}

void StepToward(Order& order, Spot const& home, Spot const& point, float reach, bool away = false)
{
    float const distance = Apart(home, point);
    if (distance <= reach && !away)
        return;

    float const part = std::max(0.0f, 1.0f - reach / std::max(distance, EOE_DIRECTION_EPSILON));
    order.forward = true;
    order.stand = Within({home.first + (point.first - home.first) * part,
                          home.second + (point.second - home.second) * part},
                         SPEED_KILL_STAND_RADIUS);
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
           (track.grippedAt && !track.aside && getMSTimeDiff(track.grippedAt, now) < SPEED_KILL_GRIP_FLIGHT_MS);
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
                             !early ? "end" : !track.spentFor.IsEmpty() ? "swap" : track.why ? track.why : "early",
                             track.bossDist));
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
            if (Apart(PositionOf(spark), track.landing) > SPEED_KILL_SPOT_RADIUS)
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

Order& GiveGrip(Plan& plan, Player* knight, LiveSpark const& spark, uint32 at, GripRoute const& route)
{
    Order& order = Give(plan, knight, Job::Grip, spark, at);
    order.aside = route.aside;
    spark.track->gripper = knight->GetGUID();
    return order;
}

Order& GiveFetch(Plan& plan, Player* knight, LiveSpark const& spark, uint32 at, GripRoute const& route)
{
    Order& order = GiveGrip(plan, knight, spark, at, route);
    StepToward(order, route.home, OnLine(plan.boss, spark, route.entry), SPEED_KILL_GRIP_STAND_REACH, route.aside);
    return order;
}

void GiveReady(Plan& plan, Player* warlock, LiveSpark const& spark, uint32 at, bool forward, Spot const& point)
{
    Order& order = Give(plan, warlock, Job::Ready, spark, at);
    if (forward)
        StepToward(order, plan.places.pool, point, SPEED_KILL_BANISH_STAND_REACH);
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

Player* KnightSentTo(Plan const& plan, LiveSpark const& spark)
{
    auto const sent = plan.state.orders.find(spark.track->gripper);
    if (sent == plan.state.orders.end() || sent->second.job != Job::Grip || sent->second.spark != spark.guid)
        return nullptr;
    return ActingMember(plan.bot, spark.track->gripper);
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

bool IsSlowed(Unit* spark)
{
    return spark->GetMaxNegativeAuraModifier(SPELL_AURA_MOD_DECREASE_SPEED) <= -SPEED_KILL_CHAINS_SLOW_PCT;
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
    if (!spark.track->held &&
        (IsSlowed(spark.unit) || spark.unit->HasRootAura() || spark.unit->HasStunAura()))
        return;

    std::vector<ObjectGuid> knights = plan.state.knights;
    std::stable_partition(knights.begin(), knights.end(),
                          [&spark](ObjectGuid const& guid) { return guid == spark.track->gripper; });
    for (ObjectGuid const& guid : knights)
    {
        Player* knight = plan.busy.count(guid) ? nullptr : ActingMember(plan.bot, guid);
        if (!knight || !CanChainBy(knight, spark, at, plan.now))
            continue;

        Order& order = Give(plan, knight, Job::Chains, spark, at);
        if (!spark.track->grippedAt)
            StepToward(order, plan.places.knight, PositionOf(spark.unit), SPEED_KILL_CHAINS_STAND_REACH);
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

void SendChainer(Plan& plan, LiveSpark const& spark, uint32 at)
{
    if (Apart(plan.places.knight, PositionOf(spark.unit)) > SPEED_KILL_CHAINS_FAR)
        return;

    for (ObjectGuid const& guid : plan.state.knights)
    {
        Player* knight = plan.busy.count(guid) ? nullptr : ActingMember(plan.bot, guid);
        if (!knight || !knight->HasSpell(SPELL_CHAINS_OF_ICE) || !FrostRuneBy(knight, at, plan.now))
            continue;

        StepToward(Give(plan, knight, Job::Chains, spark, at), plan.places.knight, PositionOf(spark.unit),
                   SPEED_KILL_CHAINS_STAND_REACH);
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

bool LeavesHeld(Plan const& plan, LiveSpark const& spark)
{
    if (AtSpot(*spark.track, plan.now))
        return false;

    std::optional<GripRoute> const route = FetchRoute(plan, spark, false);
    return !route || route->aside;
}

uint32 WantedPools(State const& state)
{
    return SPEED_KILL_FLOOR_POOLS + (state.warlocks.size() >= SPEED_KILL_FULL_WARLOCKS ? 1 : 0);
}

bool StopsWaiting(Plan const& plan, uint32 pools, int32 vortexIn)
{
    if (!plan.state.waitedVortex)
        return false;
    if (vortexIn <= static_cast<int32>(SPEED_KILL_RELEASE_VORTEX_MS + SPEED_KILL_LAST_CALL_MS))
        return true;

    return pools && std::all_of(plan.live.begin(), plan.live.end(), [&plan](LiveSpark const& spark)
    { return AtSpot(*spark.track, plan.now); });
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
        if (AtSpot(*spark.track, plan.now))
            ++(spark.track->held ? held : loose);
        else if (spark.track->held && !LeavesHeld(plan, spark))
            ++away;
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
        uint32 const need = StopsWaiting(plan, pools, vortexIn) ? SPEED_KILL_FLOOR_POOLS : WantedPools(state);
        bool const anyPools = getMSTimeDiff(state.landedAt, plan.now) >= SPEED_KILL_ANY_POOLS_MS;
        if ((have < need && !anyPools) || !RaidOnSpot(plan))
            return false;
    }

    state.releasedAt = plan.now;
    for (auto& [guid, track] : state.sparks)
        track.doomed = track.stray = false;

    uint32 kept = 0;
    uint32 turnAt = plan.now;
    for (LiveSpark const& spark : plan.live)
    {
        if (!spark.track->held)
            continue;

        if (!AtSpot(*spark.track, plan.now))
        {
            if (!grips || LeavesHeld(plan, spark))
            {
                spark.track->kept = true;
                ++kept;
                continue;
            }
            --grips;
        }

        spark.track->turnAt = turnAt;
        turnAt += state.halfAt ? 0 : SPEED_KILL_RELEASE_GAP_MS;
    }

    Note(plan.bot, "malygos.sk.release",
         Acore::StringFormat("hp={:.2f} held={} away={} loose={} pools={} warlocks={} vortex={} kept={} after={}",
                             plan.boss->GetHealthPct(), held, away, loose, pools, state.warlocks.size(), vortexIn, kept,
                             getMSTimeDiff(state.landedAt, plan.now)));
    NoteSpentCooldowns(plan.bot);
    return true;
}

void PlanWalking(Plan& plan, LiveSpark const& spark);

void KeepHeld(Plan& plan, LiveSpark const& spark)
{
    SparkTrack const& track = *spark.track;
    Player* warlock = plan.busy.count(track.warlock) ? nullptr : ActingMember(plan.bot, track.warlock);
    if (!warlock || !IsListed(plan.state.warlocks, warlock))
        return;

    Order& order = Give(plan, warlock, Job::Banish, spark,
                        track.endsAt + SPEED_KILL_REFRESH_LAG_MS - BanishCastMs(warlock));
    if (Until(track.endsAt, plan.now) < static_cast<int32>(SPEED_KILL_RUNE_LEAD_MS))
        StepToward(order, plan.places.pool, PositionOf(spark.unit), SPEED_KILL_BANISH_STAND_REACH);
}

void PlanRelease(Plan& plan)
{
    std::map<ObjectGuid, uint32> freeAt;
    std::vector<LiveSpark> kept;
    for (LiveSpark const& spark : plan.live)
    {
        SparkTrack& track = *spark.track;
        track.kept = track.kept || (!track.held && LeavesHeld(plan, spark));
        if (track.kept && !AtSpot(track, plan.now))
        {
            kept.push_back(spark);
            continue;
        }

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
                GiveFetch(plan, knight, spark, plan.now, {plan.places.knight, spark.bossFlat});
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

    if (plan.state.burnAt || plan.state.halfAt)
        return;

    for (LiveSpark const& spark : kept)
    {
        if (spark.track->held)
            KeepHeld(plan, spark);
        else
            PlanWalking(plan, spark);
    }
}

void CarryOnEnding(Plan& plan, LiveSpark const& spark, Player* warlock, uint32 castLeftMs)
{
    SparkTrack const& track = *spark.track;
    Spot const at = PositionOf(spark.unit);
    uint32 const endsAt = plan.now + castLeftMs;
    Give(plan, warlock, Job::Banish, spark, plan.now).endsHold = true;

    Player* knight = plan.busy.count(track.fetcher) ? nullptr : ActingMember(plan.bot, track.fetcher);
    std::optional<GripRoute> route = FetchRoute(plan, spark, AtSpot(track, plan.now));
    if (!route && track.next.IsEmpty())
        route = WalkInRoute(plan, spark);
    if (knight && route && ReadyBy(knight, SPELL_DEATH_GRIP, endsAt, plan.now))
        GiveFetch(plan, knight, spark, endsAt, *route);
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

char const* EndEarly(Plan& plan, LiveSpark const& spark, uint32 castMs, std::optional<GripRoute> const& fetch,
                     bool renew)
{
    SparkTrack& track = *spark.track;
    uint32 const endsAt = plan.now + castMs;
    char const* why = nullptr;
    Player* knight = nullptr;
    if (fetch && (renew || ((!plan.walking || plan.pools) && Until(plan.state.nextVortexAt, plan.now) >
                                                                 static_cast<int32>(SPEED_KILL_FETCH_VORTEX_MS))))
    {
        knight = PickKnight(plan, endsAt, track.gripper);
        if (knight)
        {
            Order const& order = GiveFetch(plan, knight, spark, endsAt, *fetch);
            Spot const from = OnLine(plan.boss, spark, fetch->entry);
            if (IsPlaced(knight, order, plan.places) &&
                (fetch->walksIn || Apart(from, PositionOf(knight)) <= SPEED_KILL_GRIP_REACH) &&
                FliesClear(plan.boss, from, PositionOf(knight), SPEED_KILL_FLIGHT_SLACK))
                why = renew ? "vortex" : "fetch";
            else if (Until(plan.state.nextVortexAt, endsAt) > static_cast<int32>(SPEED_KILL_VORTEX_RENEW_UNTIL_MS))
                return nullptr;
            else
                knight = nullptr;
        }
    }

    Player* next = renew || (why && !fetch->walksIn) ? SpareWarlock(plan, spark, endsAt) : nullptr;
    if (!why && renew)
    {
        float const room = VortexRoom(plan.boss, spark.unit) - WalkedIn(castMs);
        bool const lastCall =
            Until(plan.state.nextVortexAt, endsAt) <= static_cast<int32>(SPEED_KILL_VORTEX_UNCHAINED_MS);
        if (next || AnyChainBy(plan, spark, endsAt) || room >= SPEED_KILL_REGRIP_DISTANCE ||
            (lastCall && room >= SPEED_KILL_WALK_BANISH_LATEST))
            why = "vortex";
        else
            SendChainer(plan, spark, endsAt);
    }
    if (!why)
        return nullptr;

    track.next = next ? next->GetGUID() : ObjectGuid::Empty;
    track.fetcher = knight ? knight->GetGUID() : ObjectGuid::Empty;
    return why;
}

std::size_t GripsToSpot(Plan const& plan, LiveSpark const& spark)
{
    if (AtSpot(*spark.track, plan.now))
        return 0;
    if (!spark.track->held)
        return !spark.track->grippedAt && RouteFor(plan, spark).aside ? 2 : 1;

    std::optional<GripRoute> const route = FetchRoute(plan, spark, false);
    return !route || route->aside ? 2 : 1;
}

std::optional<uint32> GripsReadyIn(Plan const& plan, std::size_t grips)
{
    std::vector<uint32> readyIn;
    for (ObjectGuid const& guid : plan.state.knights)
    {
        if (Player* knight = ActingMember(plan.bot, guid))
            readyIn.push_back(knight->GetSpellHistory()->GetRemainingCooldown(SPELL_DEATH_GRIP));
    }
    if (!grips || readyIn.size() < grips)
        return std::nullopt;

    std::sort(readyIn.begin(), readyIn.end());
    return readyIn[grips - 1];
}

bool BringsNow(Plan const& plan, LiveSpark const& spark, uint32 castMs)
{
    State const& state = plan.state;
    if (!state.landings || state.vortex || (plan.walking && !plan.pools) ||
        Until(state.nextVortexAt, plan.now) <= static_cast<int32>(SPEED_KILL_BRING_VORTEX_MS))
        return false;

    std::optional<uint32> const readyIn = GripsReadyIn(plan, GripsToSpot(plan, spark));
    return readyIn && *readyIn <= castMs;
}

float RegripDistance(State const& state)
{
    return state.landings >= SPEED_KILL_LATE_REGRIP_LANDINGS ? SPEED_KILL_LATE_REGRIP_DISTANCE
                                                             : SPEED_KILL_REGRIP_DISTANCE;
}

void PlanHeld(Plan& plan, LiveSpark const& spark)
{
    State& state = plan.state;
    SparkTrack& track = *spark.track;
    if (!track.spentFor.IsEmpty())
    {
        Player* spender = ActingMember(plan.bot, track.warlock);
        uint32 leftMs = 0;
        if (spender && CastingBanishOn(spender, track.spentFor, leftMs))
            Restrain(plan, spark, plan.now + leftMs, false);
        return;
    }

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
    bool const renew = left < vortexIn + static_cast<int32>(SPEED_KILL_VORTEX_COVER_MS) &&
                       landsIn + static_cast<int32>(SPEED_KILL_VORTEX_GUARD_MS) > vortexIn &&
                       vortexIn <= static_cast<int32>(SPEED_KILL_VORTEX_RENEW_FROM_MS) &&
                       vortexIn > static_cast<int32>(SPEED_KILL_VORTEX_RENEW_UNTIL_MS);
    bool const brings = !renew && BringsNow(plan, spark, castMs);
    std::optional<GripRoute> fetch;
    if (!atSpot || VortexRoom(plan.boss, spark.unit) < RegripDistance(state))
        fetch = FetchRoute(plan, spark, atSpot);
    if (!fetch && brings)
        fetch = WalkInRoute(plan, spark);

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
            if (track.fetcher.IsEmpty())
                Restrain(plan, spark, plan.now + castMs, false);
            return;
        }
    }

    bool const nearEnd = left < static_cast<int32>(SPEED_KILL_RUNE_LEAD_MS);
    if (fetch && (nearEnd || brings))
    {
        Player* knight = KnightSentTo(plan, spark);
        if (!knight)
            knight = PickKnight(plan, brings ? plan.now + castMs : track.endsAt, track.gripper);
        if (knight)
            GiveFetch(plan, knight, spark, track.endsAt, *fetch);
        if (knight && nearEnd)
        {
            GiveReady(plan, warlock, spark, track.endsAt, brings, at);
            return;
        }
    }

    Order& order = Give(plan, warlock, Job::Banish, spark, track.endsAt + SPEED_KILL_REFRESH_LAG_MS - castMs);
    if (!atSpot)
    {
        uint32 const walkMs = WalkMs(spark.bossFlat, WalkBanishAt(RouteFor(plan, spark)));
        order.at = track.endsAt + std::max(walkMs, SPEED_KILL_REFRESH_LAG_MS) - castMs;
        if (nearEnd || renew || brings)
            StepToward(order, plan.places.pool, at, SPEED_KILL_BANISH_STAND_REACH);
    }
    else if (nearEnd)
        Restrain(plan, spark, track.endsAt, false);
}

void PlanSpent(Plan& plan, LiveSpark const& spark)
{
    spark.track->warlock.Clear();
    spark.track->doomed = true;
    Restrain(plan, spark, plan.now, true);
}

std::optional<uint32> SwapLandsIn(Plan const& plan, LiveSpark const& loose, uint32 castMs)
{
    int32 const vortexIn = Until(plan.state.nextVortexAt, plan.now);
    if (loose.track->grippedAt)
        return SPEED_KILL_GRIP_LAND_MS + castMs;

    std::size_t const grips = GripsToSpot(plan, loose);
    GripRoute const route = RouteFor(plan, loose);
    uint32 const arriveMs = WalkMs(loose.bossFlat, route.entry);
    std::optional<uint32> const brought = GripsReadyIn(plan, grips);
    if (brought && *brought <= arriveMs + SPEED_KILL_GRIP_WAIT_MS &&
        static_cast<int32>(arriveMs + SPEED_KILL_SWAP_KILL_MS) < vortexIn)
        return std::nullopt;

    std::optional<uint32> const first = GripsReadyIn(plan, 1);
    int32 landsIn = 0;
    if (route.aside && first && *first <= arriveMs + SPEED_KILL_GRIP_WAIT_MS)
        landsIn = static_cast<int32>(arriveMs + SPEED_KILL_GRIP_LAND_MS + castMs);
    else
        landsIn = static_cast<int32>(WalkMs(loose.bossFlat, WalkBanishAt(route) + WalkedIn(castMs)) + castMs);

    landsIn = std::max(std::min(landsIn, vortexIn - static_cast<int32>(SPEED_KILL_SWAP_LAND_MS)),
                       static_cast<int32>(castMs));
    if (landsIn > vortexIn - static_cast<int32>(SPEED_KILL_SWAP_LATEST_MS))
        return std::nullopt;
    return static_cast<uint32>(landsIn);
}

bool GetsThere(Plan const& plan, Player* warlock, LiveSpark const& loose, uint32 startIn)
{
    if (loose.track->grippedAt)
        return true;

    float const seconds = static_cast<float>(startIn) / IN_MILLISECONDS;
    Spot const at = OnLine(plan.boss, loose, std::max(0.0f, loose.bossFlat - SPEED_KILL_SPARK_SPEED * seconds));
    return warlock->GetExactDist2d(at.first, at.second) <=
           SPEED_KILL_BANISH_STAND_REACH + SPEED_KILL_RUN_SPEED * seconds + 1.0f;
}

bool SwapPays(Plan const& plan, LiveSpark const& loose, std::size_t grips, uint32 landsIn)
{
    std::optional<uint32> const readyIn = GripsReadyIn(plan, grips);
    if (!readyIn)
        return false;

    int32 const vortexIn = Until(plan.state.nextVortexAt, plan.now);
    int32 releaseIn = static_cast<int32>(std::max(landsIn, *readyIn));
    if (GripsToSpot(plan, loose) > 1)
        releaseIn += static_cast<int32>(SPEED_KILL_SWAP_SIDE_MS);
    if (releaseIn > vortexIn - static_cast<int32>(SPEED_KILL_RELEASE_VORTEX_MS))
        releaseIn = std::max(releaseIn, vortexIn + static_cast<int32>(SPEED_KILL_VORTEX_DOWN_MS));

    uint32 const neededMs = static_cast<uint32>(std::max(0, releaseIn)) + SPEED_KILL_POOL_LEFT_MS;
    return landsIn + SPEED_KILL_SWAP_KILL_MS + POWER_SPARK_POOL_MS >= neededMs &&
           CountPools(plan.bot, plan.places.pool, neededMs) + plan.state.warlocks.size() < WantedPools(plan.state);
}

bool CastsBanishElsewhere(Plan const& plan, Player* warlock, LiveSpark const& loose)
{
    uint32 leftMs = 0;
    return std::any_of(plan.live.begin(), plan.live.end(), [&](LiveSpark const& other)
    { return !other.track->held && other.guid != loose.guid && CastingBanishOn(warlock, other.guid, leftMs); });
}

Player* SwapWarlock(Plan& plan, LiveSpark const& loose)
{
    if (plan.swapping)
        return nullptr;

    State& state = plan.state;
    std::size_t held = 0;
    std::size_t grips = GripsToSpot(plan, loose);
    std::vector<LiveSpark> spendable;
    for (LiveSpark const& spark : plan.live)
    {
        if (spark.guid == loose.guid)
            continue;
        if (!spark.track->held)
        {
            if (!spark.track->spentFor.IsEmpty())
                return nullptr;
            continue;
        }

        ++held;
        grips += GripsToSpot(plan, spark);
        Player* warlock = plan.busy.count(spark.track->warlock) ? nullptr
                                                                : ActingMember(plan.bot, spark.track->warlock);
        if (!warlock || !IsListed(state.warlocks, warlock) || !AtSpot(*spark.track, plan.now))
            continue;

        uint32 leftMs = 0;
        if (CastingBanishOn(warlock, loose.guid, leftMs))
        {
            spark.track->spentFor = loose.guid;
            plan.swapping = true;
            return warlock;
        }
        if (CastsBanishElsewhere(plan, warlock, loose))
            return nullptr;
        if (state.ending != spark.guid)
            spendable.push_back(spark);
    }

    if (!state.holdAt || state.vortex || held != state.warlocks.size())
        return nullptr;

    Player* best = nullptr;
    float bestRoom = 0.0f;
    for (LiveSpark const& spark : spendable)
    {
        Player* warlock = ActingMember(plan.bot, spark.track->warlock);
        uint32 const castMs = BanishCastMs(warlock);
        std::optional<uint32> const landsIn = SwapLandsIn(plan, loose, castMs);
        if (!landsIn || *landsIn > castMs + SPEED_KILL_SWAP_LEAD_MS ||
            !GetsThere(plan, warlock, loose, *landsIn - castMs) ||
            Until(spark.track->endsAt, plan.now) < static_cast<int32>(*landsIn + SPEED_KILL_EARLY_END_MS) ||
            !SwapPays(plan, loose, grips, *landsIn))
            continue;

        float const room = VortexRoom(plan.boss, spark.unit);
        if (!best || room < bestRoom)
        {
            best = warlock;
            bestRoom = room;
        }
    }
    plan.swapping = best != nullptr;
    return best;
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
    if (VortexRoom(plan.boss, spark.unit) < RegripDistance(state) && !track.grippedAt &&
        landsIn > SPEED_KILL_STAND_LEAD_MS)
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
    bool const free = warlock != nullptr;
    if (!free && !state.releasedAt)
        warlock = SwapWarlock(plan, spark);
    bool const swaps = warlock && !free;
    float const flat = spark.bossFlat;
    if (track.grippedAt)
    {
        if (warlock)
            GiveReady(plan, warlock, spark, plan.now, track.aside, track.landing);
        Restrain(plan, spark, plan.now, false);
        return;
    }

    uint32 castMs = warlock ? BanishCastMs(warlock) : 0;
    if (warlock && CastingBanishOn(warlock, spark.guid, castMs) &&
        flat - WalkedIn(castMs) >= SPEED_KILL_WALK_BANISH_LATEST)
    {
        track.stray = false;
        Give(plan, warlock, Job::Banish, spark, plan.now);
        Player* fetcher = plan.busy.count(track.fetcher) ? nullptr : ActingMember(plan.bot, track.fetcher);
        std::optional<GripRoute> const fetch = fetcher ? FetchRoute(plan, spark, false) : std::nullopt;
        if (fetch && castMs >= SPEED_KILL_GRIP_LAND_MS && ReadyBy(fetcher, SPELL_DEATH_GRIP, plan.now, plan.now))
            GiveFetch(plan, fetcher, spark, plan.now, *fetch);
        else if (flat <= SPEED_KILL_WALK_BANISH_FAR)
            Restrain(plan, spark, plan.now, false);
        return;
    }

    GripRoute const route = RouteFor(plan, spark);
    bool const wide = route.entry - POWER_SPARK_BUFF_RADIUS >= SPEED_KILL_GRIP_WINDOW;
    uint32 const arriveMs = WalkMs(flat, route.entry);

    castMs = warlock ? BanishCastMs(warlock) : 0;
    int32 const vortexIn = Until(state.nextVortexAt, plan.now);
    uint32 const landLeadMs = swaps ? SPEED_KILL_SWAP_LAND_MS : SPEED_KILL_VORTEX_LAND_MS;
    uint32 const gripLeadMs =
        swaps ? SPEED_KILL_SWAP_LAND_MS + SPEED_KILL_GRIP_LAND_MS + castMs : SPEED_KILL_VORTEX_GRIP_MS;
    if (warlock && vortexIn > -static_cast<int32>(SPEED_KILL_VORTEX_LATE_MS) &&
        vortexIn < static_cast<int32>(SPEED_KILL_VORTEX_AHEAD_MS) &&
        static_cast<int32>(arriveMs) > vortexIn - static_cast<int32>(gripLeadMs))
    {
        int32 const startIn = std::max(0, vortexIn - static_cast<int32>(castMs + landLeadMs));
        float const there = flat - SPEED_KILL_SPARK_SPEED * static_cast<float>(startIn) / IN_MILLISECONDS;
        if (there - WalkedIn(castMs) >= SPEED_KILL_WALK_BANISH_LATEST)
        {
            track.stray = false;
            StepToward(Give(plan, warlock, Job::Banish, spark, plan.now + startIn), plan.places.pool,
                       OnLine(plan.boss, spark, there), SPEED_KILL_BANISH_STAND_REACH);
            return;
        }
    }

    if (state.vortex)
        return;

    if (route.entry > POWER_SPARK_BUFF_RADIUS && (wide || flat <= route.entry + 1.0f || !warlock))
    {
        uint32 const arriveAt = plan.now + arriveMs;
        if (Player* knight = PickKnight(plan, arriveAt, track.gripper))
        {
            track.stray = false;
            Order& order = GiveGrip(plan, knight, spark, arriveAt, route);
            if (flat <= SPEED_KILL_FORWARD_FROM)
                StepToward(order, route.home, OnLine(plan.boss, spark, std::min(flat, route.entry)),
                           SPEED_KILL_GRIP_STAND_REACH, route.aside);
            if (warlock)
                GiveReady(plan, warlock, spark, arriveAt, route.aside && flat <= SPEED_KILL_FORWARD_FROM, route.home);
            return;
        }
    }

    if (warlock && flat - WalkedIn(castMs) >= SPEED_KILL_WALK_BANISH_LATEST)
    {
        float const start = WalkBanishAt(route) + WalkedIn(castMs);
        track.stray = false;
        Order& order = Give(plan, warlock, Job::Banish, spark, plan.now + WalkMs(flat, start));
        if (flat <= SPEED_KILL_FORWARD_FROM)
            StepToward(order, plan.places.pool, OnLine(plan.boss, spark, std::min(flat, start)),
                       SPEED_KILL_BANISH_STAND_REACH);
        if (flat <= SPEED_KILL_WALK_BANISH_FAR)
            Restrain(plan, spark, plan.now, false);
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
        left = left || (spark.track->held && !spark.track->kept) || AtSpot(*spark.track, plan.now);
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
                bot->GetExactDist2d(boss) < SPEED_KILL_GRIP_NEAREST ||
                !FliesClear(boss, PositionOf(spark), PositionOf(bot), SPEED_KILL_FLIGHT_SLACK))
                break;

            float const from = bot->GetExactDist2d(spark);
            if (CastDuty(botAI, SPELL_DEATH_GRIP, spark))
            {
                track.grippedAt = now;
                track.gripper = bot->GetGUID();
                track.landing = PositionOf(bot);
                track.aside = order.aside;
                Note(bot, "malygos.sk.grip",
                     Acore::StringFormat("spark={} from={:.1f} dist={:.1f} to={}", SparkId(order.spark), from,
                                         track.bossDist, order.aside ? "side" : "spot"));
            }
            break;
        }
        case Job::Chains:
            if (!banished && !IsSlowed(spark))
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
    Plan plan{bot, state, boss, GetPlaces(bot), now, {}, {}, false, false, 0};
    plan.pools = CountPools(bot, plan.places.pool, 0);
    state.orders.clear();
    UpdateTracks(plan);
    for (LiveSpark const& spark : plan.live)
    {
        if (spark.track->held)
            spark.track->spentFor.Clear();
    }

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

        if (!spark.track->spentFor.IsEmpty())
            PlanSpent(plan, spark);
        else if (AtSpot(*spark.track, now))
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
