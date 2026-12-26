/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakKite.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

#include "AnubarakCommon.h"
#include "AnubarakHands.h"
#include "AnubarakHealing.h"
#include "AnubarakPhases.h"
#include "AnubarakSideTanks.h"
#include "BossAuraTriggers.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "GameObject.h"
#include "Map.h"
#include "PaladinHelper.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ToCData.h"
#include "ToCRaidWide.h"

using namespace EncounterHelpers;
using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
namespace
{
constexpr float ANUBARAK_KITE_LANE_START_SLACK = 0.5f;
constexpr float ANUBARAK_KITE_GATHER_CLEARANCE =
    ANUBARAK_GATHER_SPREAD + ANUBARAK_GATHER_ARRIVE + ANUBARAK_IMPALE_REACH + 3.5f;
constexpr float ANUBARAK_KITE_PLAYER_CLEARANCE = 10.0f;
constexpr float ANUBARAK_PERMAFROST_HEROIC_SLOW = 0.2f;
constexpr float ANUBARAK_PERMAFROST_NORMAL_SLOW = 0.7f;

constexpr float ANUBARAK_SPIKE_BASE_TEST_S = 1.5f;
constexpr uint32 ANUBARAK_KITE_PLAN_JUDGE_MS = 250;
constexpr float ANUBARAK_KITE_AHEAD_YD = 8.4f;
constexpr float ANUBARAK_KITE_AHEAD_S = 1.2f;
constexpr int ANUBARAK_KITE_TRACK_SLACK_TICKS = 15;
constexpr uint32 ANUBARAK_KITE_MOTION_MIN_MS = 100;
constexpr uint32 ANUBARAK_KITE_MOTION_MAX_MS = 1000;

constexpr uint32 ANUBARAK_SPIKE_LIFE_MS = 64700;
constexpr uint32 ANUBARAK_LAST_KITE_SUBMERGE = 3;
constexpr uint32 ANUBARAK_HAND_KEEP_SUBMERGE = 2;
constexpr uint32 ANUBARAK_HAND_SPARE_TAIL_MS = 10000;

constexpr float ANUBARAK_KITE_BOOST_HAND_S = 0.5f;
constexpr float ANUBARAK_KITE_BOOST_HAND_MAX_S = 2.0f;
constexpr float ANUBARAK_KITE_BOOST_MARGIN = 1.5f;
constexpr float ANUBARAK_HAND_DURATION_S = 10.0f;

constexpr uint32 SPELL_SPIKE_SPEED1 = 65920;
constexpr uint32 SPELL_SPIKE_SPEED2 = 65922;
constexpr uint32 SPELL_SPIKE_SPEED3 = 65923;

struct LaneObstacle
{
    Position pos;
    float clearance;
    bool tank = false;
};

std::vector<Position> Bystanders(Player* kiter, Position const* gather)
{
    std::vector<Position> bystanders;
    for (Player* member : MembersOf(kiter))
        if (member != kiter && member->IsAlive() && member->GetPositionZ() < ANUBARAK_PIT_CEILING_Z &&
            (!gather || Dist2d(*member, *gather) > ANUBARAK_KITE_GATHER_CLEARANCE))
            bystanders.push_back(member->GetPosition());

    return bystanders;
}

std::vector<LaneObstacle> LaneObstacles(Player* kiter, AnubarakState const& state)
{
    std::vector<Position> const tanks = LatchedTankSpots(kiter, state);
    std::vector<LaneObstacle> obstacles;
    for (Position const& patch : PatchPositions(kiter, state))
        obstacles.push_back({patch, ANUBARAK_SPIKE_ROUTE_CLEARANCE, AnyWithin(tanks, patch, 0.5f)});

    Position gather;
    bool const hasGather = GatherCentre(kiter, state, gather);
    if (hasGather)
        obstacles.push_back({gather, ANUBARAK_KITE_GATHER_CLEARANCE});

    for (Position const& member : Bystanders(kiter, hasGather ? &gather : nullptr))
        obstacles.push_back({member, ANUBARAK_KITE_PLAYER_CLEARANCE});

    return obstacles;
}

float Cross(Position const& a, Position const& b, Position const& p)
{
    Vec2 const ab = Delta(a, b);
    Vec2 const ap = Delta(a, p);
    return ab.x * ap.y - ab.y * ap.x;
}

bool InsideTriangle(Position const& a, Position const& b, Position const& c, Position const& p)
{
    if (std::fabs(Cross(a, b, c)) < 2.0f)
        return false;

    float const d1 = Cross(a, b, p);
    float const d2 = Cross(b, c, p);
    float const d3 = Cross(c, a, p);
    bool const negative = d1 < 0.0f || d2 < 0.0f || d3 < 0.0f;
    bool const positive = d1 > 0.0f || d2 > 0.0f || d3 > 0.0f;
    return !(negative && positive);
}

bool LegClears(Position const& from, Position const& to, LaneObstacle const& obstacle)
{
    float const need = std::min(obstacle.clearance, Dist2d(from, obstacle.pos) - ANUBARAK_KITE_LANE_START_SLACK);
    return SegmentDistance2d(from, to, obstacle.pos) >= need;
}

bool LaneClears(Position const& spike, Position const& kiter, Position const& step,
                std::vector<LaneObstacle> const& obstacles)
{
    return std::none_of(
        obstacles.begin(), obstacles.end(), [&](LaneObstacle const& obstacle)
        { return InsideTriangle(spike, kiter, step, obstacle.pos) || !LegClears(spike, step, obstacle); });
}

constexpr uint32 SPRINT_RANKS[] = {11305, 8696, 2983};
constexpr uint32 DASH_RANKS[] = {33357, 9821, 1850};
constexpr uint32 HAND_OF_PROTECTION_RANKS[] = {10278, 5599, 1022};
constexpr uint32 SPELL_BLINK = 1953;

constexpr uint32 SPELL_CIRCLE_SUMMON = 48018;
constexpr uint32 SPELL_CIRCLE_TELEPORT = 48020;
constexpr uint32 SPELL_CIRCLE_IN_RANGE = 62388;
constexpr uint32 SPELL_CAT_FORM = 768;
constexpr uint32 SPELL_FERAL_CHARGE_BEAR = 16979;
constexpr uint32 SPELL_FERAL_CHARGE_CAT = 49376;
constexpr float ANUBARAK_FERAL_CHARGE_MIN = 8.0f;
constexpr float ANUBARAK_FERAL_CHARGE_MAX = 25.0f;
constexpr float ANUBARAK_FERAL_CHARGE_GAIN = 15.0f;
constexpr float ANUBARAK_FERAL_CHARGE_FLOOR = 45.0f;

float SpeedBoostPct(Aura const* aura)
{
    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        if (AuraEffect const* effect = aura->GetEffect(i))
            if (effect->GetAuraType() == SPELL_AURA_MOD_INCREASE_SPEED)
                return static_cast<float>(effect->GetAmount());

    return 0.0f;
}

Aura const* RunningSpeedBoost(Player* kiter)
{
    Aura const* best = nullptr;
    auto const take = [&](uint32 spell)
    {
        Aura const* aura = kiter->GetAura(spell);
        if (aura && (!best || SpeedBoostPct(aura) > SpeedBoostPct(best)))
            best = aura;
    };

    take(NITRO_BOOSTS_SPEED_SPELL);
    for (uint32 rank : SPRINT_RANKS)
        take(rank);

    for (uint32 rank : DASH_RANKS)
        take(rank);

    return best;
}

bool IsSpeedBoostSpell(uint32 spell)
{
    return std::find(std::begin(SPRINT_RANKS), std::end(SPRINT_RANKS), spell) != std::end(SPRINT_RANKS) ||
           std::find(std::begin(DASH_RANKS), std::end(DASH_RANKS), spell) != std::end(DASH_RANKS);
}

GameObject* WarlockCircle(Player* player)
{
    return player->getClass() == CLASS_WARLOCK ? player->GetGameObject(SPELL_CIRCLE_SUMMON) : nullptr;
}

GameObject* TeleportCircle(Player* kiter)
{
    GameObject* circle = WarlockCircle(kiter);
    return circle && kiter->HasAura(SPELL_CIRCLE_IN_RANGE) && ReadyInstant(kiter, SPELL_CIRCLE_TELEPORT) ? circle
                                                                                                         : nullptr;
}

bool KiteCatchDue(Player* kiter, Creature* spike)
{
    float const closing = std::max(spike->GetSpeed(MOVE_RUN) - KiterRunSpeed(kiter), 0.0f);
    return Dist2d(*kiter, *spike) <= ANUBARAK_IMPALE_REACH + closing * ANUBARAK_KITE_OWN_LEAD_S;
}

bool FeralChargeBoost(Player* kiter, Creature* spike, AnubarakState const& state,
                      std::vector<LaneObstacle> const& obstacles, AnubarakKiteBoost& out)
{
    ShapeshiftForm const form = kiter->GetShapeshiftForm();
    uint32 const spell = form == FORM_CAT                             ? SPELL_FERAL_CHARGE_CAT
                         : form == FORM_BEAR || form == FORM_DIREBEAR ? SPELL_FERAL_CHARGE_BEAR
                                                                      : 0;
    if (!spell || !ReadyInstant(kiter, spell) || !KiteCatchDue(kiter, spike))
        return false;

    float const fromSpike = Dist2d(*kiter, *spike);
    std::vector<Position> const tanks = LatchedTankSpots(kiter, state);
    Creature* best = nullptr;
    float bestGain = 0.0f;
    for (std::vector<ObjectGuid> const* guids : {&state.burrowers, &state.scarabs})
        for (Creature* bug : ResolveAlive(kiter, *guids))
        {
            Position const& at = bug->GetPosition();
            float const reach = kiter->GetDistance(bug);
            float const gain = Dist2d(at, *spike) - fromSpike;
            if (reach < ANUBARAK_FERAL_CHARGE_MIN || reach > ANUBARAK_FERAL_CHARGE_MAX ||
                gain < ANUBARAK_FERAL_CHARGE_GAIN || (best && gain <= bestGain) ||
                Dist2d(at, ANUBARAK_ROOM_CENTER) > ANUBARAK_FERAL_CHARGE_FLOOR || NearTankPatch(at, tanks) ||
                !kiter->IsWithinLOSInMap(bug) || !LaneClears(*spike, *kiter, at, obstacles))
                continue;

            best = bug;
            bestGain = gain;
        }

    if (!best)
        return false;

    out.spellId = spell;
    out.target = best->GetGUID();
    return true;
}

bool TeleportCovers(Player* kiter, Creature* spike, std::vector<LaneObstacle> const& obstacles)
{
    GameObject* circle = AiOf(kiter) ? TeleportCircle(kiter) : nullptr;
    if (!circle || SpeedBoostRunning(kiter) ||
        Dist2d(*circle, *spike) < Dist2d(*kiter, *spike) + ANUBARAK_CIRCLE_TELEPORT_GAIN)
        return false;

    return std::none_of(obstacles.begin(), obstacles.end(), [&](LaneObstacle const& obstacle)
                        { return obstacle.tank && !LegClears(*spike, *circle, obstacle); });
}

bool NextKiteBoost(Player* kiter, Creature* spike, AnubarakState const& state,
                   std::vector<LaneObstacle> const& obstacles, AnubarakKiteBoost& out)
{
    if (ReadySpeedBoost(kiter, out))
        return true;

    if (kiter->getClass() == CLASS_MAGE && ReadyInstant(kiter, SPELL_BLINK))
    {
        float const facing = kiter->GetOrientation();
        Position const landing = Offset(kiter->GetPosition(), Heading(facing), ANUBARAK_BLINK_DISTANCE);
        if (Dist2d(landing, ANUBARAK_ROOM_CENTER) <= ANUBARAK_PIT_RADIUS - ANUBARAK_BLINK_DISTANCE / 2.0f &&
            Dist2d(landing, *spike) > Dist2d(*kiter, *spike) && LaneClears(*spike, *kiter, landing, obstacles))
        {
            out.spellId = SPELL_BLINK;
            out.face = true;
            out.facing = facing;
            return true;
        }
    }

    if (SpeedBoostRunning(kiter))
        return false;

    if (TeleportCovers(kiter, spike, obstacles) && KiteCatchDue(kiter, spike))
    {
        out.spellId = SPELL_CIRCLE_TELEPORT;
        return true;
    }

    return kiter->getClass() == CLASS_DRUID && AnubarakHeroic(kiter) &&
           FeralChargeBoost(kiter, spike, state, obstacles, out);
}

float BoostRunSpeed(Player* kiter, AnubarakKiteBoost const& boost)
{
    if (boost.nitro)
        return KiterRunSpeed(kiter) * NITRO_BOOSTS_SPEED_FACTOR;

    SpellInfo const* info = boost.spellId ? sSpellMgr->GetSpellInfo(boost.spellId) : nullptr;
    if (!info)
        return 0.0f;

    for (SpellEffectInfo const& effect : info->Effects)
        if (effect.ApplyAuraName == SPELL_AURA_MOD_INCREASE_SPEED)
            return KiterRunSpeed(kiter) * (1.0f + static_cast<float>(effect.CalcValue()) / 100.0f);

    return 0.0f;
}

float BoostDurationS(AnubarakKiteBoost const& boost)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(boost.nitro ? NITRO_BOOSTS_SPEED_SPELL : boost.spellId);
    return info ? static_cast<float>(std::max(info->GetMaxDuration(), 0)) / IN_MILLISECONDS : 0.0f;
}

