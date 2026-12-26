/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakStands.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <iterator>
#include <string>
#include <unordered_map>
#include <vector>

#include "AnubarakBurrowers.h"
#include "AnubarakDodge.h"
#include "AnubarakHands.h"
#include "AnubarakHealing.h"
#include "AnubarakSideTanks.h"
#include "AnubarakSpheres.h"
#include "AnubarakTanks.h"
#include "AnubarakTargets.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Timer.h"
#include "ToCData.h"

using namespace EncounterHelpers;
using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
namespace
{
constexpr float SET_BEHIND_ANGLE = static_cast<float>(M_PI) * 3.0f / 5.0f;
constexpr float ANUBARAK_DETOUR_MARGIN = 0.5f;
constexpr float ANUBARAK_PATH_CLIP_SLACK = 0.1f;

constexpr float ANUBARAK_SCARAB_KITE_REACH = 15.0f;
constexpr float ANUBARAK_SCARAB_KITE_STEP = 10.0f;
constexpr float ANUBARAK_SCARAB_MELEE_REACH = 7.7f;
constexpr float ANUBARAK_SCARAB_KITE_SLACK = 0.5f;
constexpr float ANUBARAK_SCARAB_KITE_BURROWER_CLEARANCE = 8.0f;
constexpr float ANUBARAK_GATHER_SCARAB_STEP_MARGIN = 1.5f;
constexpr int ANUBARAK_SCARAB_KITE_HEADINGS = 16;
constexpr uint32 SPELL_SCARAB_DETERMINATION = 66092;

constexpr uint32 ANUBARAK_HEALER_SLOT_TRIES = 12;
constexpr float ANUBARAK_HEALER_SPLIT_GAP = 40.0f;
constexpr float ANUBARAK_HEALER_SIDE_OFFSET = 17.5f;
constexpr float ANUBARAK_HEALER_MAIN_TANK_REACH = 36.0f;

constexpr float ANUBARAK_GATHER_TANK_EDGE = 6.0f;

constexpr float ANUBARAK_BURROW_EXITS[][2] = {{740.2f, 193.4f}, {694.5f, 185.4f}, {732.0f, 83.4f}, {694.9f, 102.5f}};
constexpr float ANUBARAK_BEHIND_FROM_PCT = 35.0f;
constexpr float ANUBARAK_BEHIND_TANK_LOW_PCT = 50.0f;
constexpr float ANUBARAK_BEHIND_DEPTHS[] = {10.0f, 12.0f, 14.0f, 16.0f, 18.0f, 20.0f,
                                            22.0f, 24.0f, 26.0f, 28.0f, 30.0f, 32.0f};
constexpr float ANUBARAK_BEHIND_SIDEWAYS[] = {0.0f, 3.0f, -3.0f, 6.0f, -6.0f, 9.0f, -9.0f, 12.0f, -12.0f};
constexpr float ANUBARAK_BEHIND_HEALER_BOSS_REACH = 32.0f;
constexpr float ANUBARAK_BEHIND_RANGED_BOSS_REACH = 28.0f;
constexpr float ANUBARAK_BEHIND_KEEP_SLACK = 3.0f;
constexpr uint32 ANUBARAK_BEHIND_RETRY_MS = 1000;

struct GatherScarab
{
    Creature* scarab = nullptr;
    bool walk = false;
    Position to;
};

struct BehindSlot
{
    Position pos;
    uint8 crossings = 0;
    float depth = 0.0f;
    bool healerFits = false;
    int8 floor = -1;
    Position valid;
};

struct BehindRefs
{
    Position boss;
    std::vector<Position> tanks;
};

bool PathClips(Position const& a, Position const& target, Position const& patch)
{
    float const limit = std::min({ANUBARAK_PERMAFROST_SLOW_REACH + 1.0f, Dist2d(target, patch), Dist2d(a, patch)});
    return SegmentDistance2d(a, target, patch) < limit - ANUBARAK_PATH_CLIP_SLACK;
}

Position DetourWaypoint(Player* kiter, Position const& patch, Position const& stand)
{
    Position const from = kiter->GetPosition();
    Vec2 const u = Toward(patch, stand);
    Vec2 const perp = {-u.y, u.x};
    Vec2 const toKiter = Delta(patch, from);
    float const kiterSide = toKiter.x * perp.x + toKiter.y * perp.y >= 0.0f ? 1.0f : -1.0f;
    float const half = ANUBARAK_PERMAFROST_SLOW_REACH + 1.0f + ANUBARAK_DETOUR_MARGIN;
    for (float side : {kiterSide, -kiterSide})
    {
        Position const across = Offset(patch, perp, side * half);
        for (float along : {half, -half})
        {
            Position const corner = Offset(across, u, along);
            Position valid;
            if (!PathClips(from, corner, patch) && OnFloor(kiter, corner, valid))
                return valid;
        }
    }

    return ValidateFloorPoint(kiter, Offset(patch, Toward(patch, from, {-u.x, -u.y}), half));
}

bool OutrunsScarab(Position const& from, Position const& to, float botSpeed, Position const& scarabAt,
                   float scarabSpeed, float floorGap)
{
    float const length = Dist2d(from, to);
    if (botSpeed <= 0.0f || length < 0.1f)
        return false;

    constexpr float STEP_S = 0.1f;
    float sx = scarabAt.GetPositionX();
    float sy = scarabAt.GetPositionY();
    int const steps = static_cast<int>(std::ceil(length / botSpeed / STEP_S));
    for (int k = 1; k <= steps; ++k)
    {
        float const share = std::min(1.0f, static_cast<float>(k) * STEP_S * botSpeed / length);
        float const bx = from.GetPositionX() + (to.GetPositionX() - from.GetPositionX()) * share;
        float const by = from.GetPositionY() + (to.GetPositionY() - from.GetPositionY()) * share;
        float const gap = std::hypot(bx - sx, by - sy);
        float const move = std::min(gap, scarabSpeed * STEP_S);
        if (gap > 0.0f)
        {
            sx += (bx - sx) / gap * move;
            sy += (by - sy) / gap * move;
        }

        if (std::hypot(bx - sx, by - sy) < floorGap)
            return false;
    }

    return true;
}

Position ScarabKiteMeleePoint(Player* bot, AnubarakState const& state)
{
    Position point = bot->GetPosition();
    if (GatherCentre(bot, state, point))
        return point;

    Creature* boss = GetAnubarak(bot);
    Unit* tank = boss && state.phaseValue != AnubarakPhase::Submerged ? boss->GetVictim() : nullptr;
    if (!tank)
        tank = ObjectAccessor::GetPlayer(*bot, state.mainTank);

    return tank && tank->IsAlive() ? tank->GetPosition() : point;
}

bool ScarabKiteStep(Player* bot, AnubarakState const& state, Creature* scarab, Position& out)
{
    Position const from = bot->GetPosition();
    Position const melee = ScarabKiteMeleePoint(bot, state);
    std::vector<Position> const patches = PatchPositions(bot, state);
    std::vector<Position> burrowers;
    for (Creature* burrower : UpBurrowers(bot, state))
        burrowers.push_back(burrower->GetPosition());

    float const start = Dist2d(from, *scarab);
    float const floorGap = std::min(start, ANUBARAK_SCARAB_MELEE_REACH) - ANUBARAK_SCARAB_KITE_SLACK;
    bool found = false;
    float best = 0.0f;
    for (int i = 0; i < ANUBARAK_SCARAB_KITE_HEADINGS; ++i)
    {
        float const angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / ANUBARAK_SCARAB_KITE_HEADINGS;
        Position const raw = Offset(from, Heading(angle), ANUBARAK_SCARAB_KITE_STEP);
        Position to;
        if (Dist2d(raw, ANUBARAK_ROOM_CENTER) > ANUBARAK_REFILL_FLOOR || !OnFloor(bot, raw, to) ||
            Dist2d(*scarab, to) <= start || AnyNearRoute(patches, from, to, ANUBARAK_TANK_KEEPOUT) ||
            AnyNearRoute(burrowers, from, to, ANUBARAK_SCARAB_KITE_BURROWER_CLEARANCE) ||
            AnubarakSpikeDangerAt(bot, to) || !AnubarakWalkClearOfSpike(bot, to) ||
            !OutrunsScarab(from, to, bot->GetSpeed(MOVE_RUN), *scarab, scarab->GetSpeed(MOVE_RUN), floorGap))
            continue;

        float const toMelee = Dist2d(to, melee);
        if (!found || toMelee < best)
        {
            out = to;
            best = toMelee;
            found = true;
        }
    }

    return found;
}

Creature* ScarabOnBot(Player* bot, AnubarakState const& state)
{
    auto const chases = [bot](Creature* scarab)
    { return scarab->GetVictim() == bot && Selectable(scarab) && Dist2d(*bot, *scarab) <= ANUBARAK_SCARAB_KITE_REACH; };
    return Lowest(ResolveAlive(bot, state.scarabs), chases, [bot](Creature* scarab) { return Dist2d(*bot, *scarab); });
}

AnubarakState const* GatherState(Player* bot)
{
    AnubarakState const* state = AnubarakHeroic(bot) ? StateOf(bot) : nullptr;
    if (!state || state->phaseValue != AnubarakPhase::Submerged || !state->submergePosValid ||
        bot->HasAura(SPELL_MARK) || AnubarakSideTankBusy(bot) || IsAnubarakEscort(bot) ||
        (bot->GetGUID() == state->mainTank && BurrowerOn(bot, *state, state->mainTank)) ||
        (AnubarakSideMeleeFocus(bot) && !ScarabOnBot(bot, *state)))
        return nullptr;

    return state;
}

GatherScarab ScarabToGather(Player* bot)
{
    AnubarakState const* state = IsToCDpsBot(bot) && PlayerbotAI::IsMelee(bot) ? GatherState(bot) : nullptr;
    Position gather;
    if (!state || !GatherCentre(bot, *state, gather))
        return {};

    Unit* target = CurrentTargetOf(bot);
    Creature* scarab = target ? target->ToCreature() : nullptr;
    if (!scarab || !scarab->IsAlive() || !IsNpc(scarab, ToCNpcs::NPC_SWARM_SCARAB) || !Selectable(scarab) ||
        Dist2d(*scarab, gather) > ANUBARAK_GATHER_SCARAB_REACH)
        return {};

    if (bot->IsWithinMeleeRange(scarab))
        return {scarab, false, {}};

    float const reach = std::max(bot->GetMeleeRange(scarab) - ANUBARAK_GATHER_SCARAB_STEP_MARGIN, 0.0f);
    Position const to = ValidateFloorPoint(bot, Offset(scarab->GetPosition(), Toward(*scarab, *bot, {1.0f, 0.0f}, 0.1f),
                                                       std::min(reach, Dist2d(*scarab, *bot))));
    if (AnubarakSpikeDangerAt(bot, to) || !AnubarakWalkClearOfSpike(bot, to) ||
        AnyWithin(PatchPositions(bot, *state), to, ANUBARAK_TANK_KEEPOUT))
        return {};

    return {scarab, true, to};
}

bool GuardsGatherFromScarab(Player* bot)
{
    AnubarakState const* state = !IsAnubarakTankPlayer(bot) ? GatherState(bot) : nullptr;
    Position gather;
    return state && GatherCentre(bot, *state, gather) && Dist2d(*bot, gather) <= ANUBARAK_GATHER_SCARAB_REACH &&
           ScarabOnBot(bot, *state);
}

AnubarakState const* HealerStandState(Player* bot)
{
    AnubarakState const* state = bot->IsAlive() && PlayerbotAI::IsHeal(bot) ? StateOf(bot) : nullptr;
    if (!state || !state->raidPointValid || bot->HasAura(SPELL_MARK) || !IsAnubarakSurfaced(state->phaseValue))
        return nullptr;

    return state;
}

Position BehindBossRef(Player* bot, Creature* boss)
{
    Position anchor;
    return GetAnubarakDragAnchor(bot, anchor) ? anchor : boss->GetPosition();
}

BehindRefs BehindReferences(Player* bot, AnubarakState const& state, Creature* boss)
{
    BehindRefs refs;
    Position anchor;
    bool const fixed = GetAnubarakDragAnchor(bot, anchor);
    refs.boss = fixed ? anchor : boss->GetPosition();
    for (uint8 i = 0; i < 3; ++i)
        if (Player* tank = LivingPlayer(bot, i == 0 ? state.mainTank : state.sideTanks[i - 1]))
            refs.tanks.push_back(!fixed   ? tank->GetPosition()
                                 : i == 0 ? anchor
                                          : GetAnubarakSideTankRest(bot, static_cast<uint8>(i - 1)));

    return refs;
}

bool HealerBehindFits(BehindRefs const& refs, Position const& at, float slack = 0.0f)
{
    return Dist2d(at, refs.boss) <= ANUBARAK_BEHIND_HEALER_BOSS_REACH + slack &&
           std::all_of(refs.tanks.begin(), refs.tanks.end(), [&](Position const& tank)
                       { return Dist2d(at, tank) <= ANUBARAK_HEALER_MAIN_TANK_REACH + slack; });
}

bool BehindHealer(Player* player) { return PlayerbotAI::IsHeal(player); }

bool BehindRanged(Player* player)
{
    return PlayerbotAI::IsRangedDps(player) && !PlayerbotAI::IsHeal(player) && !IsAnubarakTankPlayer(player);
}

std::vector<ObjectGuid> SortedBots(Player* bot, bool (*wanted)(Player*))
{
    std::vector<ObjectGuid> guids;
    for (Player* member : BotsOf(bot))
        if (wanted(member))
            guids.push_back(member->GetGUID());

    std::sort(guids.begin(), guids.end());
    return guids;
}

std::vector<BehindSlot> BehindSlots(Player* bot, AnubarakState const& state, BehindRefs const& refs)
{
    std::vector<Position> const tankPatches = LatchedTankSpots(bot, state);
    if (tankPatches.empty())
        return {};

    float midX = 0.0f;
    float midY = 0.0f;
    for (Position const& patch : tankPatches)
    {
        midX += patch.GetPositionX() / static_cast<float>(tankPatches.size());
        midY += patch.GetPositionY() / static_cast<float>(tankPatches.size());
    }

    float exitX = 0.0f;
    float exitY = 0.0f;
    for (auto const& exit : ANUBARAK_BURROW_EXITS)
    {
        exitX += exit[0] / static_cast<float>(std::size(ANUBARAK_BURROW_EXITS));
        exitY += exit[1] / static_cast<float>(std::size(ANUBARAK_BURROW_EXITS));
    }

    Position const mid(midX, midY, tankPatches.front().GetPositionZ());
    Position const exits(exitX, exitY, mid.GetPositionZ());
    if (Dist2d(exits, mid) < 1.0f)
        return {};

    Vec2 const away = Toward(exits, mid);
    Vec2 const sideways = {-away.y, away.x};
    std::vector<Position> const patches = PatchPositions(bot, state);
    std::vector<BehindSlot> slots;
    for (float depth : ANUBARAK_BEHIND_DEPTHS)
        for (float off : ANUBARAK_BEHIND_SIDEWAYS)
        {
            BehindSlot slot;
            slot.pos = Offset(Offset(mid, away, depth), sideways, off);
            slot.depth = depth;
            for (auto const& exit : ANUBARAK_BURROW_EXITS)
                if (AnyNearRoute(tankPatches, Position(exit[0], exit[1], slot.pos.GetPositionZ()), slot.pos,
                                 ANUBARAK_PERMAFROST_SLOW_REACH))
                    ++slot.crossings;

            if (!slot.crossings || AnyWithin(patches, slot.pos, ANUBARAK_HEALER_PATCH_CLEARANCE))
                continue;

            slot.healerFits = HealerBehindFits(refs, slot.pos);
            slots.push_back(slot);
        }

    std::stable_sort(slots.begin(), slots.end(), [](BehindSlot const& a, BehindSlot const& b)
                     { return a.crossings != b.crossings ? a.crossings > b.crossings : a.depth > b.depth; });
    return slots;
}

void AssignBehindStands(Player* bot, AnubarakState& state, Creature* boss)
{
    std::vector<ObjectGuid> const healers = SortedBots(bot, &BehindHealer);
    std::vector<ObjectGuid> const ranged =
        state.phaseValue == AnubarakPhase::Swarm ? SortedBots(bot, &BehindRanged) : std::vector<ObjectGuid>();
    std::vector<Position> taken;
    std::vector<Position> healerStands;
    for (auto it = state.behindStands.begin(); it != state.behindStands.end();)
    {
        bool const healer = std::binary_search(healers.begin(), healers.end(), it->first);
        if (!healer && !std::binary_search(ranged.begin(), ranged.end(), it->first))
        {
            it = state.behindStands.erase(it);
            continue;
        }

        taken.push_back(it->second);
        if (healer)
            healerStands.push_back(it->second);

        ++it;
    }

    BehindRefs const refs = BehindReferences(bot, state, boss);
    std::vector<BehindSlot> slots = BehindSlots(bot, state, refs);
    auto const take = [&](ObjectGuid const& guid, auto const& fits) -> Position const*
    {
        if (state.behindStands.count(guid))
            return nullptr;

        for (BehindSlot& slot : slots)
        {
            if (!fits(slot) || AnyWithin(taken, slot.pos, ANUBARAK_GATHER_SPREAD))
                continue;

            if (slot.floor < 0)
                slot.floor = OnFloor(bot, slot.pos, slot.valid) ? 1 : 0;

            if (slot.floor)
            {
                taken.push_back(slot.valid);
                return &(state.behindStands[guid] = slot.valid);
            }
        }

        return nullptr;
    };

    for (ObjectGuid const& healer : healers)
        if (Position const* stand = take(healer, [](BehindSlot const& slot) { return slot.healerFits; }))
            healerStands.push_back(*stand);

    for (ObjectGuid const& guid : ranged)
        take(guid,
             [&](BehindSlot const& slot)
             {
                 return Dist2d(slot.pos, refs.boss) <= ANUBARAK_BEHIND_RANGED_BOSS_REACH &&
                        std::all_of(healerStands.begin(), healerStands.end(), [&slot](Position const& stand)
                                    { return Dist2d(slot.pos, stand) <= ANUBARAK_HEALER_MAIN_TANK_REACH; });
             });
}

Creature* BossToStandBehind(Player* bot)
{
    AnubarakState const* state = AnubarakHeroic(bot) ? StateOf(bot) : nullptr;
    Creature* boss = state ? GetAnubarak(bot) : nullptr;
    bool const open =
        boss && (state->phaseValue == AnubarakPhase::Swarm ||
                 (state->phaseValue == AnubarakPhase::Surface && boss->GetHealthPct() <= ANUBARAK_BEHIND_FROM_PCT));
    return open ? boss : nullptr;
}

Creature* BossToShootFromBehind(Player* bot)
{
    bool const swarm =
        bot->IsAlive() && BehindRanged(bot) && AnubarakHeroic(bot) && PhaseOf(bot) == AnubarakPhase::Swarm;
    Creature* boss = swarm ? GetAnubarak(bot) : nullptr;
    return !boss || GetAnubarakDutySphere(bot) || GetAnubarakBattleResTarget(bot) ? nullptr : boss;
}

bool AnyTankLow(Player* bot, AnubarakState const& state)
{
    for (ObjectGuid const& guid : {state.mainTank, state.sideTanks[0], state.sideTanks[1]})
        if (Player* tank = LivingPlayer(bot, guid); tank && tank->GetHealthPct() < ANUBARAK_BEHIND_TANK_LOW_PCT)
            return true;

    return false;
}

std::vector<ObjectGuid> const& HealerBots(Player* bot)
{
    thread_local ToCGroupMemo<std::vector<ObjectGuid>> memo;
    return memo.Get(bot, [bot](std::vector<ObjectGuid>& healers) { healers = SortedBots(bot, &BehindHealer); });
}

bool HealersBeforeWalk(Player* bot, AnubarakState const& state)
{
    for (ObjectGuid const& guid : HealerBots(bot))
    {
        if (guid == bot->GetGUID())
            return false;

        Player* before = ObjectAccessor::GetPlayer(*bot, guid);
        Position const* stand = Known(state.behindStands, guid);
        if (before && stand && Dist2d(*before, *stand) > ANUBARAK_HEALER_STAND_LEAVE)
            return true;
    }

    return false;
}

bool BehindStand(Player* bot, Position& out)
{
    AnubarakState const* state = BossToStandBehind(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return false;

    Position const* mine = Known(state->behindStands, bot->GetGUID());
    AnubarakMine* own = Mine(bot);
    if (mine && !own->behindGone)
        own->behindGone = !HealersBeforeWalk(bot, *state) && !AnyTankLow(bot, *state);

    bool const goes = mine && own->behindGone;
    RaidObs::NoteDerived(bot, "anub.hbehind", !mine ? "none" : goes ? "go" : "wait");
    if (goes)
        out = *mine;

    return goes;
}

bool HealerStandWaits(Player* bot)
{
    AnubarakState const* state = BossToStandBehind(bot) ? StateOf(bot) : nullptr;
    return state && (AnyTankLow(bot, *state) || SwarmFloorHeal(bot));
}

bool RangedStand(Player* bot, Position& out)
{
    AnubarakState const* state = BossToShootFromBehind(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return false;

    Position const* mine = Known(state->behindStands, bot->GetGUID());
    RaidObs::NoteDerived(bot, "anub.rbehind", mine ? "go" : "none");
    if (mine)
        out = *mine;

    return mine != nullptr;
}

bool NonTankOnPermafrost(Player* bot)
{
    if (!bot->IsAlive() || bot->HasAura(SPELL_MARK) || IsAnubarakTankPlayer(bot))
        return false;

    AnubarakState const* state = StateOf(bot);
    return state && !AnubarakGripHolds(bot) &&
           (UnitOnPermafrost(bot) || AnyWithin(PatchPositions(bot, *state), *bot, ANUBARAK_PERMAFROST_SLOW_REACH));
}

bool PermafrostStepOut(Player* bot, Position& out)
{
    AnubarakState const* state = NonTankOnPermafrost(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return false;

    std::vector<HazardCircle> hazards;
    for (Position const& patch : PatchPositions(bot, *state))
        hazards.emplace_back(patch, ANUBARAK_TANK_KEEPOUT);

    Unit* target = CurrentTargetOf(bot);
    float const reach = !target                     ? 0.0f
                        : PlayerbotAI::IsMelee(bot) ? bot->GetMeleeRange(target) - 0.5f
                                                    : AiOf(bot)->GetRange("spell") - ANUBARAK_SHOOT_MARGIN;
    auto const offSpike = [bot](float x, float y)
    { return !AnubarakSpikeDangerAt(bot, Position(x, y, bot->GetPositionZ())); };
    auto const offSpikeInReach = [&](float x, float y)
    { return offSpike(x, y) && (!target || target->GetExactDist2d(x, y) <= reach); };

    Position const prefer = target ? target->GetPosition() : bot->GetPosition();
    HazardSweepCache cache;
    for (std::function<bool(float, float)> const& accept :
         {std::function<bool(float, float)>(offSpikeInReach), std::function<bool(float, float)>(offSpike),
          std::function<bool(float, float)>()})
    {
        Position const spot = FindNearestPositionClearOfHazards(
            bot, hazards, ANUBARAK_TANK_STEP_SEARCH, 1.5f, static_cast<float>(M_PI) / 8.0f, &prefer, accept, &cache);
        if (spot == Position())
            continue;

        out = spot;
        return true;
    }

    return false;
}

bool ScarabKite(Player* bot, Position& out)
{
    if (!bot->IsAlive() || IsAnubarakTankPlayer(bot) || !AnubarakEngaged(bot))
        return false;

    AnubarakState const* state = StateOf(bot);
    Creature* scarab = state ? ScarabOnBot(bot, *state) : nullptr;
    if (!scarab)
        return false;

    Position gather;
    char const* verdict = "none";
    bool walk = false;
    if (bot->HasAura(SPELL_MARK) || IsAnubarakEscort(bot) || GetAnubarakDutySphere(bot) || GetAnubarakGripDuty(bot) ||
        IsAnubarakDodgeHeld(bot))
        verdict = "none";
    else if (scarab->HasAura(SPELL_SCARAB_DETERMINATION))
        verdict = "hold";
    else if (AnubarakGathers(bot) && GatherCentre(bot, *state, gather))
        verdict = Dist2d(*bot, gather) <= ANUBARAK_GATHER_SCARAB_REACH ? "stand" : "gather";
    else
    {
        walk = ScarabKiteStep(bot, *state, scarab, out);
        verdict = walk ? "walk" : "none";
    }

    RaidObs::NoteDerived(bot, "anub.scarabkite", verdict);
    return walk;
}

std::string StandCall(Player* bot, bool stands, Position const& at)
{
    if (!stands || IsAnubarakDodgeHeld(bot) || UnitOnPermafrost(bot))
        return "none";

    if (GetAnubarakBurrowerLead(bot))
        return "lead";

    return Dist2d(*bot, at) > ANUBARAK_HEALER_STAND_LEAVE ? "walk" : "hold";
}
}

AnubarakBurrowerLead GetAnubarakBurrowerLead(Player* bot)
{
    AnubarakBurrowerLead lead;
    if (!bot->IsAlive() || IsAnubarakTankPlayer(bot) || (!PlayerbotAI::IsHeal(bot) && !PlayerbotAI::IsRangedDps(bot)) ||
        !AnubarakEngaged(bot))
        return lead;

    AnubarakState const* state = StateOf(bot);
    if (!state || bot->HasAura(SPELL_MARK) || IsAnubarakEscort(bot) || AnubarakGathers(bot) ||
        GetAnubarakDutySphere(bot) || GetAnubarakBattleResTarget(bot))
    {
        RaidObs::NoteDerived(bot, "anub.lead", "none");
        return lead;
    }

    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, *state);
    float best = 0.0f;
    for (Creature* burrower : UpBurrowers(bot, *state))
    {
        uint8 const* side = burrower->GetVictim() == bot ? Known(owners, burrower->GetGUID()) : nullptr;
        Player* tank = side ? UsableSideTank(bot, *state, *side) : nullptr;
        float const dist = tank ? Dist2d(*bot, *tank) : 0.0f;
        if (tank && (!lead.tank || dist < best))
        {
            lead.tank = tank;
            best = dist;
        }
    }

    lead.walk = lead.tank && best > ANUBARAK_LEAD_REACH;
    RaidObs::NoteDerived(bot, "anub.lead", !lead.tank ? "none" : lead.walk ? "walk" : "wait");
    if (!lead.tank)
        return lead;

    Vec2 const back = Delta(*lead.tank, *bot);
    float const share = ANUBARAK_LEAD_STOP / std::max(best, 0.1f);
    lead.to = Position(lead.tank->GetPositionX() + back.x * share, lead.tank->GetPositionY() + back.y * share,
                       bot->GetPositionZ());
    return lead;
}

bool AnubarakBurrowerLeadDue(Player* bot) { return GetAnubarakBurrowerLead(bot).walk && !IsAnubarakDodgeHeld(bot); }

bool LeadAnubarakBurrower(RaidWalkAction& legs, Player* bot)
{
    AnubarakBurrowerLead const lead = GetAnubarakBurrowerLead(bot);
    if (!lead.walk)
        return false;

    Position const to = ValidateFloorPoint(bot, lead.to);
    if (!AnubarakWalkClearOfSpike(bot, to))
        return false;

    return GoReaiming(legs, bot, GetAnubarakPatchSafeLeg(bot, to));
}

bool AnubarakPermafrostStepDue(Player* bot)
{
    return AnubarakEngaged(bot) && !IsAnubarakDodgeHeld(bot) && NonTankOnPermafrost(bot);
}

bool LeaveAnubarakPermafrost(RaidWalkAction& legs, Player* bot)
{
    Position spot;
    bool const leaves = PermafrostStepOut(bot, spot);
    RaidObs::NoteDerived(bot, "anub.leave", leaves ? "walk" : "none");
    if (!leaves)
        return false;

    BreakCastPinningTheFeet(bot);
    return GoUnlessUnderWay(legs, bot, spot);
}

bool AnubarakStepBehindOnIce(Player* bot)
{
    Unit* target = CurrentTargetOf(bot);
    std::vector<Position> const patches = target ? PatchPositions(bot) : std::vector<Position>();
    if (patches.empty())
        return false;

    // keep these two spots in step with SetBehindTargetAction, or this guards ground no bot walks to
    float const stand =
        std::max(bot->GetExactDist(target), bot->GetMeleeRange(target) / 2.0f) - bot->GetCombatReach();
    Position const left = Offset(*target, Heading(target->GetOrientation() + SET_BEHIND_ANGLE), stand);
    Position const right = Offset(*target, Heading(target->GetOrientation() - SET_BEHIND_ANGLE), stand);
    return AnyWithin(patches, Dist2d(*bot, left) <= Dist2d(*bot, right) ? left : right,
                     ANUBARAK_PERMAFROST_SLOW_REACH);
}

Position GetAnubarakPatchSafeLeg(Player* bot, Position const& to)
{
    AnubarakState const* state = StateOf(bot);
    if (!state)
        return to;

    Position const* cut = nullptr;
    std::vector<Position> const patches = PatchPositions(bot, *state);
    for (Position const& patch : patches)
        if (PathClips(*bot, to, patch) && (!cut || Dist2d(*bot, patch) < Dist2d(*bot, *cut)))
            cut = &patch;

    return cut ? DetourWaypoint(bot, *cut, to) : to;
}

bool AnubarakScarabKiteDue(Player* bot)
{
    Position step;
    return ScarabKite(bot, step);
}

bool KiteAnubarakScarab(RaidWalkAction& legs, Player* bot)
{
    Position step;
    return ScarabKite(bot, step) && GoReaiming(legs, bot, step);
}

bool GetAnubarakGatherSpot(Player* bot, Position& out)
{
    AnubarakState const* state = GatherState(bot);
    Position gather;
    if (!state || !GatherCentre(bot, *state, gather))
        return false;

    if (bot->GetGUID() == state->mainTank)
        out = Offset(gather, Toward(state->submergePos, gather, {0.0f, 0.0f}, 1.0f), ANUBARAK_GATHER_TANK_EDGE);
    else
        out = Offset(gather, RingBearing(bot->GetGUID().GetCounter() % ANUBARAK_RING_BEARINGS), ANUBARAK_GATHER_SPREAD);

    return true;
}

bool AnubarakGathers(Player* bot) { return GatherState(bot) != nullptr; }

bool AnubarakGatherDue(Player* bot)
{
    return AnubarakEngaged(bot) && AnubarakGathers(bot) && !IsAnubarakDodgeHeld(bot);
}

bool GatherForAnubarak(RaidWalkAction& legs, Player* bot)
{
    Position spot;
    if (!GetAnubarakGatherSpot(bot, spot))
        return false;

    if (GetAnubarakBurrowerTankSide(bot) >= 0)
        RaidObs::NoteDerived(bot, "anub.sidetank", "gather");

    bool const home = Dist2d(*bot, spot) <= ANUBARAK_GATHER_ARRIVE;
    GatherScarab const scarab = ScarabToGather(bot);
    if (scarab.walk)
    {
        RaidObs::NoteDerived(bot, "anub.gather", "reach");
        Position const walk = GetAnubarakPatchSafeLeg(bot, scarab.to);
        return WalkBookedNear(bot, walk) || Go(legs, bot, walk);
    }

    char const* const stays = home                          ? "hold"
                              : scarab.scarab               ? "scarab"
                              : GuardsGatherFromScarab(bot) ? "stand"
                                                            : nullptr;
    if (stays)
    {
        RaidObs::NoteDerived(bot, "anub.gather", stays);
        return false;
    }

    Position const walk = GetAnubarakPatchSafeLeg(bot, ValidateFloorPoint(bot, spot));
    bool const clear = AnubarakWalkClearOfSpike(bot, spot);
    RaidObs::NoteDerived(bot, "anub.gather", clear ? "walk" : "wait");
    if (!clear)
    {
        StopWalkTo(bot, walk, spot);
        return false;
    }

    BreakCastPinningTheFeet(bot);
    return GoUnlessUnderWay(legs, bot, walk);
}

bool AnubarakHealerStandApplies(Player* bot) { return HealerStandState(bot) != nullptr; }

bool GetAnubarakHealerStand(Player* bot, Position& out)
{
    AnubarakState const* state = HealerStandState(bot);
    if (!state)
        return false;

    if (BehindStand(bot, out))
        return true;

    std::vector<ObjectGuid> const& healers = HealerBots(bot);
    size_t index =
        static_cast<size_t>(std::distance(healers.begin(), std::find(healers.begin(), healers.end(), bot->GetGUID())));
    size_t count = std::max<size_t>(healers.size(), 1);
    std::vector<Position> const patches = PatchPositions(bot, *state);
    auto const clear = [&patches](Position const& slot)
    { return !AnyWithin(patches, slot, ANUBARAK_HEALER_PATCH_CLEARANCE); };
    auto const reaches = [](Position const& from, Player* tank)
    { return Dist2d(from, *tank) <= ANUBARAK_HEALER_MAIN_TANK_REACH; };

    Position centre = state->raidPoint;
    Player* mainTank = LivingPlayer(bot, state->mainTank);
    bool split = false;
    if (Dist2d(state->Spot(0), state->Spot(1)) >= ANUBARAK_HEALER_SPLIT_GAP && index < healers.size())
    {
        Position const& spot = state->Spot(index % 2);
        float const length = Dist2d(spot, state->raidPoint);
        Position const own = length > 1.0f
                                 ? StepToward(spot, state->raidPoint, std::min(length, ANUBARAK_HEALER_SIDE_OFFSET))
                                 : state->raidPoint;
        if (clear(own) && (!mainTank || reaches(own, mainTank)))
        {
            centre = own;
            count = (healers.size() - index % 2 + 1) / 2;
            index /= 2;
            split = true;
        }
    }

    if (mainTank && !reaches(centre, mainTank))
    {
        bool const sides = !split && healers.size() > 1 && index < healers.size() &&
                           std::any_of(
                               std::begin(state->sideTanks), std::end(state->sideTanks),
                               [&](ObjectGuid const& guid)
                               {
                                   Player* tank = LivingPlayer(bot, guid);
                                   return tank && reaches(centre, tank);
                               });
        bool const follows = !sides || index % 2 == 1;
        if (sides)
        {
            count = follows ? healers.size() / 2 : (healers.size() + 1) / 2;
            index /= 2;
        }

        Position const raw = StepToward(centre, *mainTank, Dist2d(centre, *mainTank) - ANUBARAK_HEALER_MAIN_TANK_REACH);
        Position valid;
        if (follows && clear(raw) && OnFloor(bot, raw, valid))
            centre = valid;
    }

    float const base = 2.0f * static_cast<float>(M_PI) * static_cast<float>(index) / static_cast<float>(count);
    out = centre;
    for (uint32 turn = 0; turn < ANUBARAK_HEALER_SLOT_TRIES; ++turn)
    {
        float const angle = base + 2.0f * static_cast<float>(M_PI) * static_cast<float>(turn) /
                                       static_cast<float>(ANUBARAK_HEALER_SLOT_TRIES);
        Position const slot = Offset(centre, Heading(angle), ANUBARAK_GATHER_SPREAD);
        if (clear(slot))
        {
            out = slot;
            break;
        }
    }

    return true;
}

bool AnubarakHealerStandDue(Player* bot)
{
    if (!AnubarakEngaged(bot) || !PlayerbotAI::IsHeal(bot))
        return false;

    Position slot;
    bool const stands = GetAnubarakHealerStand(bot, slot);
    std::string call = StandCall(bot, stands, slot);
    if (call == "walk" && HealerStandWaits(bot))
        call = "heal";

    RaidObs::NoteDerived(bot, "anub.hstand", call);
    return call == "walk" || (call == "heal" && bot->isMoving());
}

bool WalkToAnubarakHealerStand(RaidWalkAction& legs, Player* bot)
{
    Position slot;
    if (!GetAnubarakHealerStand(bot, slot))
        return false;

    Position const walk = GetAnubarakPatchSafeLeg(bot, ValidateFloorPoint(bot, slot));
    if (!HealerStandWaits(bot))
        return GoUnlessUnderWay(legs, bot, walk);

    StopWalkTo(bot, walk, slot);
    return false;
}

bool AnubarakRangedStandApplies(Player* bot)
{
    Position stand;
    return RangedStand(bot, stand);
}

bool AnubarakRangedStandDue(Player* bot)
{
    if (!AnubarakEngaged(bot) || !PlayerbotAI::IsRangedDps(bot))
        return false;

    Position stand;
    bool const stands = RangedStand(bot, stand);
    std::string const call = StandCall(bot, stands, stand);
    RaidObs::NoteDerived(bot, "anub.rstand", call);
    return call == "walk";
}

bool WalkToAnubarakRangedStand(RaidWalkAction& legs, Player* bot)
{
    Position stand;
    return RangedStand(bot, stand) && GoUnlessUnderWay(legs, bot, GetAnubarakPatchSafeLeg(bot, stand));
}

void RefreshBehind(Player* bot, AnubarakState& state)
{
    Creature* boss = HealerStandState(bot) ? BossToStandBehind(bot) : nullptr;
    bool const healer = boss != nullptr;
    if (!healer)
        boss = BossToShootFromBehind(bot);

    if (!boss)
        return;

    ObjectGuid const guid = bot->GetGUID();
    auto const stillGood = [&](Position const& stand)
    {
        if (AnyWithin(PatchPositions(bot, state), stand, ANUBARAK_HEALER_PATCH_CLEARANCE))
            return false;

        return healer ? HealerBehindFits(BehindReferences(bot, state, boss), stand, ANUBARAK_BEHIND_KEEP_SLACK)
                      : Dist2d(stand, BehindBossRef(bot, boss)) <=
                            ANUBARAK_BEHIND_RANGED_BOSS_REACH + ANUBARAK_BEHIND_KEEP_SLACK;
    };
    Position const* mine = Known(state.behindStands, guid);
    bool const lost = mine && !stillGood(*mine);
    if (lost)
        state.behindStands.erase(guid);

    uint32 const now = getMSTime();
    bool const retry = !state.behindStands.count(guid) &&
                       (lost || getMSTimeDiff(state.behindTriedMs, now) >= ANUBARAK_BEHIND_RETRY_MS);
    if (state.behindSet && !retry)
        return;

    AssignBehindStands(bot, state, boss);
    state.behindSet = true;
    state.behindTriedMs = now;
}
}
