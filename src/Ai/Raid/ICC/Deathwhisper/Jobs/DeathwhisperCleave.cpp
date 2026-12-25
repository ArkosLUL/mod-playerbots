/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperCleave.h"

#include <algorithm>
#include <cmath>

#include "DeathwhisperHazards.h"
#include "DeathwhisperState.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr float CLEAVE_RADIUS = 8.0f;
constexpr float CLEAVE_HALF_ARC = 52.0f * static_cast<float>(M_PI) / 180.0f;
constexpr float CLEAVE_CORE = 2.5f;
constexpr float CLEAVE_DANGER_MARGIN = 1.0f;
constexpr float CLEAVE_CLEAR_MARGIN = 2.0f;
constexpr float CLEAVE_MELEE_SLACK = 1.5f;
constexpr float CLEAVE_ANCHOR_DRIFT = 2.0f;
constexpr float CLEAVE_PARK = 0.75f;
constexpr float CLEAVE_UNPARK = 2.5f;
constexpr float CLEAVE_SWEEP = 10.0f;
constexpr float CLEAVE_SWEEP_STEP = 2.0f;
constexpr float CLEAVE_NEARBY = 6.0f;
constexpr float CLEAVE_SNAP = 0.75f;
constexpr float CLEAVE_RISE = 2.0f;
constexpr int CLEAVE_SPOKES = 24;
constexpr size_t CLEAVE_FLOOR_TRIES = 6;
constexpr uint32 CLEAVE_RETRY_MS = 500;
constexpr uint32 CLEAVE_FIRST_MS = 12000;
constexpr uint32 CLEAVE_AGAIN_MS = 7500;
static_assert(CLEAVE_PARK < CLEAVE_UNPARK, "a walk has to end inside its own trigger");
static_assert(CLEAVE_DANGER_MARGIN < CLEAVE_CLEAR_MARGIN, "a stand has to clear the margin that sends a bot to it");

struct CleaveZone
{
    Position from;
    float facing;
    float radius;
    bool due;
};

bool IsFanatic(Creature* add)
{
    uint32 const entry = add->GetEntry();
    return entry == NPC_LDW_CULT_FANATIC || entry == NPC_LDW_DEFORMED_FANATIC || entry == NPC_LDW_REANIMATED_FANATIC;
}

bool CleaveDue(Creature* fanatic, LdwState const& state, uint32 now)
{
    Spell const* queued = fanatic->GetCurrentSpell(CURRENT_MELEE_SPELL);
    if (queued && queued->GetSpellInfo()->Id == sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_SHADOW_CLEAVE, fanatic))
        return true;

    auto const last = state.cleaveMs.find(fanatic->GetGUID());
    if (last != state.cleaveMs.end())
        return getMSTimeDiff(last->second, now) >= CLEAVE_AGAIN_MS;

    auto const seen = state.addsSeen.find(fanatic->GetGUID());
    return seen == state.addsSeen.end() || getMSTimeDiff(seen->second, now) >= CLEAVE_FIRST_MS;
}

std::vector<CleaveZone> CleaveZones(Player* bot, LdwState const& state)
{
    std::vector<CleaveZone> zones;
    uint32 const now = getMSTime();
    float const radius = CLEAVE_RADIUS + bot->GetCombatReach();
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!add || !add->IsAlive() || !IsFanatic(add))
            continue;

        Unit* victim = add->GetVictim();
        if (victim && victim != bot)
            zones.push_back({add->GetPosition(), add->GetAngle(victim), radius, CleaveDue(add, state, now)});
    }

    return zones;
}

bool InZone(CleaveZone const& zone, float x, float y, float margin)
{
    float const dx = x - zone.from.GetPositionX();
    float const dy = y - zone.from.GetPositionY();
    float const distance = std::sqrt(dx * dx + dy * dy);
    if (distance > zone.radius + margin)
        return false;

    if (distance <= CLEAVE_CORE)
        return true;

    float off = Position::NormalizeOrientation(std::atan2(dy, dx) - zone.facing);
    if (off > static_cast<float>(M_PI))
        off = 2.0f * static_cast<float>(M_PI) - off;

    return off <= CLEAVE_HALF_ARC + std::asin(std::min(1.0f, margin / distance));
}

bool InAnyZone(std::vector<CleaveZone> const& zones, float x, float y, float margin)
{
    return std::any_of(zones.begin(), zones.end(),
                       [x, y, margin](CleaveZone const& zone) { return InZone(zone, x, y, margin); });
}

