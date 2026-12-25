/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaHazards.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Map.h"
#include "ObjectDefines.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ValithriaKite.h"
#include "ValithriaSides.h"

using namespace EncounterHelpers;

namespace IccValithria
{
namespace
{
constexpr int32 BURST_HEALTH_PCT = 15;
constexpr float BURST_STAY_PCT = 60.0f;
constexpr float BURST_PILLAR_PCT = 50.0f;
constexpr float PILLAR_STEP_ASIDE = 5.5f;
constexpr float PILLAR_STEP_WEST = 31.0f;
constexpr float PILLAR_STEP_EAST = 29.8f;
constexpr float DODGE_SWEEP = 20.0f;

constexpr float Degrees(float degrees) { return degrees * static_cast<float>(M_PI) / 180.0f; }

constexpr float SPRAY_RADIUS = 8.0f;
constexpr float SPRAY_ARC = Degrees(104.0f);
constexpr float SPRAY_WIDEN_DANGER = Degrees(16.0f);
constexpr float SPRAY_WIDEN_CLEAR = Degrees(36.0f);
constexpr float SPRAY_CORE_CLEAR_PAD = 1.25f;
constexpr uint32 SPRAY_QUIET_MS = 8500;
constexpr float FRONT_ARC = Degrees(200.0f);
constexpr float REACH_SLACK = 0.25f;
constexpr float SPRAY_RINGS[] = {2.0f, 4.0f, 6.0f, 8.0f, 10.0f, 12.0f};
constexpr int SPRAY_BEARINGS = 16;
constexpr int SPRAY_PROBES = 4;
constexpr float HEALER_HER_RANGE = 34.0f;
constexpr char const* SPRAY = "spray";
static_assert(SPRAY_WIDEN_DANGER < SPRAY_WIDEN_CLEAR && DANGER_PAD < CLEAR_PAD && DANGER_PAD < SPRAY_CORE_CLEAR_PAD,
              "a dodge has to end outside its own trigger");

float SprayArc(Creature* abomination)
{
    SpellCone const* cone =
        sSpellMgr->GetSpellCone(sSpellMgr->GetSpellIdForDifficulty(SPELL_VD_GUT_SPRAY, abomination));
    return cone ? Degrees(static_cast<float>(cone->cone_degrees)) : SPRAY_ARC;
}

bool CastsBurst(Creature* zombie)
{
    return zombie->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_ACID_BURST, zombie));
}

bool BurstEndangers(VdState const& st, Player* bot, Creature* zombie)
{
    if (!BurstThreat(zombie))
        return false;

    bool const covered = st.burstCovered.count(zombie->GetGUID()) != 0;
    return st.atPillar.count(bot->GetGUID()) ? !covered && bot->GetHealthPct() < BURST_PILLAR_PCT
                                             : !covered || bot->GetHealthPct() < BURST_STAY_PCT;
}

std::vector<HazardCircle> Hazards(VdState const& st, Player* bot, bool voids)
{
    std::vector<HazardCircle> hazards;
    uint32 const now = getMSTime();
    for (auto const& [guid, column] : st.columns)
        if (ColumnLive(column, now))
            hazards.emplace_back(column.pos, COLUMN_RADIUS + CLEAR_PAD);

    for (Creature* zombie : Resolve(bot, st.zombies))
        if (BurstEndangers(st, bot, zombie))
            hazards.emplace_back(zombie->GetPosition(), BURST_RADIUS + CLEAR_PAD);

    if (voids)
        for (Position const& manaVoid : st.voids)
            hazards.emplace_back(manaVoid, VOID_RADIUS + CLEAR_PAD);

    return hazards;
}

bool ClearSpot(Player* bot, Creature* valithria, std::vector<HazardCircle> const& hazards, Position& spot)
{
    Position const from = bot->GetPosition();
    std::vector<HazardCircle> columns;
    for (HazardCircle const& hazard : hazards)
        if (hazard.second <= COLUMN_RADIUS + CLEAR_PAD)
            columns.push_back(hazard);

    auto const onFloor = [valithria](float x, float y)
    { return valithria->GetExactDist2d(x, y) <= VD_FLOOR_RADIUS; };
    auto const onFloorNoCrossing = [&](float x, float y)
    {
        if (!onFloor(x, y))
            return false;

        Position const to(x, y, from.GetPositionZ());
        for (HazardCircle const& column : columns)
            if (SegmentCrossesCircle(from, to, column))
                return false;

        return true;
    };

    Position found = FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP, 2.0f,
                                                       static_cast<float>(M_PI) / 8.0f, &from, onFloorNoCrossing);
    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
        found = FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  &from, onFloor);

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
        return false;

    spot = found;
    return true;
}

