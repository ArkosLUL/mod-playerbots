/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingWalks.h"

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

#include "Creature.h"
#include "LichKingDefile.h"
#include "LichKingFrostmourne.h"
#include "LichKingHealers.h"
#include "LichKingPlague.h"
#include "LichKingPredict.h"
#include "LichKingReturns.h"
#include "LichKingRound.h"
#include "LichKingSight.h"
#include "LichKingSpirits.h"
#include "LichKingStack.h"
#include "LichKingStands.h"
#include "LichKingSword.h"
#include "LichKingTanks.h"
#include "LichKingTargets.h"
#include "LichKingTraps.h"
#include "LichKingValkyrs.h"
#include "LichKingVile.h"
#include "LichKingWayOut.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr float QUAKE_FROM = 40.0f;
constexpr float QUAKE_TO = 38.0f;
constexpr float ASIDE_FROM_STACK = 30.0f;
constexpr float QUAKE_FLOOR = 44.0f;
constexpr uint32 QUAKE_STAY_MS = 3000;
constexpr float SPHERE_STOP = 25.0f;
constexpr float SPIRIT_NEAR_HIM = 12.0f;
constexpr float SPIRIT_BEHIND = 3.0f;
constexpr float BOUNDARY_ENTER = 3.0f;
constexpr float BOUNDARY_LEAVE = 3.5f;
constexpr float BOUNDARY_RING = 4.0f;
constexpr float BOUNDARY_OUT = 8.0f;
constexpr int BOUNDARY_BEARINGS = 16;
constexpr float CONE_ENTER_DEG = 60.0f;
constexpr float CONE_LEAVE_DEG = 70.0f;
constexpr float BOUNDARY_BACK_DEG = 90.0f;
constexpr float BOUNDARY_SIDE_DEG = CONE_LEAVE_DEG + 5.0f;
constexpr float CONE_SLACK = 2.0f;
constexpr float FRONT_ENTER_DEG = 60.0f;
constexpr float FRONT_LEAVE_DEG = 70.0f;
constexpr float FRONT_SLACK = 3.0f;
constexpr float SHOCKWAVE_REACH = 20.0f;
constexpr float BOUNDARY_SWEEP_STEP = 2.0f;
constexpr float BOUNDARY_SWEEP_MAX = 16.0f;
constexpr float RING_INSET = 2.0f;
constexpr float REACH_INSET = 0.5f;
constexpr float WINTER_RADIUS = 45.0f;
constexpr uint32 WINTER_CAST_MS = 2500;
constexpr float WINTER_TICK[] = {7900.0f, 10600.0f, 10600.0f, 15900.0f};
constexpr float WINTER_NITRO_SHARE = 0.75f;
constexpr uint32 PLAGUE_NITRO_SLACK_MS = 500;
constexpr uint32 DEFILE_CAST_MS = 2000;
constexpr float SHRIEK_REACH = 17.0f;
constexpr float SHRIEK_HALF_DEG = 52.0f;
constexpr float SHRIEK_HALF_DEG_10N = 30.0f;
constexpr float SHRIEK_FLANK_DEG = 20.0f;
constexpr float SHRIEK_BEHIND = 3.0f;
constexpr float SHRIEK_SAMPLE = 1.0f;
constexpr float REAPER_REACH = 25.0f;
constexpr float SEAT_SPARE = 1.0f;
constexpr float STEP_IN_SPARE = 2.0f;
constexpr float STEP_IN_SWEEP = 8.0f;
constexpr float STEP_IN_HEALED = 36.0f;

struct ShriekCone
{
    Position at;
    float facing = 0.0f;
};

enum class ShriekPath : uint8
{
    Clear,
    Detour,
    Blocked
};

bool InShriek(std::vector<ShriekCone> const& cones, Position const& spot, float half)
{
    float const pi = static_cast<float>(M_PI);
    for (ShriekCone const& cone : cones)
    {
        float const distance = cone.at.GetExactDist2d(spot);
        if (distance > SHRIEK_REACH)
            continue;

        float const off = Position::NormalizeOrientation(cone.at.GetAbsoluteAngle(spot) - cone.facing);
        if (std::min(off, 2.0f * pi - off) <= half)
            return true;
    }

    return false;
}

bool SegmentOutOfShriek(std::vector<ShriekCone> const& cones, Position const& from, Position const& to, float half)
{
    float const length = from.GetExactDist2d(to);
    int const steps = std::max(1, static_cast<int>(std::ceil(length / SHRIEK_SAMPLE)));
    for (int i = 1; i <= steps; ++i)
    {
        float const t = static_cast<float>(i) / static_cast<float>(steps);
        Position const at(from.GetPositionX() + (to.GetPositionX() - from.GetPositionX()) * t,
                          from.GetPositionY() + (to.GetPositionY() - from.GetPositionY()) * t, FLOOR_Z);
        if (InShriek(cones, at, half))
            return false;
    }

    return true;
}