AnubarakPursuit::Pace KiterPace(Player* kiter)
{
    float const now = KiterRunSpeed(kiter);
    if (Aura const* aura = RunningSpeedBoost(kiter))
    {
        float const after =
            std::max(now / (1.0f + SpeedBoostPct(aura) / 100.0f), std::min(now, playerBaseMoveSpeed[MOVE_RUN]));
        return AnubarakPursuit::Pace(after, now,
                                     static_cast<float>(std::max(aura->GetDuration(), 0)) / IN_MILLISECONDS);
    }

    return AnubarakPursuit::Pace(now);
}

float BoostHandLeadS(Player* kiter, Creature* spike, AnubarakKiteBoost const& boost)
{
    float const speed = BoostRunSpeed(kiter, boost);
    if (speed <= 0.0f)
        return ANUBARAK_KITE_BOOST_HAND_S;

    return std::max(
        ANUBARAK_KITE_BOOST_HAND_S,
        AnubarakPursuit::BoostLeadS(Dist2d(*spike, *kiter), speed, spike->GetSpeed(MOVE_RUN), ANUBARAK_IMPALE_REACH,
                                    ANUBARAK_KITE_BOOST_MARGIN, ANUBARAK_KITE_BOOST_HAND_MAX_S));
}

struct TankPatches
{
    TankPatches(Player* kiter, AnubarakState const& state)
        : heroic(AnubarakHeroic(kiter)),
          held{LatchedTankPatch(kiter, state, 0), LatchedTankPatch(kiter, state, 1)},
          spots(LatchedTankSpots(kiter, state))
    {
    }

