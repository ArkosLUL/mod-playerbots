/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JaraxxusWalks.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <initializer_list>

#include "EncounterHelpers.h"
#include "JaraxxusState.h"
#include "LastMovementValue.h"
#include "PlayerbotAIConfig.h"
#include "SpellAuraEffects.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"

namespace ToCJaraxxus
{
namespace
{
using EncounterHelpers::HazardCircle;
using EncounterHelpers::HazardSweepCache;
using Circles = std::vector<HazardCircle>;
using SpotTest = std::function<bool(float, float)>;

constexpr uint32 SPELL_NETHER_PORTAL_SPAWN = 66263;

constexpr float SWEEP_RING_STEP = 2.0f;
constexpr float SWEEP_ANGLE_STEP = RAID_PI / 8.0f;

constexpr float FLAME_TRIGGER = 4.0f;
constexpr float FLAME_CLEAR = 6.0f;
constexpr float FLAME_SEARCH = 15.0f;
constexpr float FLAME_STAND_REACH = 10.0f;
constexpr uint32 FLAME_WINDOW_GAP_MS = 2000;
constexpr float DODGE_REACH_MARGIN = 0.5f;

constexpr float CARRIER_MIN_LEG = 6.0f;
constexpr float JARAXXUS_FLAME_CARRIER_RAID_CLEAR = 8.0f;
constexpr float CARRIER_RAID_SCAN = 40.0f;
constexpr float JARAXXUS_FLAME_CARRIER_BOSS_CLEAR = 15.0f;
constexpr float CARRIER_HEALER_REACH = 30.0f;

constexpr float PORTAL_TRIGGER = 12.0f;
constexpr float PORTAL_CLEAR = 14.0f;
constexpr float PORTAL_EXIT_SLACK = 0.5f;
constexpr int32 PORTAL_SPAWN_LEAD_MS = 1000;

constexpr uint32 LEG_MS = 3000;
constexpr uint32 LEG_STALL_MS = 500;
constexpr float LEG_ARRIVE = 1.5f;
constexpr float SAME_DESTINATION = 1.0f;

struct Sweep
{
    bool wanted;
    char const* branch;
    Circles const& circles;
    SpotTest accept;
};

bool FlameWithin(Player* bot, Position const& at, float yards)
{
    return std::ranges::any_of(ScanOf(bot).flames,
                               [&](Position const& flame) { return at.GetExactDist2d(flame) < yards; });
}

Circles FlameCircles(Player* bot)
{
    Circles circles;
    for (Position const& flame : ScanOf(bot).flames)
        if (bot->GetExactDist2d(flame) <= FLAME_SEARCH + FLAME_CLEAR)
            circles.emplace_back(flame, FLAME_CLEAR);

    return circles;
}

bool WalkCrosses(Player* bot, Position const& to, Circles const& circles)
{
    return std::ranges::any_of(
        circles,
        [&](HazardCircle const& circle)
        {
            float const outside = std::max(bot->GetExactDist2d(circle.first) - 0.1f, 0.0f);
            return EncounterHelpers::SegmentCrossesCircle(*bot, to, {circle.first, std::min(circle.second, outside)});
        });
}

std::optional<Position> ClearSpot(Player* bot, Circles const& circles, float radius, Position const* preferNear,
                                  SpotTest const& accept = {}, HazardSweepCache* cache = nullptr)
{
    Position const spot = EncounterHelpers::FindNearestPositionClearOfHazards(
        bot, circles, radius, SWEEP_RING_STEP, SWEEP_ANGLE_STEP, preferNear, accept, cache);
    return spot != Position() ? std::optional(spot) : std::nullopt;
}

std::optional<Position> FirstClear(Player* bot, Position const* preferNear, std::initializer_list<Sweep> sweeps)
{
    HazardSweepCache cache;
    for (Sweep const& sweep : sweeps)
    {
        if (!sweep.wanted)
            continue;

        if (auto const spot = ClearSpot(bot, sweep.circles, FLAME_SEARCH, preferNear, sweep.accept, &cache))
        {
            NoteDerived(bot, "jaraxxus.flame", sweep.branch);
            return spot;
        }
    }

    NoteDerived(bot, "jaraxxus.flame", "none");
    return std::nullopt;
}

std::optional<Position> CarrierSpot(Player* bot, float heading)
{
    Circles flames = FlameCircles(bot);
    flames.emplace_back(*bot, FLAME_CLEAR);

    Circles portals;
    for (Creature* portal : UnitsOf(bot, PORTAL))
        if (Selectable(portal))
            portals.emplace_back(*portal, PORTAL_CLEAR);

    Circles offPortals = flames;
    offPortals.insert(offPortals.end(), portals.begin(), portals.end());

    Unit* boss = JaraxxusOf(bot);
    bool const holds = boss && boss->GetVictim() == bot;
    Circles offRaid = offPortals;
    if (boss)
        offRaid.emplace_back(*boss, JARAXXUS_FLAME_CARRIER_BOSS_CLEAR);

    std::vector<Position> healers;
    for (Player* member : ToCFighters(bot))
    {
        if (member == bot)
            continue;

        if (bot->GetExactDist2d(member) <= CARRIER_RAID_SCAN)
            offRaid.emplace_back(*member, JARAXXUS_FLAME_CARRIER_RAID_CLEAR);

        if (PlayerbotAI::IsHeal(member))
            healers.push_back(member->GetPosition());
    }

    auto const legLongEnough = [&](float x, float y) { return bot->GetExactDist2d(x, y) >= CARRIER_MIN_LEG; };
    auto const offPortal = [&](float x, float y)
    { return legLongEnough(x, y) && !WalkCrosses(bot, Position(x, y), portals); };
    auto const healable = [&](float x, float y)
    {
        return offPortal(x, y) &&
               (healers.empty() || std::ranges::any_of(healers, [&](Position const& healer)
                                                       { return healer.GetExactDist2d(x, y) <= CARRIER_HEALER_REACH; }));
    };

    Point const ahead = Ahead(At(bot), heading, 2.0f * CARRIER_MIN_LEG);
    Position const preferNear(ahead.x, ahead.y, bot->GetPositionZ());
    return FirstClear(bot, &preferNear,
                      {{!holds, "carrier", offRaid, healable},
                       {true, holds ? "tank" : "relaxed", offPortals, healable},
                       {!healers.empty(), holds ? "tank" : "far", offPortals, offPortal},
                       {!portals.empty(), holds ? "tank" : "portal", flames, legLongEnough}});
}

std::optional<Position> DodgeSpot(Player* bot)
{
    Circles const flames = FlameCircles(bot);
    Circles hazards = flames;
    Creature* held = PortalToClear(bot);
    if (held)
        hazards.emplace_back(*held, PORTAL_CLEAR);

    Unit* target = CurrentTargetOf(bot);
    if (target && (!target->IsAlive() || target == held))
        target = nullptr;

    bool const ranged = PlayerbotAI::IsRanged(bot);
    Unit* const preferNear = ranged ? nullptr : target ? target : JaraxxusOf(bot);
    float const range = ranged ? AiOf(bot)->GetRange("spell") : sPlayerbotAIConfig.MeleeDistance;

    auto const walkable = [&](float x, float y) { return !WalkCrosses(bot, Position(x, y), hazards); };
    auto const inReach = [&](float x, float y)
    {
        return target->GetExactDist2d(x, y) <=
                   range + bot->GetCombatReach() + target->GetCombatReach() - DODGE_REACH_MARGIN &&
               walkable(x, y);
    };

    char const* const loose = target ? "loose" : "dodge";
    return FirstClear(bot, preferNear,
                      {{target != nullptr, "dodge", hazards, inReach},
                       {true, loose, hazards, walkable},
                       {true, loose, flames, {}}});
}

bool StillWalking(RaidWalkAction& walk, Player* bot, std::optional<WalkLeg>& leg, bool clear)
{
    uint32 const age = getMSTimeDiff(leg->issuedMs, getMSTime());
    bool const arrived = bot->GetExactDist2d(leg->spot) <= LEG_ARRIVE;
    bool const stalled = !arrived && !bot->isMoving() && age > LEG_STALL_MS;
    if (!arrived && !stalled && age < LEG_MS && clear)
        return true;

    leg.reset();
    if (stalled)
        walk.Booked().clear();

    return false;
}

MoveOutcome WalkLegTo(RaidWalkAction& walk, Player* bot, std::optional<WalkLeg>& leg, Position const& spot,
                      MovementPriority priority)
{
    MoveOutcome const outcome = walk.TryMoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(),
                                               spot.GetPositionZ(), false, false, false, false, priority);
    if (outcome == MoveOutcome::Issued || outcome == MoveOutcome::Duplicate)
        leg = WalkLeg{spot, getMSTime()};