ShriekPath ShriekDetour(LateState const& st, Player* bot, Position const& want, Position& out)
{
    out = want;
    LkState const* lk = LkStateOf(bot);
    if (!lk)
        return ShriekPath::Clear;

    float const pi = static_cast<float>(M_PI);
    bool const tenNormal = GetRaidMapDifficulty(bot) == RAID_DIFFICULTY_10MAN_NORMAL;
    float const half = (tenNormal ? SHRIEK_HALF_DEG_10N : SHRIEK_HALF_DEG) * pi / 180.0f;
    Position const from = bot->GetPosition();
    std::vector<ShriekCone> cones;
    for (SpiritInfo const& spirit : lk->spirits)
    {
        Creature* unit = spirit.inCombat && spirit.victim != bot->GetGUID() ? CreatureOf(bot, spirit.guid) : nullptr;
        Unit* victim = unit ? unit->GetVictim() : nullptr;
        if (!victim)
            continue;

        ShriekCone const cone{unit->GetPosition(), unit->GetAbsoluteAngle(victim)};
        if (!InShriek({cone}, from, half))
            cones.push_back(cone);
    }

    if (cones.empty() || SegmentOutOfShriek(cones, from, want, half))
        return ShriekPath::Clear;

    float const flank = half + SHRIEK_FLANK_DEG * pi / 180.0f;
    bool found = false;
    float best = 0.0f;
    for (ShriekCone const& cone : cones)
    {
        std::pair<float, float> const offsets[] = {
            {cone.facing + flank, SHRIEK_REACH + 2.0f}, {cone.facing - flank, SHRIEK_REACH + 2.0f}, {cone.facing + pi, SHRIEK_BEHIND}};
        for (auto const& [angle, reach] : offsets)
        {
            Position const spot(cone.at.GetPositionX() + reach * std::cos(angle),
                                cone.at.GetPositionY() + reach * std::sin(angle), FLOOR_Z);
            if (!PlatformAccepts(bot, spot) || PuddleFouls(st, spot) || InShriek(cones, spot, half) ||
                !SegmentOutOfShriek(cones, from, spot, half))
                continue;

            float const cost = from.GetExactDist2d(spot) + spot.GetExactDist2d(want);
            if (!found || cost < best)
            {
                found = true;
                best = cost;
                out = spot;
            }
        }
    }

    return found ? ShriekPath::Detour : ShriekPath::Blocked;
}

float ExitDistance(Position const& from, Position const& to, float radius)
{
    float const dx = to.GetPositionX() - from.GetPositionX();
    float const dy = to.GetPositionY() - from.GetPositionY();
    float const fx = from.GetPositionX() - LK_CENTER.GetPositionX();
    float const fy = from.GetPositionY() - LK_CENTER.GetPositionY();
    float const a = dx * dx + dy * dy;
    float const b = 2.0f * (fx * dx + fy * dy);
    float const c = fx * fx + fy * fy - radius * radius;
    if (a < 0.0001f || c >= 0.0f)
        return 0.0f;

    float const t = (-b + std::sqrt(b * b - 4.0f * a * c)) / (2.0f * a);
    return t >= 1.0f ? -1.0f : t * std::sqrt(a);
}

float InsideDistance(Position const& from, Position const& to, float radius)
{
    float const length = from.GetExactDist2d(to);
    float walked = 0.0f;
    while (walked < length && Toward(from, to, walked).GetExactDist2d(LK_CENTER) > radius)
        walked += 1.0f;

    return std::min(walked, length);
}

bool SphereStops(LkState const& st, Player* bot, uint32 now)
{
    if (!WalksIn(st, now) || IsLkTankPlayer(bot) || bot->GetExactDist2d(LK_CENTER) > QUAKE_FLOOR)
        return false;

    return std::any_of(st.spheres.begin(), st.spheres.end(), [&](SphereInfo const& sphere)
                       { return sphere.inCombat && bot->GetExactDist2d(sphere.pos) <= SPHERE_STOP; });
}

void UpdateQuakeWalk(LkState const& st, LkBotState& bs, Player* bot, Creature* boss, uint32 now)
{
    bs.quakeStop = false;
    if (!st.quake)
    {
        bs.quake = false;
        bs.quakeLeft = false;
        return;
    }

    if (bot->GetGUID() == st.freeTank && IsAside(st, now))
    {
        bs.quake = true;
        bs.quakeSpot = AsideSpot(st, bot);
        bs.quakeNote = "quake aside";
        return;
    }

    bs.quakeNote = "quake";
    if (st.quakeSecond)
    {
        if (bs.quake || bot->GetExactDist2d(LK_CENTER) <= QUAKE_FROM)
            return;

        if (KeepsSpiritsOut(st, bot, now))
        {
            bs.quakeNote = "quake stay";
            return;
        }

        bs.quake = true;
        bs.quakeSpot = AtRadius(bot->GetPosition(), QUAKE_TO);
        return;
    }

    bs.quake = getMSTimeDiff(st.quakeMs, now) >= QUAKE_STAY_MS;
    if (!bs.quake)
        return;

    if (!bs.quakeLeft)
    {
        bs.quakeLeft = true;
        bs.quakeSpot = WalkInSpot(st, bot, boss);
    }

    bs.quakeStop = SphereStops(st, bot, now);
    bs.quake = !bs.quakeStop;
    bs.quakeNote = bs.quakeStop ? "quake sphere" : "quake in";
}

enum class Foul : uint8
{
    None,
    Cone,
    Inside
};

bool TurnsAway(LkState const& st, Unit* shambling)
{
    Unit* victim = shambling->GetVictim();
    return victim && victim->GetGUID() == st.freeTank && AtPile(st, shambling->GetPosition(), 0.0f);
}

bool InArc(Unit* shambling, Position const& spot, float heading, float arc)
{
    float const off = Position::NormalizeOrientation(shambling->GetAbsoluteAngle(spot) - heading);
    return off < arc || off > 2.0f * static_cast<float>(M_PI) - arc;
}