    bool Holds(Creature* sphere) const { return sphere == held[0] || sphere == held[1]; }
    bool Bars(Creature* sphere) const { return heroic && NearTankPatch(*sphere, spots); }

    bool heroic;
    Creature* held[2];
    std::vector<Position> spots;
};

float BaseTestGraceS(AnubarakPursuit::Spike const& chase, AnubarakPursuit::Pace const& pace, Player* kiter,
                     Creature* spike)
{
    return chase.step == 0 && pace.SpeedAt(0.0f) > chase.speed && Dist2d(*spike, *kiter) <= ANUBARAK_IMPALE_REACH
               ? ANUBARAK_SPIKE_BASE_TEST_S
               : 0.0f;
}

char const* PatchMoveName(AnubarakPursuit::PatchMove move)
{
    switch (move)
    {
        case AnubarakPursuit::PatchMove::EdgeLeft:
            return "edge0";
        case AnubarakPursuit::PatchMove::EdgeRight:
            return "edge1";
        default:
            return "in";
    }
}

constexpr uint32 VANISH_RANKS[] = {26889, 1857, 1856};
constexpr uint32 SPELL_FEIGN_DEATH = 5384;

std::vector<Player*> ReadyHands(Player* kiter)
{
    std::vector<Player*> hands;
    if (kiter->HasAura(SPELL_FORBEARANCE))
        return hands;

    if (AiOf(kiter) && HandReady(kiter))
        hands.push_back(kiter);

    for (Player* paladin : ProtectorOrder(kiter))
        if (HandReady(paladin) && !AnubarakSideTankBusy(paladin))
            hands.push_back(paladin);

    return hands;
}

void NoteHands(Player* kiter)
{
    std::string text;
    for (Player* paladin : ProtectorOrder(kiter))
    {
        uint32 const rank = KnownRank(paladin, HAND_OF_PROTECTION_RANKS);
        if (!rank)
            continue;

        if (!text.empty())
            text += ' ';

        text += std::to_string(paladin->GetGUID().GetCounter()) + ':' +
                std::to_string((paladin->GetSpellHistory()->GetRemainingCooldown(rank) + 500) / IN_MILLISECONDS) + ':' +
                std::to_string(static_cast<int32>(std::lround(Dist2d(*paladin, *kiter))));
    }

    RaidObs::NoteDerived(kiter, "anub.hands", text.empty() ? "none" : text);
}

AnubarakKitePlanner::Rules const& KiteRules()
{
    static AnubarakKitePlanner::Rules const rules = []
    {
        AnubarakKitePlanner::Rules r;
        r.centre = ToPoint(ANUBARAK_ROOM_CENTER);
        r.ring = ANUBARAK_KITE_RING_RADIUS;
        r.patchReach = ANUBARAK_SPIKE_PATCH_REACH;
        r.impaleReach = ANUBARAK_IMPALE_REACH;
        r.slowReach = ANUBARAK_PERMAFROST_SLOW_REACH;
        r.edgeRadius = ANUBARAK_TANK_KEEPOUT;
        r.gatherClearance = ANUBARAK_KITE_GATHER_CLEARANCE;
        r.bystanderClearance = ANUBARAK_KITE_PLAYER_CLEARANCE;
        r.handS = ANUBARAK_HAND_DURATION_S;
        r.handLeadS = ANUBARAK_KITE_HAND_LEAD_S;
        r.ownLeadS = ANUBARAK_KITE_OWN_LEAD_S;
        r.handRange = ANUBARAK_HOP_RANGE;
        return r;
    }();
    return rules;
}