    return outcome;
}

void StopPinningCast(Player* bot)
{
    if (bot->IsMovementPreventedByCasting())
        bot->InterruptNonMeleeSpells(true);
}

bool SpawnsMistress(Player* bot, Creature* portal)
{
    AuraEffect const* spawn =
        portal->GetAuraEffect(sSpellMgr->GetSpellIdForDifficulty(SPELL_NETHER_PORTAL_SPAWN, portal), EFFECT_0);
    if (spawn && spawn->GetPeriodicTimer() <= PORTAL_SPAWN_LEAD_MS)
        return true;

    return std::ranges::any_of(UnitsOf(bot, MISTRESS),
                               [portal](Creature* mistress)
                               {
                                   TempSummon const* summon = mistress->ToTempSummon();
                                   return summon && summon->GetSummonerGUID() == portal->GetGUID() &&
                                          !mistress->GetVictim();
                               });
}
}

FlameRole FlameRoleOf(Player* bot)
{
    if (!ScanOf(bot).valid || !bot->IsAlive())
        return FlameRole::None;

    if (IsFlameCarrier(bot))
        return FlameRole::Carrier;

    return FlameWithin(bot, *bot, FLAME_TRIGGER) ? FlameRole::Dodge : FlameRole::None;
}

bool AvoidFlame(RaidWalkAction& walk, Player* bot)
{
    uint32 const now = getMSTime();
    JaraxxusMine& mine = MineOf(bot);
    FlameRole const role = FlameRoleOf(bot);
    if (role == FlameRole::None || !mine.flameTickMs || getMSTimeDiff(mine.flameTickMs, now) > FLAME_WINDOW_GAP_MS)
    {
        mine.flameLeg.reset();
        mine.flameHeading.reset();
    }
    mine.flameTickMs = now;
    if (role == FlameRole::None)
        return false;

    StopPinningCast(bot);

    bool const carrier = role == FlameRole::Carrier;
    if (!carrier)
        mine.flameHeading.reset();
    else if (!mine.flameHeading)
    {
        mine.flameLeg.reset();
        Position const& from = JaraxxusOf(bot) ? *JaraxxusOf(bot) : ARENA_CENTER;
        mine.flameHeading = from.GetAngle(bot);
    }

    if (mine.flameLeg)
    {
        Position const spot = mine.flameLeg->spot;
        if (StillWalking(walk, bot, mine.flameLeg, !FlameWithin(bot, spot, FLAME_CLEAR)))
            return true;

        if (carrier)
            mine.flameHeading = mine.flameLegStart.GetAngle(&spot);
        else if (bot->GetExactDist2d(spot) <= LEG_ARRIVE)
            return false;
    }

    std::optional<Position> const spot = carrier ? CarrierSpot(bot, *mine.flameHeading) : DodgeSpot(bot);
    if (!spot)
        return false;

    LastMovement& last = walk.Booked();
    bool const replacing = last.priority == MovementPriority::MOVEMENT_FORCED &&
                           last.lastMoveShort.GetExactDist2d(mine.flameLegIssued) < SAME_DESTINATION;
    if (replacing)
        last.priority = MovementPriority::MOVEMENT_COMBAT;

    MoveOutcome const outcome = WalkLegTo(walk, bot, mine.flameLeg, *spot, MovementPriority::MOVEMENT_FORCED);
    if (outcome == MoveOutcome::Issued)
    {
        mine.flameLegStart = bot->GetPosition();
        mine.flameLegIssued = *spot;
    }
    else if (replacing)
        last.priority = MovementPriority::MOVEMENT_FORCED;

    return mine.flameLeg.has_value();
}