Foul FoulOf(LkState const& st, Player* bot, Unit* shambling, Position const& spot, float inside, float coneDeg)
{
    Unit* victim = shambling->GetVictim();
    if (!victim || victim == bot)
        return Foul::None;

    float const distance = shambling->GetExactDist2d(spot);
    if (distance < inside)
        return Foul::Inside;

    if (distance >= SHOCKWAVE_REACH + CONE_SLACK)
        return Foul::None;

    float const arc = coneDeg * static_cast<float>(M_PI) / 180.0f;
    bool const cone = InArc(shambling, spot, shambling->GetAbsoluteAngle(victim), arc) ||
                      (TurnsAway(st, shambling) && InArc(shambling, spot, st.away, arc));
    return cone ? Foul::Cone : Foul::None;
}

Foul ShamblingFoul(LkState const& st, Player* bot, Position const& spot, float inside, float coneDeg,
                   Unit** by = nullptr)
{
    Foul worst = Foul::None;
    for (AddInfo const& add : st.adds)
        if (Creature* unit = add.entry == NPC_LK_SHAMBLING_HORROR ? CreatureOf(bot, add.guid) : nullptr)
        {
            Foul const foul = FoulOf(st, bot, unit, spot, inside, coneDeg);
            if (foul <= worst)
                continue;

            worst = foul;
            if (by)
                *by = unit;
        }

    return worst;
}

Unit* BoundaryCenter(LkState const& st, Player* bot, Unit* pick)
{
    if (st.phase != IccLichKingPhaseId::One || !IsRaidDpsBot(bot) || !PlayerbotAI::IsMelee(bot))
        return nullptr;

    if (pick)
        return pick;

    Unit* nearest = nullptr;
    for (AddInfo const& add : st.adds)
        if (Creature* unit = add.entry == NPC_LK_SHAMBLING_HORROR ? CreatureOf(bot, add.guid) : nullptr)
            if (!nearest || bot->GetExactDist2d(unit) < bot->GetExactDist2d(nearest))
                nearest = unit;

    return nearest;
}

bool BoundaryStandable(LkState const& st, Player* bot, Position const& from, Position const& spot,
                       FloorContext const& ctx, Unit const* center)
{
    return FloorAccepts(bot, spot.GetPositionX(), spot.GetPositionY(), ctx) &&
           (st.traps.empty() || (NearestTrap(st, spot) >= TRAP_CLEAR && SegmentClearOfTraps(st, from, spot))) &&
           SeesFight(st, bot, spot, center);
}

bool BoundaryRingSpot(LkState const& st, Player* bot, Unit* center, bool ownFoul, Position& out)
{
    bool const shambling = center->GetEntry() == NPC_LK_SHAMBLING_HORROR;
    Unit* victim = center->GetVictim();
    float const ring = shambling ? BOUNDARY_RING : std::max(bot->GetMeleeRange(center) - RING_INSET, BOUNDARY_RING);
    float const outer = std::max(bot->GetMeleeRange(center) - REACH_INSET, ring);
    FloorContext const ctx = FloorContextOf(bot);
    Position const from = bot->GetPosition();
    Position const at = center->GetPosition();
    float const facing = victim ? at.GetAbsoluteAngle(victim) : 0.0f;
    float const pi = static_cast<float>(M_PI);
    std::pair<float, float> const passes[] = {{ring, BOUNDARY_BACK_DEG},         {outer, BOUNDARY_BACK_DEG},
                                              {ring, BOUNDARY_SIDE_DEG},         {outer, BOUNDARY_SIDE_DEG},
                                              {BOUNDARY_OUT, BOUNDARY_BACK_DEG}, {BOUNDARY_OUT, BOUNDARY_SIDE_DEG}};
    bool found = false;
    bool clean = false;
    float best = 0.0f;
    for (auto const& [radius, offDeg] : passes)
    {
        float const arc = offDeg * pi / 180.0f;
        for (int k = 0; k < BOUNDARY_BEARINGS; ++k)
        {
            float const angle = static_cast<float>(k) * 2.0f * pi / BOUNDARY_BEARINGS;
            float const off = Position::NormalizeOrientation(angle - facing);
            if (victim && (off < arc || off > 2.0f * pi - arc))
                continue;

            Position const spot(at.GetPositionX() + radius * std::cos(angle),
                                at.GetPositionY() + radius * std::sin(angle), FLOOR_Z);
            if (!BoundaryStandable(st, bot, from, spot, ctx, center))
                continue;

            bool const spotClean = ShamblingFoul(st, bot, spot, BOUNDARY_ENTER, CONE_ENTER_DEG) == Foul::None;
            if (!spotClean && !ownFoul)
                continue;

            float const distance = from.GetExactDist2d(spot);
            if (!found || (spotClean && !clean) || (spotClean == clean && distance < best))
            {
                found = true;
                clean = spotClean;
                best = distance;
                out = spot;
            }
        }

        if (clean)
            break;
    }

    return found;
}

bool BoundarySweepSpot(LkState const& st, Player* bot, Unit* center, Position& out)
{
    FloorContext const ctx = FloorContextOf(bot);
    Position const from = bot->GetPosition();
    Position const keep = center->GetPosition();
    float const pi = static_cast<float>(M_PI);
    for (float radius = BOUNDARY_SWEEP_STEP; radius <= BOUNDARY_SWEEP_MAX; radius += BOUNDARY_SWEEP_STEP)
    {
        bool found = false;
        float best = 0.0f;
        for (int k = 0; k < BOUNDARY_BEARINGS; ++k)
        {
            float const angle = static_cast<float>(k) * 2.0f * pi / BOUNDARY_BEARINGS;
            Position const spot(from.GetPositionX() + radius * std::cos(angle),
                                from.GetPositionY() + radius * std::sin(angle), FLOOR_Z);
            if (!BoundaryStandable(st, bot, from, spot, ctx, center) ||
                ShamblingFoul(st, bot, spot, BOUNDARY_LEAVE, CONE_LEAVE_DEG) != Foul::None)
                continue;

            float const toward = spot.GetExactDist2d(keep);
            if (!found || toward < best)
            {
                found = true;
                best = toward;
                out = spot;
            }
        }

        if (found)
            return true;
    }

    return false;
}