char const* EndingName(AnubarakKitePlanner::Ending ending)
{
    switch (ending)
    {
        case AnubarakKitePlanner::Ending::Patch:
            return "patch";
        case AnubarakKitePlanner::Ending::PatchHand:
            return "patch+hand";
        case AnubarakKitePlanner::Ending::Hand:
            return "hand";
        case AnubarakKitePlanner::Ending::Own:
            return "own";
        default:
            return "none";
    }
}

float SinceS(uint32 ms) { return static_cast<float>(getMSTimeDiff(ms, getMSTime())) / IN_MILLISECONDS; }

int PlanTick(KitePlan const& plan, Player* kiter)
{
    std::vector<AnubarakPursuit::Point> const& track = plan.candidate.track;
    if (track.empty())
        return 0;

    int const elapsed = static_cast<int>(SinceS(plan.judgedMs) / AnubarakPursuit::TICK_S);
    return AnubarakKitePlanner::NearestTick(track, ToPoint(kiter->GetPosition()), elapsed,
                                            ANUBARAK_KITE_TRACK_SLACK_TICKS);
}

bool HandBackInTime(Player* paladin, AnubarakState const& state, uint32 now)
{
    uint32 const rank = KnownRank(paladin, HAND_OF_PROTECTION_RANKS);
    SpellInfo const* info = rank ? sSpellMgr->GetSpellInfo(rank) : nullptr;
    if (!info)
        return true;

    int32 cooldown = static_cast<int32>(std::max(info->RecoveryTime, info->CategoryRecoveryTime));
    paladin->ApplySpellMod(rank, SPELLMOD_COOLDOWN, cooldown);
    int32 const cycle = static_cast<int32>(ANUBARAK_SURFACED_MS + ANUBARAK_SUBMERGED_MS);
    int32 const until = static_cast<int32>(ANUBARAK_HAND_KEEP_SUBMERGE - state.submerges) * cycle +
                        static_cast<int32>(ANUBARAK_SPIKE_LIFE_MS - ANUBARAK_HAND_SPARE_TAIL_MS) -
                        static_cast<int32>(getMSTimeDiff(state.submergedMs, now));
    return cooldown <= until;
}

bool HandSpare(Player* paladin, AnubarakState const& state, uint32 now)
{
    if (state.submerges >= ANUBARAK_HAND_KEEP_SUBMERGE || HandBackInTime(paladin, state, now))
        return true;

    Members const bots = BotsOf(paladin);
    return std::any_of(bots.begin(), bots.end(), [&](Player* member)
                       { return member != paladin && HandReady(member) && !HandBackInTime(member, state, now); });
}

AnubarakKitePlanner::KiteWorld KiteWorldFor(Player* kiter, Creature* spike, AnubarakState const& state,
                                            KitePlan const& plan)
{
    AnubarakKitePlanner::KiteWorld w;
    bool const heroic = AnubarakHeroic(kiter);
    bool const bot = AiOf(kiter) != nullptr;
    w.heroic = heroic;
    w.kiter = ToPoint(kiter->GetPosition());
    w.pace = KiterPace(kiter);
    AnubarakKiteBoost ready;
    if (bot && ReadySpeedBoost(kiter, ready))
    {
        w.readyBoostSpeed = BoostRunSpeed(kiter, ready);
        w.readyBoostS = BoostDurationS(ready);
    }

    w.spike = PursuitSpike(spike);
    w.lifeS =
        std::max(AnubarakPursuit::TICK_S,
                 static_cast<float>(static_cast<int32>(state.submergedMs + ANUBARAK_SPIKE_LIFE_MS - getMSTime())) /
                     IN_MILLISECONDS);

    TankPatches const tanks(kiter, state);
    for (Creature* sphere : ResolveAlive(kiter, state.spheres))
    {
        bool const landed = IsPermafrostPatch(sphere);
        bool const falling = IsFrostSphereFalling(sphere);
        if (Dist2d(*sphere, *spike) < 0.5f)
            continue;

        if (!landed && !falling)
        {
            w.patchBudget += heroic ? 0 : 1;
            continue;
        }

        AnubarakKitePlanner::Patch patch;
        patch.pos = ToPoint(sphere->GetPosition());
        patch.falling = falling;
        patch.tank = landed && tanks.Holds(sphere);
        bool const open = !patch.tank && !tanks.Bars(sphere);
        patch.usable = landed && open;
        patch.id = sphere->GetGUID().GetRawValue();
        w.patches.push_back(patch);
        w.patchBudget += open ? 1 : 0;
    }

    Position gather;
    w.gather = GatherCentre(kiter, state, gather);
    if (w.gather)
        w.gatherPos = ToPoint(gather);

    w.bystanders = ToPoints(Bystanders(kiter, w.gather ? &gather : nullptr));

    w.slowFactor = kiter->HasAura(ai::paladin::SPELL_HAND_OF_FREEDOM) ? 1.0f
                   : heroic                                           ? ANUBARAK_PERMAFROST_HEROIC_SLOW
                                                                      : ANUBARAK_PERMAFROST_NORMAL_SLOW;
    w.catchFromS = BaseTestGraceS(w.spike, w.pace, kiter, spike);
    w.handLeftS = HandLeftS(kiter);

    GameObject* circle = bot && heroic ? WarlockCircle(kiter) : nullptr;
    if (circle && ReadyInstant(kiter, SPELL_CIRCLE_TELEPORT))
    {
        w.teleport = true;
        w.circle = ToPoint(circle->GetPosition());
    }

    ObjectGuid const first = !plan.hand.IsEmpty()                     ? plan.hand
                             : state.standbyKiter == kiter->GetGUID() ? state.standby
                                                                      : ObjectGuid::Empty;
    std::vector<Player*> hands = ReadyHands(kiter);
    std::stable_partition(hands.begin(), hands.end(),
                          [&first](Player* paladin) { return paladin->GetGUID() == first; });
    uint32 const now = getMSTime();
    for (Player* paladin : hands)
        if (paladin == kiter || (paladin->IsAlive() && !paladin->HasAura(SPELL_MARK)))
        {
            bool const spare = !heroic || HandSpare(paladin, state, now);
            w.hands.push_back(
                {paladin->GetGUID().GetRawValue(), ToPoint(paladin->GetPosition()), paladin == kiter, spare});
            w.spareHands += spare ? 1 : 0;
        }

    std::stable_partition(w.hands.begin(), w.hands.end(),
                          [](AnubarakKitePlanner::HandOffer const& offer) { return offer.spare; });
    w.reservePatch = heroic && state.submerges < ANUBARAK_LAST_KITE_SUBMERGE && state.kitePatchesSpent >= 1;
    w.own = bot && OwnImmunitySpell(kiter) != 0;
    w.ownAfterHand = kiter->getClass() != CLASS_PALADIN;
    return w;
}