bool PillarStep(VdState const& st, Player* bot, Creature* valithria, std::vector<HazardCircle> const& hazards,
                Position& spot)
{
    int8 const side = SideOf(st, bot->GetGUID());
    if (!side || !st.atPillar.count(bot->GetGUID()))
        return false;

    float const y = valithria->GetPositionY() + (side == VD_WEST ? PILLAR_STEP_WEST : -PILLAR_STEP_EAST);
    bool found = false;
    for (Position const& at : {PillarStand(valithria, side),
                               Position(valithria->GetPositionX() + PILLAR_STEP_ASIDE, y, valithria->GetPositionZ()),
                               Position(valithria->GetPositionX() - PILLAR_STEP_ASIDE, y, valithria->GetPositionZ())})
    {
        if (std::any_of(hazards.begin(), hazards.end(), [&at](HazardCircle const& hazard)
                        { return hazard.first.GetExactDist2d(at) < hazard.second; }) ||
            (found && bot->GetExactDist2d(at) >= bot->GetExactDist2d(spot)))
            continue;

        spot = at;
        found = true;
    }

    return found;
}

bool PushSpot(VdState const& st, Player* bot, Creature* valithria, bool voids, Position& spot)
{
    std::vector<HazardCircle> const hazards = Hazards(st, bot, voids);
    return PillarStep(st, bot, valithria, hazards, spot) || ClearSpot(bot, valithria, hazards, spot);
}

bool InArc(Position const& from, float facing, float arc, Position const& at)
{
    float const off = Position::NormalizeOrientation(from.GetAbsoluteAngle(at) - facing);
    return off < arc / 2.0f || off > 2.0f * static_cast<float>(M_PI) - arc / 2.0f;
}

bool InSpray(Creature* abomination, Player* bot, Position const& at, float corePad, float reachPad, float widen)
{
    float const distance = abomination->GetExactDist2d(at);
    if (distance < MIN_MELEE_REACH + corePad)
        return true;

    if (distance >= abomination->GetCombatReach() + bot->GetCombatReach() + SPRAY_RADIUS + reachPad)
        return false;

    float const arc = SprayArc(abomination) + widen;
    Position const from = abomination->GetPosition();
    Unit* victim = abomination->GetVictim();
    return InArc(from, abomination->GetOrientation(), arc, at) ||
           (victim && InArc(from, from.GetAbsoluteAngle(victim), arc, at));
}

bool SprayDue(VdState const& st, Creature* abomination, uint32 now)
{
    auto const watch = st.watch.find(abomination->GetGUID());
    return watch == st.watch.end() || getMSTimeDiff(watch->second.sprayMs, now) >= SPRAY_QUIET_MS;
}

bool Sprayed(VdState const& st, Player* bot)
{
    if (IsTankPlayer(bot) || st.claimSpot.count(bot->GetGUID()))
        return false;

    uint32 const now = getMSTime();
    for (Creature* abomination : Resolve(bot, st.abominations))
    {
        Unit* victim = abomination->GetVictim();
        if (victim && victim != bot && SprayDue(st, abomination, now) &&
            InSpray(abomination, bot, bot->GetPosition(), DANGER_PAD, DANGER_PAD, SPRAY_WIDEN_DANGER))
            return true;
    }

    return false;
}

Unit* TargetInReach(PlayerbotAI* botAI, Player* bot)
{
    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    if (!target)
        return nullptr;

    bool const inReach = PlayerbotAI::IsRanged(bot) ? bot->IsWithinCombatRange(target, botAI->GetRange("spell"))
                                                    : bot->IsWithinMeleeRange(target);
    return inReach ? target : nullptr;
}

float ReachOf(PlayerbotAI* botAI, Player* bot, Unit* target, bool melee)
{
    float const range = melee ? sPlayerbotAIConfig.MeleeDistance : botAI->GetRange("spell");
    return bot->GetCombatReach() + target->GetCombatReach() + range - REACH_SLACK;
}

bool SpraySpot(VdState const& st, Player* bot, Creature* valithria, Position& spot)
{
    PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
    if (!botAI)
        return false;

    bool const healer = IsHealer(bot);
    Unit* target = healer ? nullptr : TargetInReach(botAI, bot);
    bool const melee = target && !PlayerbotAI::IsRanged(bot);
    bool const keepBehind = melee && target->GetVictim() != bot;
    float const reach = target ? ReachOf(botAI, bot, target, melee) : 0.0f;
    float const herLimit = std::max(HEALER_HER_RANGE, valithria->GetExactDist2d(bot));
    std::vector<HazardCircle> const hazards = Hazards(st, bot, bot->getPowerType() == POWER_MANA);
    std::vector<Creature*> const abominations = Resolve(bot, st.abominations);

    auto const clear = [&](Position const& at)
    {
        for (HazardCircle const& hazard : hazards)
            if (hazard.first.GetExactDist2d(at) < hazard.second)
                return false;

        for (Creature* abomination : abominations)
        {
            Unit* victim = abomination->GetVictim();
            if (victim && victim != bot &&
                InSpray(abomination, bot, at, SPRAY_CORE_CLEAR_PAD, CLEAR_PAD, SPRAY_WIDEN_CLEAR))
                return false;
        }

        if (healer)
            return valithria->GetExactDist2d(at) <= herLimit;

        if (target && target->GetExactDist2d(at) > reach)
            return false;

        return !keepBehind || !target->HasInArc(FRONT_ARC, &at);
    };

    Position const from = bot->GetPosition();
    std::vector<Position> candidates;
    auto const ring = [&](Position const& centre, float radius)
    {
        for (int k = 0; k < SPRAY_BEARINGS; ++k)
        {
            float const angle = static_cast<float>(k) * 2.0f * static_cast<float>(M_PI) / SPRAY_BEARINGS;
            Position const at(centre.GetPositionX() + radius * std::cos(angle),
                              centre.GetPositionY() + radius * std::sin(angle), centre.GetPositionZ());
            if (clear(at))
                candidates.push_back(at);
        }
    };

    if (melee)
    {
        ring(target->GetPosition(), reach);
        ring(target->GetPosition(), reach - 1.0f);
    }
    else
        for (float radius : SPRAY_RINGS)
            ring(from, radius);

    std::sort(candidates.begin(), candidates.end(), [&from](Position const& a, Position const& b)
              { return from.GetExactDist2d(a) < from.GetExactDist2d(b); });

    int probes = 0;
    for (Position const& candidate : candidates)
    {
        if (++probes > SPRAY_PROBES)
            break;

        float x = candidate.GetPositionX();
        float y = candidate.GetPositionY();
        float z = candidate.GetPositionZ();
        if (!bot->GetMap()->CheckCollisionAndGetValidCoords(bot, from.GetPositionX(), from.GetPositionY(),
                                                            from.GetPositionZ(), x, y, z))
            continue;

        Position const landed(x, y, z);
        if (!clear(landed))
            continue;

        spot = landed;
        return true;
    }

    return false;
}
}