bool FlameNear(Player* bot) { return FlameWithin(bot, *bot, FLAME_STAND_REACH); }

bool WalkCrossesFlame(Player* bot, Position const& to) { return WalkCrosses(bot, to, FlameCircles(bot)); }

std::optional<Position> StepRoundFlames(Player* bot, float yards)
{
    Circles const flames = FlameCircles(bot);
    return ClearSpot(bot, flames, yards, &ARENA_CENTER,
                     [&](float x, float y) { return !WalkCrosses(bot, Position(x, y), flames); });
}

Creature* PortalToClear(Player* bot)
{
    return Once(ViewOf(bot).heldPortal,
                [bot]() -> Creature*
                {
                    if (!ScanOf(bot).valid || !bot->IsAlive() || !IsToCDpsBot(bot) || PlayerbotAI::IsRanged(bot))
                        return nullptr;

                    auto const spawnsBeside = [bot](Creature* portal)
                    {
                        return Selectable(portal) &&
                               (CurrentTargetOf(bot) == portal ||
                                (!Finishing(bot) && bot->GetExactDist2d(portal) < PORTAL_TRIGGER)) &&
                               SpawnsMistress(bot, portal);
                    };
                    std::vector<Creature*> const& portals = UnitsOf(bot, PORTAL);
                    auto const held = std::ranges::find_if(portals, spawnsBeside);
                    NoteDerived(bot, "jaraxxus.portal", held != portals.end() ? "hold" : "none");
                    return held != portals.end() ? *held : nullptr;
                });
}