AnubarakPursuit::Point HumanVelocity(Player* kiter, KitePlan& plan, uint32 now)
{
    AnubarakPursuit::Point velocity;
    uint32 const ms = plan.lastPosMs ? getMSTimeDiff(plan.lastPosMs, now) : 0;
    if (ms >= ANUBARAK_KITE_MOTION_MIN_MS && ms <= ANUBARAK_KITE_MOTION_MAX_MS)
    {
        Vec2 const moved = Delta(plan.lastPos, kiter->GetPosition());
        float const seconds = static_cast<float>(ms) / IN_MILLISECONDS;
        velocity = {moved.x / seconds, moved.y / seconds};
    }
    else if (kiter->isMoving())
    {
        float const speed = KiterRunSpeed(kiter);
        Vec2 const facing = Heading(kiter->GetOrientation());
        velocity = {facing.x * speed, facing.y * speed};
    }

    plan.lastPos = kiter->GetPosition();
    plan.lastPosMs = now;
    return velocity;
}

std::string SecondsText(int tick)
{
    char text[16];
    std::snprintf(text, sizeof(text), "%.1f", static_cast<float>(tick) * AnubarakPursuit::TICK_S);
    return text;
}

std::string KitePathText(KitePlan const& plan)
{
    AnubarakKitePlanner::Candidate const& c = plan.candidate;
    int32 const degrees = static_cast<int32>(std::lround(c.headingDeg)) % 360;
    std::string text;
    switch (c.shape)
    {
        case AnubarakKitePlanner::Shape::Ring:
            text = "ring:" + std::to_string(degrees) + (c.turn > 0.0f ? ":ccw:" : ":cw:") +
                   std::to_string(std::lround(c.radius));
            break;
        case AnubarakKitePlanner::Shape::Arc:
            text = "arc:" + std::to_string(degrees) + ':' + std::to_string(std::lround(c.turn));
            break;
        case AnubarakKitePlanner::Shape::Motion:
            text = "motion";
            break;
        default:
            text = "keep";
            break;
    }

    if (c.patch >= 0)
        text += ">patch:" + std::to_string(plan.patchGuid.GetCounter()) + '@' + SecondsText(c.turnTick) + ':' +
                PatchMoveName(c.move);

    if (c.hand)
        text += "+hand";

    if (c.own)
        text += "+own";

    if (c.boostTick >= 0)
        text += "+boost@" + SecondsText(c.boostTick);

    if (c.teleportTick >= 0)
        text += "+tp@" + SecondsText(c.teleportTick);

    return text;
}

std::string KitePredText(AnubarakKitePlanner::Outcome const& out)
{
    std::pair<char const*, float> const reads[] = {
        {"tank", out.tankS}, {"kite", out.kiteS}, {"raid", out.raidS}, {"near", out.tankNearS}};
    auto const read = std::find_if(std::begin(reads), std::end(reads), [](auto const& r) { return r.second >= 0.0f; });
    auto const [what, s] =
        read != std::end(reads) ? *read : std::pair(out.caught ? "catch" : EndingName(out.ending), out.endS);
    char text[32];
    std::snprintf(text, sizeof(text), "%s:%.1f", what, s);
    return text;
}

template <size_t N>
bool HasAnyRank(Unit* unit, uint32 const (&ranks)[N])
{
    return std::any_of(std::begin(ranks), std::end(ranks), [unit](uint32 rank) { return unit->HasAura(rank); });
}

bool FireKiteBoost(Player* bot)
{
    AnubarakState const* state = AnubarakHeroic(bot) && bot->HasAura(SPELL_MARK) ? StateOf(bot) : nullptr;
    if (!state || !GetPursuingSpike(bot) || !state->kiteStage.valid || state->kiteStage.kiter != bot->GetGUID())
        return false;

    AnubarakKiteBoost const boost = state->kiteStage.boost;
    if (boost.nitro)
        return UseNitroBoosts(bot);

    if (!boost.spellId)
        return false;

    PlayerbotAI* botAI = AiOf(bot);
    if (boost.face)
        bot->SetOrientation(boost.facing);

    bool shifted = false;
    if (boost.catForm && botAI->CanCastSpell(SPELL_CAT_FORM, bot))
    {
        bot->RemoveAurasByType(SPELL_AURA_MOD_SHAPESHIFT);
        shifted = botAI->CastSpell(SPELL_CAT_FORM, bot);
    }

    Unit* target = boost.target.IsEmpty() ? bot : botAI->GetUnit(boost.target);
    return ((!boost.catForm || shifted) && target && botAI->CastSpell(boost.spellId, target)) || shifted;
}

bool NextKiteStep(Player* bot, Position& out)
{
    AnubarakState const* state = StateOf(bot);
    if (!state || !GetPursuingSpike(bot))
    {
        RaidObs::NoteDerived(bot, "anub.kite", "none");
        return false;
    }

    KitePlan const& plan = state->kitePlan;
    std::vector<AnubarakPursuit::Point> const& track = plan.candidate.track;
    if (track.empty() || plan.kiter != bot->GetGUID())
        return false;

    int const at = PlanTick(plan, bot);
    int const ahead = AnubarakKitePlanner::AheadTick(
        track, at, static_cast<int>(std::lround(ANUBARAK_KITE_AHEAD_S / AnubarakPursuit::TICK_S)),
        ANUBARAK_KITE_AHEAD_YD);
    AnubarakPursuit::Point const target = track[static_cast<size_t>(ahead)];
    out = ValidateFloorPoint(bot, Position(target.x, target.y, bot->GetPositionZ()));

    bool const walking = plan.candidate.patch >= 0 && at >= plan.candidate.turnTick;
    AnubarakPursuit::Point const end = track.back();
    bool const arrived =
        walking && target.x == end.x && target.y == end.y && bot->GetExactDist2d(end.x, end.y) <= ANUBARAK_KITE_ARRIVE;
    RaidObs::NoteDerived(bot, "anub.kite", arrived ? "hold" : walking ? "patch" : "ring");
    return !arrived;
}