bool InDueZone(std::vector<CleaveZone> const& zones, Player* bot, float margin)
{
    return std::any_of(zones.begin(), zones.end(),
                       [bot, margin](CleaveZone const& zone)
                       { return zone.due && InZone(zone, bot->GetPositionX(), bot->GetPositionY(), margin); });
}

bool NearAnyZone(std::vector<CleaveZone> const& zones, Position const& pos)
{
    return std::any_of(zones.begin(), zones.end(), [&pos](CleaveZone const& zone)
                       { return pos.GetExactDist2d(zone.from) <= zone.radius + CLEAVE_NEARBY; });
}

bool InHazard(std::vector<LdwHazard> const& hazards, float x, float y)
{
    return std::any_of(hazards.begin(), hazards.end(),
                       [x, y](LdwHazard const& hazard) { return hazard.pos.GetExactDist2d(x, y) < hazard.clear; });
}

Position PickSpot(Player* bot, Unit* sight, std::vector<Position>& candidates)
{
    Position const from = bot->GetPosition();
    std::sort(candidates.begin(), candidates.end(), [&from](Position const& a, Position const& b)
              { return from.GetExactDist2d(a) < from.GetExactDist2d(b); });
    if (candidates.size() > CLEAVE_FLOOR_TRIES)
        candidates.resize(CLEAVE_FLOOR_TRIES);

    for (Position const& candidate : candidates)
    {
        if (sight && !sight->IsWithinLOS(candidate.GetPositionX(), candidate.GetPositionY(), candidate.GetPositionZ()))
            continue;

        Position const floor = EncounterHelpers::ValidateFloorPoint(bot, candidate);
        if (floor.GetExactDist2d(candidate) <= CLEAVE_SNAP &&
            std::fabs(floor.GetPositionZ() - candidate.GetPositionZ()) <= CLEAVE_RISE)
            return floor;
    }

    return Position();
}

Position MeleeSpot(Player* bot, Unit* target, std::vector<CleaveZone> const& zones,
                   std::vector<LdwHazard> const& hazards)
{
    float const reach = bot->GetMeleeRange(target) - CLEAVE_MELEE_SLACK;
    std::vector<Position> candidates;
    for (int spoke = 0; spoke < CLEAVE_SPOKES; ++spoke)
    {
        float const angle = 2.0f * static_cast<float>(M_PI) * spoke / CLEAVE_SPOKES;
        float const x = target->GetPositionX() + reach * std::cos(angle);
        float const y = target->GetPositionY() + reach * std::sin(angle);
        if (!InAnyZone(zones, x, y, CLEAVE_CLEAR_MARGIN) && !InHazard(hazards, x, y))
            candidates.emplace_back(x, y, target->GetPositionZ());
    }

    return PickSpot(bot, target, candidates);
}

Position RangedSpot(Player* bot, Unit* target, std::vector<CleaveZone> const& zones,
                    std::vector<LdwHazard> const& hazards)
{
    float const reach = target ? bot->GetExactDist2d(target) + 1.0f : 0.0f;
    std::vector<Position> candidates;
    for (float ring = CLEAVE_SWEEP_STEP; ring <= CLEAVE_SWEEP; ring += CLEAVE_SWEEP_STEP)
        for (int spoke = 0; spoke < CLEAVE_SPOKES; ++spoke)
        {
            float const angle = 2.0f * static_cast<float>(M_PI) * spoke / CLEAVE_SPOKES;
            float const x = bot->GetPositionX() + ring * std::cos(angle);
            float const y = bot->GetPositionY() + ring * std::sin(angle);
            if (InAnyZone(zones, x, y, CLEAVE_CLEAR_MARGIN) || InHazard(hazards, x, y))
                continue;

            if (!target || target->GetExactDist2d(x, y) <= reach)
                candidates.emplace_back(x, y, bot->GetPositionZ());
        }

    return PickSpot(bot, target, candidates);
}

bool KeepStand(LdwCleaveStand const& stand, Unit* target, bool melee, std::vector<CleaveZone> const& zones,
               std::vector<LdwHazard> const& hazards)
{
    ObjectGuid const targetGuid = target ? target->GetGUID() : ObjectGuid::Empty;
    float const x = stand.spot.GetPositionX();
    float const y = stand.spot.GetPositionY();
    if (targetGuid != stand.target || InAnyZone(zones, x, y, CLEAVE_DANGER_MARGIN) || InHazard(hazards, x, y))
        return false;

    if (melee)
        return target && target->GetExactDist2d(stand.anchor) <= CLEAVE_ANCHOR_DRIFT;

    return NearAnyZone(zones, stand.spot);
}