bool InFrontOfHim(LkState const& st, LkBotState const& bs, Player* bot, Unit* pick, Creature* boss)
{
    if (st.phase != IccLichKingPhaseId::One || bs.stand != StandKind::None || !boss->IsInCombat() ||
        !IsRaidDpsBot(bot) || !PlayerbotAI::IsMelee(bot) || (pick ? pick != boss : bot->GetVictim() != boss))
        return false;

    Unit* victim = boss->GetVictim();
    if (!victim || victim == bot || bot->GetExactDist2d(boss) > bot->GetMeleeRange(boss) + FRONT_SLACK)
        return false;

    float const arc = (bs.boundaryFront ? FRONT_LEAVE_DEG : FRONT_ENTER_DEG) * static_cast<float>(M_PI) / 180.0f;
    return InArc(boss, bot->GetPosition(), boss->GetAbsoluteAngle(victim), arc);
}

void UpdateBoundary(LkState const& st, LkBotState& bs, Player* bot, Unit* pick, Creature* boss)
{
    Unit* center = bs.stand == StandKind::None ? BoundaryCenter(st, bot, pick) : nullptr;
    Unit* victim = center ? center->GetVictim() : nullptr;
    bool const shambling = center && center->GetEntry() == NPC_LK_SHAMBLING_HORROR;
    float const inside = bs.boundary ? BOUNDARY_LEAVE : BOUNDARY_ENTER;
    float const cone = bs.boundary ? CONE_LEAVE_DEG : CONE_ENTER_DEG;
    Position const from = bot->GetPosition();
    Unit* fouler = nullptr;
    Foul const foul = center && (!shambling || (victim && victim != bot))
                          ? ShamblingFoul(st, bot, from, inside, cone, &fouler)
                          : Foul::None;
    bs.boundaryBlind = false;
    if (foul == Foul::None)
    {
        bs.boundaryBlind = center && center == pick && !InSight(bot, from, pick) &&
                           (BoundaryRingSpot(st, bot, pick, false, bs.boundarySpot) ||
                            BoundarySweepSpot(st, bot, pick, bs.boundarySpot));
        bs.boundaryFront = !bs.boundaryBlind && InFrontOfHim(st, bs, bot, pick, boss) &&
                           BoundaryRingSpot(st, bot, boss, false, bs.boundarySpot);
        bs.boundary = bs.boundaryBlind || bs.boundaryFront;
        bs.boundaryCone = false;
        bs.boundaryAdd.Clear();
        return;
    }

    bool const ownFoul = shambling && FoulOf(st, bot, center, from, inside, cone) != Foul::None;
    bool const found = BoundaryRingSpot(st, bot, center, ownFoul, bs.boundarySpot) ||
                       BoundarySweepSpot(st, bot, center, bs.boundarySpot);
    bs.boundary = found;
    bs.boundaryFront = false;
    bs.boundaryCone = found && foul == Foul::Cone;
    bs.boundaryAdd = found && fouler ? fouler->GetGUID() : ObjectGuid::Empty;
}

bool ShockedOnWayOut(LkState const& st, Player* bot, Creature* boss)
{
    ObjectGuid const own = bot->GetGUID();
    bool const leaves = st.phase == IccLichKingPhaseId::One
                            ? IsOnWayOut(st, bot)
                            : st.phase == IccLichKingPhaseId::Winter1 && WinterLandsInMs(boss) > 0;
    return leaves && own == st.freeTank && std::any_of(st.adds.begin(), st.adds.end(), [&own](AddInfo const& add)
                                                       { return add.shocking && add.victim == own; });
}

void SetWalk(LkBotState& bs, Player* bot, WalkKind kind, Position const& spot)
{
    if (kind != bs.walk || (kind != WalkKind::None && bs.walkSpot.GetExactDist2d(spot) > 0.5f))
    {
        bs.walk = kind;
        bs.walkSpot = spot;
        bs.walkParked = false;
    }

    if (kind == WalkKind::None)
        return;

    float const distance = bot->GetExactDist2d(bs.walkSpot);
    bs.walkParked = bs.walkParked ? distance <= UNPARK : distance <= PARK;
}

bool StandResting(LkBotState const& bs) { return bs.standResting; }

Unit* MeleeSpiritPick(PlayerbotAI* botAI, LateState const& st)
{
    Player* bot = botAI->GetBot();
    if (!st.stackValid || !IsRaidDpsBot(bot) || PlayerbotAI::IsRanged(bot))
        return nullptr;

    Unit* pick = GetLkTarget(botAI);
    return pick && (pick->GetEntry() == NPC_LK_RAGING_SPIRIT || pick->GetEntry() == NPC_LK_SHAMBLING_HORROR) ? pick
                                                                                                           : nullptr;
}

bool HeldToHeal(LateState const& st, LateBot const& bs, PlayerbotAI* botAI, uint32 now)
{
    Player* bot = botAI->GetBot();
    LkState const* lk = LkStateOf(bot);
    if (!lk || StackOnEdge(st))
        return false;

    if (PredictiveHealing::DueSpike(lk->prediction, bot))
        return true;

    return !ValkyrGrabDue(st, now) && (IsLkTankHealDue(botAI) || StandsToHeal(*lk, bot, bs.healHeld));
}