bool DashRunningOrReady(Player* bot)
{
    uint32 const rank = KnownRank(bot, DASH_RANKS);
    return HasAnyRank(bot, DASH_RANKS) || (rank && ReadyInstant(bot, rank));
}

bool KiterKeepsMark(Player* bot)
{
    AnubarakState const* state = StateOf(bot);
    if (!state || !GetPursuingSpike(bot))
        return false;

    KitePlan const& plan = state->kitePlan;
    if (bot->HasAura(SPELL_MARK) && plan.kiter == bot->GetGUID())
    {
        if (plan.candidate.own)
            return false;

        if ((HandKite(plan) && plan.hand == bot->GetGUID()) || plan.candidate.patch >= 0)
            return true;
    }

    if (KitePatchAvailable(bot, *state))
        return true;

    int32 const toEmerge = static_cast<int32>(state->submergedMs + ANUBARAK_SPIKE_LIFE_MS - getMSTime());
    return state->phaseValue == AnubarakPhase::Submerged && toEmerge <= static_cast<int32>(ANUBARAK_KITE_HOP_EMERGE_MS);
}

constexpr std::pair<uint8, char const*> KITER_IMMUNITIES[] = {
    {CLASS_PALADIN, "divine shield"}, {CLASS_PALADIN, "hand of protection"}, {CLASS_MAGE, "ice block"},
    {CLASS_ROGUE, "vanish"},          {CLASS_HUNTER, "feign death"},
};
}

void RefreshKiteStage(Player* kiter, Creature* spike, AnubarakState& state)
{
    KiteStageRead& read = state.kiteStage;
    uint32 const now = getMSTime();
    if (read.valid && read.ms == now && read.kiter == kiter->GetGUID())
        return;

    read = KiteStageRead();
    read.valid = true;
    read.ms = now;
    read.kiter = kiter->GetGUID();

    bool const bot = AiOf(kiter) != nullptr;
    KitePlan const& plan = PlanKite(kiter, spike, state);
    float const dist = Dist2d(*spike, *kiter);
    float const handLeft = HandLeftS(kiter);
    AnubarakKiteBoost boost;
    bool const hasBoost = bot && handLeft <= ANUBARAK_KITE_BOOST_HAND_MAX_S &&
                          NextKiteBoost(kiter, spike, state, LaneObstacles(kiter, state), boost) &&
                          (handLeft <= 0.0f || handLeft <= BoostHandLeadS(kiter, spike, boost));

    bool const patch = plan.candidate.patch >= 0;
    int const tick = PlanTick(plan, kiter);
    bool const walking = patch && tick >= plan.candidate.turnTick;
    read.stage = patch && (walking || state.kitePatchKiter == kiter->GetGUID()) ? AnubarakKiteStage::Patch
                 : AnubarakKiterImmune(kiter)                                   ? AnubarakKiteStage::Immune
                                                                                : AnubarakKiteStage::Run;

    bool const faster = spike->GetSpeed(MOVE_RUN) > KiterRunSpeed(kiter);
    bool const speedBoost = boost.nitro || IsSpeedBoostSpell(boost.spellId);
    bool fire = (faster && dist <= ANUBARAK_KITE_BOOST_RANGE) || dist <= ANUBARAK_KITE_BOOST_CLOSE;
    if (speedBoost && handLeft <= 0.0f)
        fire = faster && ((plan.candidate.boostTick >= 0 && tick >= plan.candidate.boostTick) ||
                          (plan.outcome.caught && KiteCatchDue(kiter, spike)));
    else if (speedBoost)
        fire = fire && faster;

    bool const teleport =
        bot && plan.candidate.teleportTick >= 0 && tick >= plan.candidate.teleportTick && TeleportCircle(kiter);
    bool const boosts = teleport || (hasBoost && fire);
    if (teleport)
        read.boost.spellId = SPELL_CIRCLE_TELEPORT;
    else if (boosts)
        read.boost = boost;

    if (boosts && read.stage == AnubarakKiteStage::Run)
        read.stage = AnubarakKiteStage::Boost;

    if (walking)
        state.kitePatchKiter = kiter->GetGUID();

    if (bot && RaidObs::Active())
    {
        char const* const names[] = {"none", "run", "boost", "immune", "patch"};
        uint32 const boostId = read.boost.nitro ? NITRO_BOOSTS_USE_SPELL : read.boost.spellId;
        RaidObs::NoteDerived(kiter, "anub.kitestage",
                             read.stage == AnubarakKiteStage::Boost
                                 ? "boost:" + std::to_string(boostId)
                                 : std::string(names[static_cast<uint8>(read.stage)]));
    }
}

float KiterRunSpeed(Player* kiter)
{
    float const speed = kiter->GetSpeed(MOVE_RUN);
    return UnitOnPermafrost(kiter) ? std::max(speed, playerBaseMoveSpeed[MOVE_RUN]) : speed;
}

AnubarakPursuit::Spike PursuitSpike(Creature* spike)
{
    AnubarakPursuit::Spike out;
    out.pos = ToPoint(spike->GetPosition());
    out.speed = spike->GetSpeed(MOVE_RUN);
    if (spike->HasAura(SPELL_SPIKE_SPEED3))
        out.step = AnubarakPursuit::LAST_STEP;
    else if (Aura const* aura = spike->GetAura(SPELL_SPIKE_SPEED2))
    {
        out.step = 1;
        out.nextStepS = static_cast<float>(std::max(aura->GetDuration(), 0)) / IN_MILLISECONDS;
    }
    else if (Aura const* aura = spike->GetAura(SPELL_SPIKE_SPEED1))
        out.nextStepS = static_cast<float>(std::max(aura->GetDuration(), 0)) / IN_MILLISECONDS;

    return out;
}