bool ColumnLive(Column const& column, uint32 now) { return getMSTimeDiff(column.seenMs, now) < COLUMN_LIVE_MS; }

bool ZombieDying(Creature* zombie)
{
    return !zombie->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) &&
           (zombie->HealthBelowPct(BURST_HEALTH_PCT) || CastsBurst(zombie));
}

bool BurstThreat(Creature* zombie)
{
    return ZombieDying(zombie) && (zombie->GetHealth() > 1 || CastsBurst(zombie));
}

char const* Danger(VdState const& st, Player* bot)
{
    if (Dreaming(bot) || Kiting(st, bot))
        return nullptr;

    uint32 const now = getMSTime();
    for (auto const& [guid, column] : st.columns)
        if (ColumnLive(column, now) && bot->GetExactDist2d(column.pos) < COLUMN_RADIUS + DANGER_PAD)
            return "column";

    for (Creature* zombie : Resolve(bot, st.zombies))
        if (zombie->GetVictim() != bot && BurstEndangers(st, bot, zombie) &&
            bot->GetExactDist2d(zombie) < BURST_RADIUS + DANGER_PAD)
            return "burst";

    if (Sprayed(st, bot))
        return SPRAY;

    return nullptr;
}

bool SpotInHazard(VdState const& st, Player* bot, Position const& spot)
{
    for (HazardCircle const& hazard : Hazards(st, bot, bot->getPowerType() == POWER_MANA))
        if (hazard.first.GetExactDist2d(spot) < hazard.second)
            return true;

    if (IsTankPlayer(bot))
        return false;

    for (Creature* abomination : Resolve(bot, st.abominations))
    {
        Unit* victim = abomination->GetVictim();
        if (victim && victim != bot &&
            InSpray(abomination, bot, spot, SPRAY_CORE_CLEAR_PAD, CLEAR_PAD, SPRAY_WIDEN_CLEAR))
            return true;
    }

    return false;
}

bool InVoid(VdState const& st, Player* bot)
{
    if (bot->getPowerType() != POWER_MANA || Dreaming(bot) || Kiting(st, bot))
        return false;

    for (Position const& manaVoid : st.voids)
        if (bot->GetExactDist2d(manaVoid) < VOID_RADIUS + DANGER_PAD)
            return true;

    return false;
}

bool IsVdInDanger(PlayerbotAI* botAI)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return false;

    char const* danger = Danger(*st, bot);
    if (!danger)
        NoteDerived(bot, "vd.dodge", "none");

    return danger != nullptr;
}

bool FindVdDodgeSpot(PlayerbotAI* botAI, Position& spot)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Player* bot = botAI->GetBot();
    char const* danger = st ? Danger(*st, bot) : nullptr;
    if (!danger)
        return false;

    bool const found = danger == SPRAY
                           ? SpraySpot(*st, bot, valithria, spot)
                           : PushSpot(*st, bot, valithria, bot->getPowerType() == POWER_MANA, spot);
    if (!found)
    {
        NoteDerived(bot, "vd.dodge", "blocked");
        return false;
    }

    NoteDerived(bot, "vd.dodge", danger);
    return true;
}

bool GetVdVoidStep(PlayerbotAI* botAI, Position& spot)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Player* bot = botAI->GetBot();
    if (!st || bot->getPowerType() != POWER_MANA)
        return false;

    if (!InVoid(*st, bot) || Danger(*st, bot))
    {
        NoteDerived(bot, "vd.void", "none");
        return false;
    }

    if (!PushSpot(*st, bot, valithria, true, spot))
    {
        NoteDerived(bot, "vd.void", "blocked");
        return false;
    }

    NoteDerived(bot, "vd.void", "step");
    return true;
}
}