bool BehindSpirit(LateState const& st, Player* bot, Unit* spirit, Position& out)
{
    Unit* victim = spirit ? spirit->GetVictim() : nullptr;
    if (!victim || victim == bot)
        return false;

    out = Toward(spirit->GetPosition(), victim->GetPosition(), -SPIRIT_BEHIND);
    out.m_positionZ = FloorZ();
    return PlatformAccepts(bot, out) && !PuddleFouls(st, out);
}

void SetWalk(LateBot& bs, Player* bot, LateWalkKind kind, Position const& spot, float unpark)
{
    if (kind != bs.walk || (kind != LateWalkKind::None && bs.walkSpot.GetExactDist2d(spot) > SPOT_MOVED))
    {
        bs.walk = kind;
        bs.walkSpot = spot;
        bs.walkParked = false;
    }

    if (kind == LateWalkKind::None)
        return;

    float const distance = bot->GetExactDist2d(bs.walkSpot);
    bs.walkParked = bs.walkParked ? distance <= unpark : distance <= PARK;
}

void WriteNotes(Player* bot, std::string const& stack, std::string const& defile, std::string const& valkyr,
                char const* vile, std::string const& harvest, std::string const& bomb, bool siphonEnded)
{
    if (!RaidObs::Active())
        return;

    NoteDerived(bot, "lk.stack", stack);
    NoteDerived(bot, "lk.defilerun", defile);
    NoteDerived(bot, "lk.valkyr", valkyr);
    NoteDerived(bot, "lk.vile", vile);
    NoteDerived(bot, "lk.harvest", harvest);
    NoteDerived(bot, "lk.bombdodge", bomb);
    if (siphonEnded)
        NoteDerived(bot, "lk.siphon", "none");
}

bool WalkOf(PlayerbotAI* botAI, WalkKind kind, Position& spot)
{
    LkState const* st = StateOf(botAI);
    LkBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    if (!bs || bs->walk != kind || bs->walkParked)
        return false;

    spot = bs->walkSpot;
    return true;
}

bool WalkOf(PlayerbotAI* botAI, std::initializer_list<LateWalkKind> kinds, Position& spot)
{
    LateState const* st = LateStateOf(botAI);
    LateBot const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    if (!bs || bs->walkParked || std::find(kinds.begin(), kinds.end(), bs->walk) == kinds.end())
        return false;

    spot = bs->walkSpot;
    return true;
}
}

uint32 RunMs(Player* bot, float distance)
{
    return static_cast<uint32>(distance / std::max(bot->GetSpeed(MOVE_RUN), 1.0f) * 1000.0f);
}

uint32 ExitRunMs(Player* bot, Position const& to)
{
    Position const from = bot->GetPosition();
    float const exit = ExitDistance(from, to, WINTER_RADIUS);
    return RunMs(bot, exit < 0.0f ? from.GetExactDist2d(to) : exit);
}

uint32 WinterLandsInMs(Creature* boss)
{
    for (uint32 const spellId : ICC_LK_FIRST_WINTER)
        if (boss->HasAura(spellId))
            return 0;

    for (uint32 const spellId : ICC_LK_SECOND_WINTER)
        if (boss->HasAura(spellId))
            return 0;

    Spell* cast = boss->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (cast && IccBossCastingRemorselessWinter(boss))
        return static_cast<uint32>(std::max(0, cast->GetCastTimeRemaining()));

    float const walk = boss->GetExactDist2d(LK_CENTER) / std::max(boss->GetSpeed(MOVE_RUN), 1.0f);
    return static_cast<uint32>(walk * 1000.0f) + WINTER_CAST_MS;
}

bool ShamblingFouls(LkState const& st, Player* bot, Position const& spot)
{
    return ShamblingFoul(st, bot, spot, BOUNDARY_ENTER, CONE_ENTER_DEG) != Foul::None;
}

void UpdateQuake(LkState& st, Creature* boss, uint32 now)
{
    bool const passive = boss->HasReactState(REACT_PASSIVE);
    if (!IsWinter(st.phase) || !passive)
    {
        st.quake = false;
        return;
    }

    Spell* cast = boss->FindCurrentSpellBySpellId(SPELL_QUAKE);
    if (!cast || st.quake)
        return;

    st.quake = true;
    st.quakeMs = now - static_cast<uint32>(std::max(0, cast->GetCastTime() - cast->GetCastTimeRemaining()));
    st.quakeSecond = st.phase == IccLichKingPhaseId::Winter2;
}