bool SpeedBoostRunning(Player* kiter) { return RunningSpeedBoost(kiter) != nullptr; }

bool ReadySpeedBoost(Player* kiter, AnubarakKiteBoost& out)
{
    out = AnubarakKiteBoost();
    if (SpeedBoostRunning(kiter))
        return false;

    uint32 rank = 0;
    bool shift = false;
    if (kiter->getClass() == CLASS_ROGUE)
        rank = KnownRank(kiter, SPRINT_RANKS);
    else if (kiter->getClass() == CLASS_DRUID)
    {
        bool const cat = kiter->GetShapeshiftForm() == FORM_CAT;
        if (cat || (AnubarakHeroic(kiter) && ReadyInstant(kiter, SPELL_CAT_FORM)))
        {
            rank = KnownRank(kiter, DASH_RANKS);
            shift = !cat;
        }
    }

    if (rank && ReadyInstant(kiter, rank))
    {
        out.spellId = rank;
        out.catForm = shift;
        return true;
    }

    out.nitro = NitroBoostsReady(kiter);
    return out.nitro;
}

bool UnderHandOfProtection(Unit* unit) { return HasAnyRank(unit, HAND_OF_PROTECTION_RANKS); }

float HandLeftS(Unit* kiter)
{
    int32 left = 0;
    for (uint32 rank : HAND_OF_PROTECTION_RANKS)
        if (Aura const* aura = kiter->GetAura(rank))
            left = std::max(left, aura->GetDuration());

    return static_cast<float>(left) / IN_MILLISECONDS;
}

bool HandReady(Player* paladin)
{
    return paladin->getClass() == CLASS_PALADIN && ReadyInstant(paladin, KnownRank(paladin, HAND_OF_PROTECTION_RANKS));
}

uint32 OwnImmunitySpell(Player* kiter)
{
    uint32 spell = 0;
    switch (kiter->getClass())
    {
        case CLASS_PALADIN:
            spell = kiter->HasAura(SPELL_FORBEARANCE) ? 0 : SPELL_DIVINE_SHIELD;
            break;
        case CLASS_MAGE:
            spell = kiter->HasAura(SPELL_HYPOTHERMIA) ? 0 : SPELL_ICE_BLOCK;
            break;
        case CLASS_ROGUE:
            spell = KnownRank(kiter, VANISH_RANKS);
            break;
        case CLASS_HUNTER:
            spell = SPELL_FEIGN_DEATH;
            break;
        default:
            break;
    }

    return spell && AiOf(kiter) && ReadyInstant(kiter, spell) ? spell : 0;
}

bool HandKite(KitePlan const& plan)
{
    return plan.valid && plan.outcome.handS >= 0.0f && !plan.handLanded && !plan.hand.IsEmpty();
}

float CatchLeftS(KitePlan const& plan)
{
    if (!plan.valid || plan.outcome.catchS < 0.0f)
        return -1.0f;

    return std::max(0.0f, plan.outcome.catchS - SinceS(plan.judgedMs));
}

PlanPath PathFrom(KitePlan const& plan, Player* kiter)
{
    return {ToPoint(kiter->GetPosition()), &plan.candidate.track, PlanTick(plan, kiter)};
}

bool KitePatchAvailable(Player* kiter, AnubarakState const& state)
{
    TankPatches const tanks(kiter, state);
    AliveCreatures const spheres = ResolveAlive(kiter, state.spheres);
    return std::any_of(spheres.begin(), spheres.end(), [&tanks](Creature* sphere)
                       { return IsPermafrostPatch(sphere) && !tanks.Holds(sphere) && !tanks.Bars(sphere); });
}

KitePlan& PlanKite(Player* kiter, Creature* spike, AnubarakState& state)
{
    KitePlan& plan = state.kitePlan;
    uint32 const now = getMSTime();
    bool const same = plan.valid && plan.kiter == kiter->GetGUID();
    if (same && getMSTimeDiff(plan.judgedMs, now) < ANUBARAK_KITE_PLAN_JUDGE_MS)
        return plan;

    if (!same)
    {
        plan = KitePlan();
        plan.kiter = kiter->GetGUID();
    }

    plan.handLanded = plan.handLanded || (HandKite(plan) && UnderHandOfProtection(kiter));
    AnubarakKitePlanner::KiteWorld const w = KiteWorldFor(kiter, spike, state, plan);
    bool const bot = AiOf(kiter) != nullptr;
    AnubarakKitePlanner::Plan next;
    if (!bot)
        next = AnubarakKitePlanner::PlanMotion(w, HumanVelocity(kiter, plan, now), KiteRules());
    else
    {
        bool const held = same && plan.candidate.track.size() >= 2;
        next = AnubarakKitePlanner::PlanKite(w, held ? &plan.candidate : nullptr, held ? SinceS(plan.pickedMs) : 0.0f,
                                             held ? SinceS(plan.judgedMs) : 0.0f, KiteRules());
    }

    if (!next.valid)
        return plan;

    bool const picked = !same || !next.kept;
    AnubarakKitePlanner::Ending const before = plan.candidate.ending;
    plan.valid = true;
    plan.judgedMs = now;
    if (picked)
        plan.pickedMs = now;

    plan.candidate = std::move(next.candidate);
    plan.outcome = next.outcome;
    if (!plan.handLanded)
        plan.hand = plan.outcome.handId ? ObjectGuid(plan.outcome.handId) : ObjectGuid::Empty;

    int const patch = plan.candidate.patch;
    plan.patchGuid = patch >= 0 ? ObjectGuid(w.patches[static_cast<size_t>(patch)].id) : ObjectGuid::Empty;
    if (patch >= 0)
        plan.patchPos = Position(w.patches[static_cast<size_t>(patch)].pos.x,
                                 w.patches[static_cast<size_t>(patch)].pos.y, kiter->GetPositionZ());

    if (bot)
    {
        RaidObs::NoteDerived(kiter, "anub.kiteplan", EndingName(plan.candidate.ending));
        RaidObs::NoteDerived(kiter, "anub.kitemove", patch >= 0 ? PatchMoveName(plan.candidate.move) : "none");
        if (picked && RaidObs::Active())
        {
            RaidObs::NoteDerived(kiter, "anub.kitepath", KitePathText(plan));
            RaidObs::NoteDerived(kiter, "anub.kitepred", KitePredText(plan.outcome));
        }

        if (!same || plan.candidate.ending != before)
            NoteHands(kiter);
    }

    return plan;
}