Creature* PortalTooNear(Player* bot)
{
    Creature* portal = PortalToClear(bot);
    return portal && bot->GetExactDist2d(portal) < PORTAL_TRIGGER ? portal : nullptr;
}

bool LeavePortal(RaidWalkAction& walk, Player* bot)
{
    std::optional<WalkLeg>& leg = MineOf(bot).portalLeg;
    Creature* portal = PortalTooNear(bot);
    if (!portal)
    {
        leg.reset();
        return false;
    }

    if (leg && StillWalking(walk, bot, leg,
                            leg->spot.GetExactDist2d(portal) >= PORTAL_CLEAR - PORTAL_EXIT_SLACK &&
                                !FlameWithin(bot, leg->spot, FLAME_CLEAR)))
        return true;

    Circles hazards = FlameCircles(bot);
    hazards.emplace_back(*portal, PORTAL_CLEAR);
    Unit* const boss = JaraxxusOf(bot);
    std::optional<Position> const spot =
        ClearSpot(bot, hazards, PORTAL_CLEAR + FLAME_SEARCH, boss ? boss : bot);
    if (!spot)
        return false;

    StopPinningCast(bot);

    LastMovement& last = walk.Booked();
    if (last.msTime && last.priority <= MovementPriority::MOVEMENT_COMBAT &&
        last.lastMoveShort.GetExactDist2d(*spot) >= SAME_DESTINATION)
        last.clear();

    WalkLegTo(walk, bot, leg, *spot, MovementPriority::MOVEMENT_COMBAT);
    return leg.has_value();
}
}