void UpdateWalks(LkState& st, LkBotState& bs, Player* bot, Creature* boss, Unit* pick, uint32 now)
{
    if (UnableToAct(bot))
    {
        bs = LkBotState();
        return;
    }

    std::vector<Player*> const members = LkMembersOnMap(bot);
    UpdateQuakeWalk(st, bs, bot, boss, now);
    UpdateStand(st, bs, bot, boss, now);
    UpdateTrap(st, bs, bot, boss, now);
    UpdatePlague(st, bs, bot, members, now);
    UpdateTrapReach(st, bs, bot, pick, now);
    UpdateBoundary(st, bs, bot, pick, boss);

    bool const plagueWalk = bs.plague != PlagueMode::None && bs.plagueValid;
    bool const standWalk = bs.stand != StandKind::None && !bs.standHeld && !StandResting(bs);
    bs.shockStop = standWalk && !st.quake && !bs.quake && !bs.trap && !plagueWalk && !bs.boundary &&
                   ShockedOnWayOut(st, bot, boss);
    if (bs.quake)
        SetWalk(bs, bot, WalkKind::Quake, bs.quakeSpot);
    else if (st.quake)
        SetWalk(bs, bot, WalkKind::None, Position());
    else if (bs.trap)
        SetWalk(bs, bot, WalkKind::Trap, bs.trapSpot);
    else if (plagueWalk)
        SetWalk(bs, bot, WalkKind::Plague, bs.plagueSpot);
    else if (bs.boundary)
        SetWalk(bs, bot, WalkKind::Boundary, bs.boundarySpot);
    else if (bs.shockStop)
        SetWalk(bs, bot, WalkKind::None, Position());
    else if (bs.reach && bs.reachValid)
        SetWalk(bs, bot, WalkKind::Reach, bs.reachSpot);
    else if (standWalk)
        SetWalk(bs, bot, WalkKind::Stand, bs.standSpot);
    else
        SetWalk(bs, bot, WalkKind::None, Position());

    bs.owned = bs.walk != WalkKind::None || st.quake || bs.reach ||
               (bs.stand != StandKind::None && !StandResting(bs));
}

void Leave(LateState& st, Player* bot)
{
    auto const itr = st.bots.find(bot->GetGUID());
    if (itr == st.bots.end())
        return;

    st.bots.erase(itr);
    WriteNotes(bot, "none", "none", "none", "none", "none", "none", true);
}

void KeepReaperReach(LateState const& st, Player* bot, Creature* boss, Position& want, std::string& note)
{
    if (want.GetExactDist2d(boss) <= REAPER_REACH)
        return;

    Position spot = Toward(boss->GetPosition(), want, REAPER_REACH);
    spot.m_positionZ = FloorZ();
    if (!PlatformAccepts(bot, spot) || PuddleFouls(st, spot))
        return;

    want = spot;
    note += " reaper";
}

void StepInToHim(LateState const& st, Player* bot, Creature* boss, Position& want, std::string& note)
{
    float const reach = RANGED_REACH + bot->GetCombatReach() + boss->GetCombatReach();
    if (want.GetExactDist2d(boss) <= reach - SEAT_SPARE)
        return;

    if (!bot->isMoving() && InReach(bot, boss) && bot->GetExactDist2d(st.camp) <= STEP_IN_HEALED)
    {
        want = bot->GetPosition();
        note += " reach";
        return;
    }

    Accept const accept = [&](Position const& p)
    { return p.GetExactDist2d(boss) <= reach - SEAT_SPARE && PlatformAccepts(bot, p) && !PuddleFouls(st, p); };
    Position spot = Toward(boss->GetPosition(), want, reach - STEP_IN_SPARE);
    spot.m_positionZ = FloorZ();
    if (!accept(spot) &&
        !Sweep(spot, std::vector<HazardCircle>(), STEP_IN_SWEEP, SWEEP_STEP, accept, &want, FloorZ(), spot))
        return;

    want = spot;
    note += " reach";
}