LdwCleaveStand const* HeldStand(PlayerbotAI* botAI)
{
    LdwState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const held = state->cleaveStands.find(botAI->GetBot()->GetGUID());
    return held == state->cleaveStands.end() ? nullptr : &held->second;
}
}

void LdwUpdateCleaveStand(PlayerbotAI* botAI, LdwState& state)
{
    Player* bot = botAI->GetBot();
    if (PlayerbotAI::IsTank(bot))
        return;

    ObjectGuid const guid = bot->GetGUID();
    if (!bot->IsAlive() || IsDominated(bot))
    {
        state.cleaveStands.erase(guid);
        return;
    }

    if (state.ccDuty.count(guid))
    {
        state.cleaveStands.erase(guid);
        RaidObs::NoteDerived(bot, "ldw.cleave", "duty");
        return;
    }

    bool const melee = PlayerbotAI::IsMelee(bot);
    Unit* target = PlayerbotAI::IsHeal(bot) ? nullptr : CurrentTarget(botAI);
    if (target && !target->IsAlive())
        target = nullptr;

    std::vector<CleaveZone> const zones = CleaveZones(bot, state);
    std::vector<LdwHazard> const hazards = LdwHazardsFor(botAI);
    bool const inCone = InDueZone(zones, bot, CLEAVE_DANGER_MARGIN);

    auto const held = state.cleaveStands.find(guid);
    if (held != state.cleaveStands.end())
    {
        LdwCleaveStand& stand = held->second;
        if (KeepStand(stand, target, melee, zones, hazards))
        {
            float const distance = bot->GetExactDist2d(stand.spot);
            stand.parked = stand.parked ? distance <= CLEAVE_UNPARK : distance <= CLEAVE_PARK;
            stand.reached = stand.reached || stand.parked;
            if (stand.parked || inCone || (!stand.reached && InDueZone(zones, bot, CLEAVE_CLEAR_MARGIN)))
            {
                RaidObs::NoteDerived(bot, "ldw.cleave", stand.parked ? "parked" : "walk");
                return;
            }
        }

        state.cleaveStands.erase(held);
    }

    if (!inCone)
    {
        RaidObs::NoteDerived(bot, "ldw.cleave", "clear");
        return;
    }

    uint32 const now = getMSTime();
    auto const tried = state.cleaveSearchMs.find(guid);
    if (tried != state.cleaveSearchMs.end() && getMSTimeDiff(tried->second, now) < CLEAVE_RETRY_MS)
        return;

    Position spot;
    if (!melee)
        spot = RangedSpot(bot, target, zones, hazards);
    else if (target)
        spot = MeleeSpot(bot, target, zones, hazards);

    if (LdwIsEmpty(spot))
    {
        state.cleaveSearchMs[guid] = now;
        RaidObs::NoteDerived(bot, "ldw.cleave", "blocked");
        return;
    }

    state.cleaveSearchMs.erase(guid);
    LdwCleaveStand& stand = state.cleaveStands[guid];
    stand.spot = spot;
    stand.anchor = target ? target->GetPosition() : spot;
    stand.target = target ? target->GetGUID() : ObjectGuid::Empty;
    stand.parked = bot->GetExactDist2d(spot) <= CLEAVE_PARK;
    stand.reached = stand.parked;
    RaidObs::NoteDerived(bot, "ldw.cleave", stand.parked ? "parked" : "walk");
}

bool LdwCleaveWalk(PlayerbotAI* botAI, Position& spot)
{
    LdwCleaveStand const* stand = HeldStand(botAI);
    if (!stand || stand->parked)
        return false;

    spot = stand->spot;
    return true;
}

bool LdwHoldsCleaveStand(PlayerbotAI* botAI) { return HeldStand(botAI) != nullptr; }

std::function<bool(float, float)> LdwClearOfCleaves(Player* bot, LdwState const& state)
{
    return [zones = CleaveZones(bot, state)](float x, float y)
    { return !InAnyZone(zones, x, y, CLEAVE_CLEAR_MARGIN); };
}
}