bool AnubarakPursuedBySpike(Player* bot) { return AnubarakEngaged(bot) && bot->HasAura(SPELL_MARK); }

bool KiteAnubarakSpike(RaidWalkAction& legs, Player* bot)
{
    if (FireKiteBoost(bot))
        return true;

    Position step;
    if (!NextKiteStep(bot, step))
        return false;

    BreakCastPinningTheFeet(bot);
    ReleaseStalledWalk(bot);
    bool const off = BookedWalk(bot).lastMoveShort.GetExactDist(step.GetPositionX(), step.GetPositionY(),
                                                                step.GetPositionZ()) > 0.01f;
    return ForceGo(legs, bot, step, !off);
}

bool CastAnubarakKiterImmunity(Player* bot)
{
    PlayerbotAI* botAI = AiOf(bot);
    char const* pick = nullptr;
    if (bot->getClass() == CLASS_PALADIN && KiterKeepsMark(bot) && botAI->CanCastSpell("hand of protection", bot))
        pick = "hand of protection";

    for (auto const& [playerClass, immunity] : KITER_IMMUNITIES)
        if (!pick && playerClass == bot->getClass() && botAI->CanCastSpell(immunity, bot))
            pick = immunity;

    if (!pick)
        return false;

    if (bot->getClass() == CLASS_HUNTER && bot->isMoving())
        bot->StopMoving();

    return botAI->CastSpell(pick, bot);
}

bool AnubarakKiteImmunitiesKept(Player* bot)
{
    return PhaseOf(bot) == AnubarakPhase::Submerged && AnubarakHeroic(bot) && !bot->HasAura(SPELL_MARK);
}

bool AnubarakKiteSprintKept(Player* bot)
{
    return AnubarakEngaged(bot) && AnubarakHeroic(bot) && !bot->HasAura(SPELL_MARK) &&
           PhaseOf(bot) != AnubarakPhase::Swarm;
}

bool AnubarakKiteCatHeld(Player* bot)
{
    return bot->getClass() == CLASS_DRUID && AnubarakEngaged(bot) && AnubarakHeroic(bot) && bot->HasAura(SPELL_MARK) &&
           bot->GetShapeshiftForm() == FORM_CAT && DashRunningOrReady(bot);
}

bool AnubarakKiteCatDropDue(Player* bot)
{
    return bot->IsAlive() && bot->getClass() == CLASS_DRUID && bot->GetShapeshiftForm() == FORM_CAT &&
           (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsRangedDps(bot)) &&
           AnubarakEngaged(bot) && !AnubarakKiteCatHeld(bot);
}

bool DropAnubarakKiteCat(Player* bot)
{
    if (!AnubarakKiteCatDropDue(bot))
        return false;

    AiOf(bot)->RemoveShapeshift();
    return true;
}

bool AnubarakMainTankKeepsBear(Player* bot)
{
    AnubarakState const* state = bot->getClass() == CLASS_DRUID ? StateOf(bot) : nullptr;
    return state && state->phaseValue != AnubarakPhase::None && bot->GetGUID() == state->mainTank &&
           !GetAnubarakBattleResTarget(bot);
}

bool AnubarakMainTankBearDue(Player* bot)
{
    if (!bot->IsAlive() || bot->HasAura(SPELL_MARK) || !AnubarakMainTankKeepsBear(bot))
        return false;

    ShapeshiftForm const form = bot->GetShapeshiftForm();
    PlayerbotAI* botAI = AiOf(bot);
    return form != FORM_BEAR && form != FORM_DIREBEAR &&
           (botAI->CanCastSpell("dire bear form", bot) || botAI->CanCastSpell("bear form", bot));
}

bool CastAnubarakBearForm(Player* bot)
{
    PlayerbotAI* botAI = AiOf(bot);
    auto const shifts = [&](char const* form) { return botAI->CanCastSpell(form, bot) && botAI->CastSpell(form, bot); };
    return AnubarakMainTankBearDue(bot) && (shifts("dire bear form") || shifts("bear form"));
}

bool AnubarakDemonicCircleDue(Player* bot)
{
    if (bot->getClass() != CLASS_WARLOCK || !bot->IsAlive() || !bot->HasSpell(SPELL_CIRCLE_SUMMON) ||
        bot->HasAura(SPELL_MARK) || !AnubarakHeroic(bot))
        return false;

    Aura const* circle = bot->GetAura(SPELL_CIRCLE_SUMMON, bot->GetGUID());
    int32 const left = circle ? circle->GetDuration() : 0;
    if (AnubarakEngaged(bot))
        return !bot->isMoving() && IsAnubarakSurfaced(PhaseOf(bot)) &&
               (!circle || (left >= 0 && left < ANUBARAK_CIRCLE_REFRESH_MS));

    if (GetToCStagingBoss(AiOf(bot)) != ToCStagingBoss::Anubarak || !IsToCStagingHeld(AiOf(bot)))
        return false;

    GameObject* placed = WarlockCircle(bot);
    return !circle || !placed || Dist2d(*placed, ANUBARAK_ROOM_CENTER) > ANUBARAK_CIRCLE_CENTRE_SLACK ||
           (left >= 0 && left < ANUBARAK_CIRCLE_PREPULL_MS);
}

bool PlaceAnubarakCircle(RaidWalkAction& legs, Player* bot)
{
    if (!AnubarakDemonicCircleDue(bot))
        return false;

    Position const& centre = ANUBARAK_ROOM_CENTER;
    if (!AnubarakEngaged(bot) && Dist2d(*bot, centre) > ANUBARAK_CIRCLE_CENTRE_SLACK / 2.0f)
        return legs.MoveTo(bot->GetMapId(), centre.GetPositionX(), centre.GetPositionY(), centre.GetPositionZ(), false,
                           false, false, true, MovementPriority::MOVEMENT_NORMAL, true);

    if (bot->isMoving())
        bot->StopMoving();

    return AiOf(bot)->CastSpell(SPELL_CIRCLE_SUMMON, bot);
}
}