void UpdateBot(LateState& st, LateBot& bs, PlayerbotAI* botAI, Creature* boss, IccLichKingPhaseId phase, bool inFm,
               uint32 now)
{
    Player* bot = botAI->GetBot();
    bs.phase = phase;
    bs.guard = 0;
    bs.trapDue = false;
    bs.controlTarget.Clear();
    bs.controlSpell = 0;
    bs.controlStun = false;
    bs.harvest = LkHarvestDuty::None;
    bs.harvestTarget.Clear();
    bs.harvestSpell.clear();
    bs.harvestStun = 0;
    bs.terenasLow = bs.terenasLow || !inFm;

    std::string stackNote = "none";
    std::string defileNote = "none";
    std::string valkyrNote = "none";
    std::string harvestNote = "none";
    std::string bombNote = "none";
    char const* vileNote = "none";

    LateWalkKind kind = LateWalkKind::None;
    Position spot;
    float unpark = UNPARK;
    bool hold = false;
    bool healHeld = false;
    bool sphereHeld = false;

    bool const platformPhase = phase == IccLichKingPhaseId::Two || phase == IccLichKingPhaseId::Three;
    bool const stuck = !bot->IsAlive() || bot->GetVehicle() || HarvestStunned(bot, boss);
    if (inFm && bot->IsAlive())
    {
        hold = true;
        if (IsHeroic(bot))
        {
            stackNote = "fm";
            FrostmourneWalk(st, bot, kind, spot, unpark, bombNote);
            if (kind != LateWalkKind::None && StandsToChannel(st, botAI, now))
            {
                kind = LateWalkKind::None;
                stackNote = "fm channel";
            }
        }
        else
        {
            HarvestDuty(st, bs, botAI, harvestNote);
            WardenWalk(st, bot, kind, spot);
        }
    }
    else if (!inFm && !stuck && platformPhase)
    {
        Position want;
        bool const assigned = StackSpotOf(st, bot, phase, want, stackNote);
        LkState const* lk = LkStateOf(bot);
        if (assigned && bot->GetGUID() == st.freeTank && lk && IsAside(*lk, now))
        {
            want = AsideSpot(*lk, bot);
            stackNote = phase == IccLichKingPhaseId::Two ? "p2 aside" : "p3 aside";
            if (phase == IccLichKingPhaseId::Three && want.GetExactDist2d(st.stackCentre) > ASIDE_FROM_STACK)
            {
                want = Toward(st.stackCentre, want, ASIDE_FROM_STACK);
                want.m_positionZ = FloorZ();
            }
        }
        else if (assigned && bot->GetGUID() == st.freeTank && IsLkReaperTauntKept(botAI))
            KeepReaperReach(st, bot, boss, want, stackNote);

        Position circle;
        bs.circle = assigned && CircleDue(st, bs, bot, want, now, circle);
        if (bs.circle)
        {
            want = circle;
            stackNote = "p2 circle";
        }

        Position const* prefer = assigned ? &want : nullptr;
        EdgeDuty(st, bs, bot, prefer, phase, now);

        if (bot->GetGUID() == st.soaker && st.wave)
            vileNote = "soak";
        else if (bot->GetGUID() == st.trapper && st.wave && !st.trapDropped)
            vileNote = "trap";
        else if (bot->GetGUID() == st.sacrificer && st.wave && !st.sacrificed)
            vileNote = "sacrifice";

        if (!DefileWalk(st, bs, bot, prefer, now, kind, spot, defileNote) &&
            !(phase == IccLichKingPhaseId::Three && VileWalk(st, bs, botAI, kind, spot)))
        {
            Position edgeStep;
            bool const edging = bs.edge && bs.edgeValid;
            if (edging)
            {
                bs.chase.Clear();
                bs.roundValid = false;
                bs.ledge = false;
            }
            else
                UpdateChase(st, bs, bot, phase);

            if ((bs.roundValid || bs.ledge) && IsLkMovementOwned(botAI))
                bs.roundValid = bs.ledge = false;

            Unit* spirit = assigned && !edging ? MeleeSpiritPick(botAI, st) : nullptr;
            Position behind;
            bool const stepBehind = spirit && !bs.chase && !IsLkMovementOwned(botAI) &&
                                    BehindSpirit(st, bot, spirit, behind);

            if (edging)
            {
                if (PlanStep(st, bot, bs.edgeSpot, edgeStep))
                {
                    kind = LateWalkKind::Edge;
                    spot = edgeStep;
                }
            }
            else if (bs.roundValid)
            {
                kind = LateWalkKind::Round;
                spot = bs.roundStep;
            }
            else if (bs.ledge)
            {
                kind = LateWalkKind::Ledge;
                spot = bs.ledgeStep;
            }
            else if (stepBehind || (spirit && spirit->GetExactDist2d(st.anchor) <= SPIRIT_NEAR_HIM))
            {
                stackNote = phase == IccLichKingPhaseId::Two
                                ? std::string("p2 spirit")
                                : std::string("p3 ") + SideName(st.side.Get()) + " spirit";
                Position step;
                if (stepBehind && PlanStep(st, bot, behind, step))
                {
                    kind = LateWalkKind::Stack;
                    spot = step;
                }
            }
            else if (!bs.chase && assigned && !IsLkMovementOwned(botAI))
            {
                if (StandsApart(st, bot) && !bs.circle && !bs.edgeCast && GetLkTarget(botAI) == boss)
                    StepInToHim(st, bot, boss, want, stackNote);

                Position target;
                ShriekPath const path = ShriekDetour(st, bot, want, target);
                if (path != ShriekPath::Clear)
                    stackNote += " cone";

                Position step;
                if (lk && SphereStops(*lk, bot, now))
                {
                    stackNote += " sphere";
                    hold = true;
                    sphereHeld = true;
                }
                else if (GetLkDrainHealTarget(botAI) ||
                         (phase == IccLichKingPhaseId::Two && HeldToHeal(st, bs, botAI, now)))
                {
                    stackNote += " heal";
                    hold = true;
                    healHeld = true;
                }
                else if (path != ShriekPath::Blocked && PlanStep(st, bot, target, step))
                {
                    kind = LateWalkKind::Stack;
                    spot = step;
                }
                else
                    hold = true;
            }
            else if (bs.chase && PlayerbotAI::IsRanged(bot))
                hold = true;
        }
        else
        {
            bs.roundValid = bs.ledge = false;
        }

        ValkyrDuty(st, bs, bot, phase, valkyrNote);
    }

    if (stuck || !platformPhase || inFm)
    {
        bs.chase.Clear();
        bs.roundValid = bs.ledge = false;
    }

    SetWalk(bs, bot, kind, spot, unpark);
    bs.owned = kind != LateWalkKind::None || hold;
    bs.healHeld = healHeld;
    bs.sphereHeld = sphereHeld;
    bs.reachHeld = kind == LateWalkKind::Round || kind == LateWalkKind::Ledge ||
                   (inFm && bot->IsAlive() && IsHeroic(bot));

    bool const siphoning = phase == IccLichKingPhaseId::Two && bot->GetGUID() == st.freeTank &&
                           std::any_of(st.valkyrs.begin(), st.valkyrs.end(),
                                       [](ValkyrInfo const& valkyr) { return valkyr.siphoner; });
    WriteNotes(bot, stackNote, defileNote, valkyrNote, vileNote, harvestNote, bombNote, !siphoning);
}

bool IsLkMovementOwned(PlayerbotAI* botAI)
{
    LkState const* st = StateOf(botAI);
    LkBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->owned;
}

bool GetLkQuakeWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Quake, spot); }

bool IsLkSphereStopDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->isMoving())
        return false;

    LkState const* st = StateOf(botAI);
    LkBotState const* bs = st ? BotOf(*st, bot) : nullptr;
    LateState const* late = LateStateOf(botAI);
    LateBot const* lateBot = late ? BotOf(*late, bot) : nullptr;
    return (bs && (bs->quakeStop || bs->shockStop)) || (lateBot && lateBot->sphereHeld);
}

bool GetLkTrapWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Trap, spot); }
bool GetLkPlagueWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, WalkKind::Plague, spot); }
bool GetLkStandWalk(PlayerbotAI* botAI, Position& spot)
{
    return WalkOf(botAI, WalkKind::Stand, spot) || WalkOf(botAI, WalkKind::Reach, spot) ||
           WalkOf(botAI, WalkKind::Boundary, spot);
}

bool IsLkStandUrgent(PlayerbotAI* botAI)
{
    LkState const* st = StateOf(botAI);
    LkBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && (bs->stand == StandKind::Winter || bs->stand == StandKind::Spirit ||
                  (bs->stand == StandKind::AddTank && bs->standReach));
}

bool IsLkLateMovementOwned(PlayerbotAI* botAI)
{
    LateState const* st = LateStateOf(botAI);
    LateBot const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->owned;
}

bool GetLkDefileWalk(PlayerbotAI* botAI, Position& spot)
{
    return WalkOf(botAI,
                  {LateWalkKind::DefileRun, LateWalkKind::DefileClear, LateWalkKind::DefileSpread, LateWalkKind::Puddle},
                  spot);
}

bool GetLkVileWalk(PlayerbotAI* botAI, Position& spot) { return WalkOf(botAI, {LateWalkKind::Soak, LateWalkKind::Trap}, spot); }

bool GetLkFrostmourneWalk(PlayerbotAI* botAI, Position& spot)
{
    return WalkOf(botAI, {LateWalkKind::FrostmourneLead, LateWalkKind::FrostmourneFollow}, spot);
}

bool IsLkLateReachHeld(PlayerbotAI* botAI)
{
    LateState const* st = LateStateOf(botAI);
    LateBot const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->reachHeld;
}

bool IsLkLateWalkDue(PlayerbotAI* botAI)
{
    LateState const* st = LateStateOf(botAI);
    LateBot const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->walk != LateWalkKind::None && !bs->walkParked;
}

bool GetLkStackWalk(PlayerbotAI* botAI, Position& spot)
{
    return WalkOf(botAI, {LateWalkKind::Stack, LateWalkKind::Round, LateWalkKind::Edge, LateWalkKind::Ledge}, spot);
}

bool IsLkStackHeldToHeal(PlayerbotAI* botAI)
{
    LateState const* st = LateStateOf(botAI);
    LateBot const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->healHeld;
}

bool IsLkDefileRun(PlayerbotAI* botAI)
{
    LateState const* st = LateStateOf(botAI);
    LateBot const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->walk == LateWalkKind::DefileRun;
}

bool IsLkQuakeRunTight(PlayerbotAI* botAI, Position const& spot)
{
    Player* bot = botAI->GetBot();
    float const outside = InsideDistance(bot->GetPosition(), spot, QUAKE_FLOOR);
    if (outside <= 0.0f)
        return false;

    Creature* boss = GetLkBoss(botAI);
    Spell* quake = boss ? boss->FindCurrentSpellBySpellId(SPELL_QUAKE) : nullptr;
    return !quake || RunMs(bot, outside) > static_cast<uint32>(std::max(0, quake->GetCastTimeRemaining()));
}

bool IsLkPlagueRunTight(PlayerbotAI* botAI, Position const& spot)
{
    Player* bot = botAI->GetBot();
    Aura const* plague = PlagueAura(bot);
    AuraEffect const* tick = plague ? plague->GetEffect(EFFECT_0) : nullptr;
    if (!tick)
        return false;

    int32 const left = std::max(0, tick->GetPeriodicTimer() - PLAGUE_TICK_MARGIN_MS);
    return RunMs(bot, bot->GetExactDist2d(spot)) + PLAGUE_NITRO_SLACK_MS > static_cast<uint32>(left);
}

bool IsLkWinterRunTight(PlayerbotAI* botAI, Position const& spot)
{
    Creature* boss = nullptr;
    LkState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !boss || !IsWinter(st->phase))
        return false;

    float const exit = ExitDistance(bot->GetPosition(), spot, WINTER_RADIUS);
    if (exit <= 0.0f)
        return false;

    uint32 const outMs = RunMs(bot, exit);
    uint32 const landMs = WinterLandsInMs(boss);
    if (outMs <= landMs)
        return false;

    if (st->phase == IccLichKingPhaseId::Winter2 && !IsLkTankPlayer(bot))
        return true;

    size_t const difficulty = std::min(static_cast<size_t>(GetRaidMapDifficulty(bot)), std::size(WINTER_TICK) - 1);
    float const taken = static_cast<float>(outMs - landMs) / 1000.0f * WINTER_TICK[difficulty];
    return taken >= WINTER_NITRO_SHARE * static_cast<float>(bot->GetHealth());
}

bool IsLkDefileRunTight(PlayerbotAI* botAI, Position const& spot)
{
    LateState const* st = LateStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsLkDefileRun(botAI) || !st->defileActive)
        return false;

    uint32 const since = getMSTimeDiff(st->defileCastMs, getMSTime());
    uint32 const left = since < DEFILE_CAST_MS ? DEFILE_CAST_MS - since : 0;
    return RunMs(bot, bot->GetExactDist2d(spot)) > left;
}

bool IsLkFrostmourneUrgent(PlayerbotAI* botAI)
{
    LateState const* st = LateStateOf(botAI);
    LateBot const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && st->dodging &&
           (bs->walk == LateWalkKind::FrostmourneLead || bs->walk == LateWalkKind::FrostmourneFollow);
}
}
