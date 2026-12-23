/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IronAssemblyStands.h"

#include "GameTime.h"
#include "Group.h"
#include "IronAssemblyFocus.h"
#include "IronAssemblyLastRune.h"
#include "IronAssemblyNature.h"
#include "IronAssemblySettle.h"
#include "IronAssemblyState.h"
#include "IronAssemblyTanks.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "UldHardMode.h"
#include "UldScripts.h"
#include "Unit.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <set>
#include <string>
#include <unordered_set>
#include <vector>

namespace UldIronAssembly
{
bool IronAssemblyOnFloor(Player* bot, float x, float y, float floorZ)
{
    float const ground = bot->GetMapWaterOrGroundLevel(x, y, floorZ);
    return ground > INVALID_HEIGHT && std::fabs(ground - floorZ) <= ULDUAR_IRON_ASSEMBLY_FLOOR_TOLERANCE;
}

namespace
{
struct IronAssemblyRingFloorMemo
{
    uint32 instanceId = 0;
    Position centre;
    float radius = 0.0f;
    std::array<bool, ULDUAR_IRON_ASSEMBLY_SPREAD_RING_SAMPLES> onFloor{};
};

std::array<bool, ULDUAR_IRON_ASSEMBLY_SPREAD_RING_SAMPLES> const& IronAssemblyRingOnFloor(Player* bot,
                                                                                         Position const& centre,
                                                                                         float radius)
{
    thread_local IronAssemblyRingFloorMemo memo;
    if (memo.instanceId == bot->GetInstanceId() && memo.radius == radius &&
        memo.centre.GetExactDist2d(centre.GetPositionX(), centre.GetPositionY()) < 0.1f)
        return memo.onFloor;

    memo.instanceId = bot->GetInstanceId();
    memo.centre = centre;
    memo.radius = radius;
    float const sampleStep =
        2.0f * static_cast<float>(M_PI) / static_cast<float>(ULDUAR_IRON_ASSEMBLY_SPREAD_RING_SAMPLES);
    for (uint8 i = 0; i < ULDUAR_IRON_ASSEMBLY_SPREAD_RING_SAMPLES; ++i)
    {
        float const bearing = sampleStep * static_cast<float>(i);
        memo.onFloor[i] = IronAssemblyOnFloor(bot, centre.GetPositionX() + std::cos(bearing) * radius,
                                              centre.GetPositionY() + std::sin(bearing) * radius,
                                              centre.GetPositionZ());
    }

    return memo.onFloor;
}
}

bool IronAssemblyFillsRing(Player* bot, Position const& centre)
{
    std::array<bool, ULDUAR_IRON_ASSEMBLY_SPREAD_RING_SAMPLES> const& onFloor =
        IronAssemblyRingOnFloor(bot, centre, ULDUAR_IRON_ASSEMBLY_EMPOWERED_SPREAD_RING_RADIUS);
    return std::count(onFloor.begin(), onFloor.end(), true) >= ULDUAR_IRON_ASSEMBLY_LAST_RUNE_MIN_RING;
}

bool IronAssemblyTakesRaidSpot(PlayerbotAI* botAI, Player* member)
{
    return member && botAI && PlayerbotAI::IsRanged(member) && !PlayerbotAI::IsTank(member);
}

void EnsureIronAssemblySpreadSlot(IronAssemblyEncounterState& state, PlayerbotAI* botAI, Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
    {
        state.spreadSlots[bot->GetGUID()] = 0;
        return;
    }

    uint32 const instanceId = bot->GetInstanceId();

    std::unordered_set<ObjectGuid> present;
    ObjectGuid natureHunter;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!IronAssemblyMemberCounts(member, instanceId) || !IronAssemblyTakesRaidSpot(botAI, member))
            continue;

        present.insert(member->GetGUID());
        if (PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member))
            if (IsIronAssemblyNatureHunter(memberAI))
                natureHunter = member->GetGUID();
    }

    for (auto itr = state.spreadSlots.begin(); itr != state.spreadSlots.end();)
        itr = present.count(itr->first) ? std::next(itr) : state.spreadSlots.erase(itr);

    if (state.spreadSlots.count(bot->GetGUID()))
        return;

    std::set<uint8> taken;
    for (auto const& assignment : state.spreadSlots)
        taken.insert(assignment.second);

    ElectIronAssemblyNatureTotem(state, bot);
    Player* totemShaman = IronAssemblyNatureTotemShaman(botAI);
    ObjectGuid const natureTotem =
        totemShaman && present.count(totemShaman->GetGUID()) ? totemShaman->GetGUID() : ObjectGuid::Empty;

    auto const reservedFor = [&](uint8 slot)
    {
        if (slot == ULDUAR_IRON_ASSEMBLY_NATURE_HUNTER_SLOT)
            return natureHunter;

        return slot == ULDUAR_IRON_ASSEMBLY_NATURE_TOTEM_SLOT ? natureTotem : ObjectGuid::Empty;
    };

    for (uint8 slot : {ULDUAR_IRON_ASSEMBLY_NATURE_HUNTER_SLOT, ULDUAR_IRON_ASSEMBLY_NATURE_TOTEM_SLOT})
    {
        if (reservedFor(slot) == bot->GetGUID() && !taken.count(slot))
        {
            state.spreadSlots[bot->GetGUID()] = slot;
            return;
        }
    }

    for (uint8 slot = 0; slot < ULDUAR_IRON_ASSEMBLY_SPREAD_SLOTS; ++slot)
    {
        ObjectGuid const owner = reservedFor(slot);
        if (!taken.count(slot) && (owner.IsEmpty() || owner == bot->GetGUID()))
        {
            state.spreadSlots[bot->GetGUID()] = slot;
            return;
        }
    }

    state.spreadSlots[bot->GetGUID()] = ULDUAR_IRON_ASSEMBLY_SPREAD_SLOTS;
}

enum class IronAssemblyStackShift : uint8
{
    None,
    Rune,
    Overload,
};

struct IronAssemblyStackHazard
{
    Position centre;
    float clearance;
    IronAssemblyStackShift kind;
};

static void GatherIronAssemblyStackHazards(PlayerbotAI* botAI, Position const& stack,
                                           std::vector<IronAssemblyStackHazard>& hazards)
{
    std::vector<Position> const swept = GetIronAssemblyScan(botAI).RunesOfDeath();

    for (Position const& rune : swept)
        if (rune.GetExactDist2d(stack.GetPositionX(), stack.GetPositionY()) <
            ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_SEARCH_RADIUS)
        {
            hazards.push_back({rune, ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_CLEARANCE,
                               IronAssemblyStackShift::Rune});
        }

    Unit* brundir = GetIronAssemblyMember(botAI, NPC_BRUNDIR);
    if (brundir && IronAssemblyOverloadActive(brundir))
    {
        hazards.push_back({brundir->GetPosition(), ULDUAR_IRON_ASSEMBLY_OVERLOAD_CLEARANCE,
                           IronAssemblyStackShift::Overload});
    }
}

static bool IsIronAssemblyStackSpotClear(Position const& spot,
                                         std::vector<IronAssemblyStackHazard> const& hazards)
{
    for (IronAssemblyStackHazard const& hazard : hazards)
        if (hazard.centre.GetExactDist2d(spot.GetPositionX(), spot.GetPositionY()) < hazard.clearance)
            return false;

    return true;
}

static Position DisplaceIronAssemblyStackPoint(PlayerbotAI* botAI, Position const& stack, int8& latch,
                                               IronAssemblyStackShift& shift)
{
    shift = IronAssemblyStackShift::None;

    std::vector<IronAssemblyStackHazard> hazards;
    GatherIronAssemblyStackHazards(botAI, stack, hazards);

    if (IsIronAssemblyStackSpotClear(stack, hazards))
    {
        latch = -1;
        return stack;
    }

    float worst = 0.0f;
    for (IronAssemblyStackHazard const& hazard : hazards)
    {
        float const bite =
            hazard.clearance - hazard.centre.GetExactDist2d(stack.GetPositionX(), stack.GetPositionY());
        if (bite > worst)
        {
            worst = bite;
            shift = hazard.kind;
        }
    }

    if (latch >= 0 && latch < ULDUAR_IRON_ASSEMBLY_STACK_SHIFT_HEADINGS)
    {
        float const bearing = 2.0f * static_cast<float>(M_PI) *
                              static_cast<float>(latch) /
                              static_cast<float>(ULDUAR_IRON_ASSEMBLY_STACK_SHIFT_HEADINGS);
        Position const held = IronAssemblyPositionAt(bearing, ULDUAR_IRON_ASSEMBLY_STACK_SHIFT_RADIUS);
        if (IsIronAssemblyStackSpotClear(held, hazards))
            return held;
    }

    Position best;
    float bestTravel = 0.0f;
    int8 bestHeading = -1;
    for (uint8 heading = 0; heading < ULDUAR_IRON_ASSEMBLY_STACK_SHIFT_HEADINGS; ++heading)
    {
        float const bearing = 2.0f * static_cast<float>(M_PI) * static_cast<float>(heading) /
                              static_cast<float>(ULDUAR_IRON_ASSEMBLY_STACK_SHIFT_HEADINGS);
        Position const candidate = IronAssemblyPositionAt(bearing, ULDUAR_IRON_ASSEMBLY_STACK_SHIFT_RADIUS);

        if (!IsIronAssemblyStackSpotClear(candidate, hazards))
            continue;

        float const travel = stack.GetExactDist2d(candidate.GetPositionX(), candidate.GetPositionY());
        if (bestHeading < 0 || travel < bestTravel)
        {
            best = candidate;
            bestTravel = travel;
            bestHeading = static_cast<int8>(heading);
        }
    }

    if (bestHeading < 0)
    {
        latch = -1;
        shift = IronAssemblyStackShift::None;
        return stack;
    }

    latch = bestHeading;
    return best;
}

void UpdateIronAssemblyStackShift(IronAssemblyEncounterState& state, PlayerbotAI* botAI)
{
    bool brundirLast = false;
    IronAssemblyStackShift shift = IronAssemblyStackShift::None;
    DisplaceIronAssemblyStackPoint(botAI, IronAssemblyStackPoint(botAI, brundirLast), state.stackShiftHeading, shift);
}

static char const* IronAssemblySpotLabel(IronAssemblyStackShift shift, char const* plain,
                                         char const* rune, char const* overload)
{
    switch (shift)
    {
        case IronAssemblyStackShift::Rune:
            return rune;
        case IronAssemblyStackShift::Overload:
            return overload;
        default:
            return plain;
    }
}

using IronAssemblyRingMask = std::array<bool, ULDUAR_IRON_ASSEMBLY_SPREAD_RING_SAMPLES>;

static Position IronAssemblyRingPoint(Position const& centre, float radius, float bearing)
{
    return Position(centre.GetPositionX() + std::cos(bearing) * radius,
                    centre.GetPositionY() + std::sin(bearing) * radius, centre.GetPositionZ());
}

static bool LongestIronAssemblyRingGap(IronAssemblyRingMask const& open, uint8& gapStart, uint8& gapLength)
{
    constexpr uint8 samples = ULDUAR_IRON_ASSEMBLY_SPREAD_RING_SAMPLES;

    uint8 const openCount = static_cast<uint8>(std::count(open.begin(), open.end(), true));
    if (openCount == 0 || openCount == samples)
        return false;

    uint8 origin = 0;
    while (!open[origin])
        ++origin;

    gapStart = 0;
    gapLength = 0;
    uint8 runStart = 0;
    uint8 runLength = 0;
    for (uint8 k = 1; k <= samples; ++k)
    {
        uint8 const i = static_cast<uint8>((origin + k) % samples);
        if (open[i])
        {
            runLength = 0;
            continue;
        }

        if (runLength == 0)
            runStart = i;

        if (++runLength > gapLength)
        {
            gapStart = runStart;
            gapLength = runLength;
        }
    }

    return true;
}

static bool SpreadIronAssemblyRingOver(IronAssemblyRingMask const& open, float& bearing)
{
    uint8 gapStart = 0;
    uint8 gapLength = 0;
    if (!LongestIronAssemblyRingGap(open, gapStart, gapLength))
        return false;

    constexpr uint8 samples = ULDUAR_IRON_ASSEMBLY_SPREAD_RING_SAMPLES;
    float const sampleStep = 2.0f * static_cast<float>(M_PI) / static_cast<float>(samples);

    std::array<uint8, samples> order{};
    uint8 openCount = 0;
    for (uint8 k = 0; k < samples; ++k)
    {
        uint8 const i = static_cast<uint8>((gapStart + gapLength + k) % samples);
        if (open[i])
            order[openCount++] = i;
    }

    float const cut = sampleStep * (static_cast<float>(gapStart) + (gapLength - 1) * 0.5f);
    float const fromCut = Position::NormalizeOrientation(bearing - cut) / (2.0f * static_cast<float>(M_PI));
    uint8 const rank =
        std::min<uint8>(openCount - 1, static_cast<uint8>(fromCut * static_cast<float>(openCount)));
    bearing = sampleStep * static_cast<float>(order[rank]);
    return true;
}

static bool SqueezeIronAssemblyRing(IronAssemblyRingMask const& clear, float& bearing)
{
    uint8 coveredStart = 0;
    uint8 coveredLength = 0;
    if (!LongestIronAssemblyRingGap(clear, coveredStart, coveredLength))
        return false;

    constexpr uint8 samples = ULDUAR_IRON_ASSEMBLY_SPREAD_RING_SAMPLES;
    float const sampleStep = 2.0f * static_cast<float>(M_PI) / static_cast<float>(samples);

    float const cut = sampleStep * (static_cast<float>(coveredStart) + (coveredLength - 1) * 0.5f);
    float const arcStart = sampleStep * static_cast<float>(coveredStart + coveredLength);
    float const arcSpan = sampleStep * static_cast<float>(samples - coveredLength - 1);

    float const fromCut = Position::NormalizeOrientation(bearing - cut);
    bearing = arcStart + arcSpan * fromCut / (2.0f * static_cast<float>(M_PI));
    return true;
}

static Position IronAssemblyShiftedStack(PlayerbotAI* botAI, bool& brundirLast, IronAssemblyStackShift& shift)
{
    IronAssemblyEncounterState const* state = IronAssemblyStateOf(botAI->GetBot());
    int8 latch = state ? state->stackShiftHeading : -1;
    return DisplaceIronAssemblyStackPoint(botAI, IronAssemblyStackPoint(botAI, brundirLast), latch, shift);
}

static char const* PlaceIronAssemblySoakStand(Player* bot, std::vector<Position> const& runesOfDeath,
                                              IronAssemblySoakRune& soak)
{
    Position const* nearest = nullptr;
    float gap = ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_CLEARANCE;
    for (Position const& death : runesOfDeath)
    {
        float const distance = death.GetExactDist2d(soak.centre.GetPositionX(), soak.centre.GetPositionY());
        if (distance < gap)
        {
            gap = distance;
            nearest = &death;
        }
    }

    if (!nearest)
        return nullptr;

    if (gap < ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_MIN_FROM_DEATH)
        return "death";

    float const shift = ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_CLEARANCE - gap;
    float const x = soak.centre.GetPositionX();
    float const y = soak.centre.GetPositionY();
    soak.stand = Position(x + (x - nearest->GetPositionX()) / gap * shift,
                          y + (y - nearest->GetPositionY()) / gap * shift, soak.centre.GetPositionZ());
    soak.tolerance = std::min(soak.tolerance, (ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_RADIUS - shift) * 0.5f);

    if (!IsIronAssemblyPositionClearOfRunes(soak.stand, runesOfDeath, ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_ROUTE_RADIUS))
        return "death";

    return IronAssemblyOnFloor(bot, soak.stand.GetPositionX(), soak.stand.GetPositionY(), soak.stand.GetPositionZ())
               ? nullptr
               : "floor";
}

static char const* RefuseIronAssemblyRune(PlayerbotAI* botAI, IronAssemblySoakRune& soak)
{
    Position const opening =
        IronAssemblyPositionAt(ULDUAR_IRON_ASSEMBLY_STACK_BEARING, ULDUAR_IRON_ASSEMBLY_STACK_RADIUS);

    Unit* brundir = GetIronAssemblyMember(botAI, NPC_BRUNDIR);
    if (brundir && soak.centre.GetExactDist2d(opening.GetPositionX(), opening.GetPositionY()) >=
                       ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_SOAK_MAX_TRAVEL)
        return "far";

    if (char const* reason =
            PlaceIronAssemblySoakStand(botAI->GetBot(), GetIronAssemblyScan(botAI).RunesOfDeath(), soak))
        return reason;

    if (brundir && IronAssemblyOverloadActive(brundir) &&
        brundir->GetExactDist2d(soak.stand.GetPositionX(), soak.stand.GetPositionY()) <
            ULDUAR_IRON_ASSEMBLY_OVERLOAD_CLEARANCE)
        return "overload";

    Position healers;
    return GetIronAssemblyScan(botAI).HealersAt(healers) &&
                   healers.GetExactDist2d(soak.stand.GetPositionX(), soak.stand.GetPositionY()) >
                       ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_HEALER_REACH
               ? "healers"
               : nullptr;
}

static bool PickIronAssemblySoakRune(PlayerbotAI* botAI, IronAssemblySoakRune& soak, char const*& how)
{
    how = "none";

    std::vector<IronAssemblyPowerRune> const runes = GetIronAssemblyScan(botAI).RunesOfPower();
    if (runes.empty())
        return false;

    IronAssemblyPowerRune const* shown = nullptr;
    bool found = false;
    for (IronAssemblyPowerRune const& rune : runes)
    {
        IronAssemblySoakRune placed;
        placed.centre = rune.centre;
        placed.stand = rune.centre;
        placed.leftS = static_cast<float>(static_cast<int64>(rune.laidAt) - GameTime::GetGameTime().count()) +
                       ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_LIFETIME_S;

        char const* const refusal = RefuseIronAssemblyRune(botAI, placed);
        bool const newer = !shown || rune.laidAt > shown->laidAt;
        if (refusal ? found || !newer : found && !newer)
            continue;

        shown = &rune;
        soak = placed;
        found = !refusal;
        how = refusal ? refusal : "take";
    }

    return found;
}

bool TryGetIronAssemblySoakRune(PlayerbotAI* botAI, IronAssemblySoakRune& soak)
{
    char const* how = "none";
    return PickIronAssemblySoakRune(botAI, soak, how);
}

bool IronAssemblyRuneRepaysWalk(Unit* walker, IronAssemblySoakRune const& soak, float distance)
{
    return soak.leftS * walker->GetSpeed(MOVE_RUN) >= distance * ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_WALK_PAYBACK;
}

static bool TryGetIronAssemblyCasterRune(PlayerbotAI* botAI, Player* bot, IronAssemblySoakRune& soak)
{
    char const* how = "none";
    bool take = PickIronAssemblySoakRune(botAI, soak, how);
    if (take && !IronAssemblyRuneReachesFocus(botAI, soak))
    {
        how = "boss";
        take = false;
    }
    else if (take &&
             bot->GetExactDist2d(soak.centre.GetPositionX(), soak.centre.GetPositionY()) >
                 ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_RADIUS &&
             !IronAssemblyRuneRepaysWalk(bot, soak,
                                         bot->GetExactDist2d(soak.stand.GetPositionX(), soak.stand.GetPositionY())))
    {
        how = "late";
        take = false;
    }

    if (RaidObs::Active())
    {
        std::string const verdict = how;
        RaidObs::NoteDerived(bot, "ironassembly.rune",
                             verdict == "none" ? verdict : verdict + " " + RaidObs::DescribeDerived(soak.centre));
    }

    return take;
}

bool IronAssemblyTakesRuneOfPower(Player* bot)
{
    return bot && !PlayerbotAI::IsHeal(bot) && bot->getClass() != CLASS_HUNTER;
}

static bool TryGetIronAssemblyHunterRuneSpot(Player* bot, Unit* boss, Position const& rune, bool mayStepOff,
                                             Position& spot)
{
    float const dx = rune.GetPositionX() - boss->GetPositionX();
    float const dy = rune.GetPositionY() - boss->GetPositionY();
    float const gap = std::sqrt(dx * dx + dy * dy);
    if (gap < 0.5f)
        return false;

    float const shot = ULDUAR_IRON_ASSEMBLY_HUNTER_MIN_RANGE + boss->GetCombatReach() + bot->GetCombatReach() +
                       ULDUAR_IRON_ASSEMBLY_HUNTER_RANGE_MARGIN;
    float const depth = std::max(ULDUAR_IRON_ASSEMBLY_HUNTER_RUNE_DEPTH, shot - gap);
    if (!mayStepOff && depth > ULDUAR_IRON_ASSEMBLY_HUNTER_RUNE_DEPTH_MAX)
        return false;

    spot = Position(rune.GetPositionX() + dx / gap * depth, rune.GetPositionY() + dy / gap * depth,
                    rune.GetPositionZ());
    return true;
}

static bool TryGetIronAssemblyHunterSoak(PlayerbotAI* botAI, Player* bot, Position& spot)
{
    Unit* const focus = IronAssemblyFocusTarget(botAI);
    IronAssemblySoakRune soak;
    if (!focus || focus->GetEntry() != NPC_MOLGEIM || !TryGetIronAssemblyCasterRune(botAI, bot, soak) ||
        !TryGetIronAssemblyHunterRuneSpot(bot, focus, soak.centre, false, spot) ||
        !IsIronAssemblyPositionClearOfRunes(spot, GetIronAssemblyScan(botAI).RunesOfDeath(),
                                            ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_ROUTE_RADIUS))
        return false;

    bool const on = bot->GetExactDist2d(soak.centre.GetPositionX(), soak.centre.GetPositionY()) <=
                    ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_RADIUS;
    return on || (!focus->isMoving() &&
                  focus->GetExactDist2d(soak.centre.GetPositionX(), soak.centre.GetPositionY()) <=
                      ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_BOSS_OFFSET + ULDUAR_IRON_ASSEMBLY_RUNE_PULL_DONE);
}

static bool TryGetIronAssemblyLastRuneSpot(PlayerbotAI* botAI, Player* bot, Unit* steelbreaker, Position& spot,
                                           float& tolerance, char const*& how)
{
    IronAssemblyLastRune const* const held = IronAssemblyHeldPlace(bot);
    if (!held || !steelbreaker || PlayerbotAI::IsHeal(bot) ||
        steelbreaker->GetExactDist2d(held->rune.GetPositionX(), held->rune.GetPositionY()) >
            sPlayerbotAIConfig.SpellDistance + steelbreaker->GetCombatReach())
        return false;

    std::vector<Position> const runesOfDeath = GetIronAssemblyScan(botAI).RunesOfDeath();
    IronAssemblySoakRune soak;
    soak.centre = held->rune;
    soak.stand = held->rune;
    soak.leftS = IronAssemblyLastRuneLeftS(*held);
    if (soak.leftS <= 0.0f || PlaceIronAssemblySoakStand(bot, runesOfDeath, soak))
        return false;

    how = "rune-power";
    spot = soak.stand;
    tolerance = soak.tolerance;
    if (bot->getClass() == CLASS_HUNTER)
    {
        how = "rune-edge";
        tolerance = ULDUAR_IRON_ASSEMBLY_HUNTER_RUNE_TOLERANCE;
        if (!TryGetIronAssemblyHunterRuneSpot(bot, steelbreaker, held->rune, true, spot) ||
            !IsIronAssemblyPositionClearOfRunes(spot, runesOfDeath,
                                                ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_ROUTE_RADIUS) ||
            !IronAssemblyOnFloor(bot, spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ()))
            return false;
    }

    return bot->GetExactDist2d(held->rune.GetPositionX(), held->rune.GetPositionY()) <=
               ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_RADIUS ||
           IronAssemblyRuneRepaysWalk(bot, soak, bot->GetExactDist2d(spot.GetPositionX(), spot.GetPositionY()));
}

bool IronAssemblyOnRuneOfPower(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!IronAssemblyTakesRaidSpot(botAI, bot) || PlayerbotAI::IsHeal(bot) || !IronAssemblyFormationActive(botAI))
        return false;

    Position spot;
    if (IsSteelbreakerEmpowered(botAI))
    {
        float tolerance = 0.0f;
        char const* how = nullptr;
        return TryGetIronAssemblyLastRuneSpot(botAI, bot, GetIronAssemblyMember(botAI, NPC_STEELBREAKER), spot,
                                              tolerance, how);
    }

    if (!IronAssemblyTakesRuneOfPower(bot))
        return TryGetIronAssemblyHunterSoak(botAI, bot, spot);

    IronAssemblySoakRune soak;
    return TryGetIronAssemblyCasterRune(botAI, bot, soak);
}

bool IronAssemblyCasterWalking(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!IronAssemblyTakesRaidSpot(botAI, bot) || !IronAssemblyFormationActive(botAI) ||
        IsSteelbreakerEmpowered(botAI))
        return false;

    Position spot;
    float tolerance = 0.0f;
    Position step;
    return TryGetIronAssemblyRaidSpot(botAI, bot, spot, &tolerance) &&
           bot->GetExactDist2d(spot.GetPositionX(), spot.GetPositionY()) > tolerance &&
           TryGetIronAssemblyRouteStep(botAI, bot, spot, step);
}

bool IronAssemblyHealerStands(PlayerbotAI* botAI)
{
    return IronAssemblyFormationActive(botAI) && !IsSteelbreakerEmpowered(botAI);
}

static bool DeriveIronAssemblyRaidSpot(PlayerbotAI* botAI, Player* bot, Position& position, float& tolerance,
                                       char const*& how)
{
    bool brundirLast = false;
    IronAssemblyStackShift shift = IronAssemblyStackShift::None;
    Position const stack = IronAssemblyShiftedStack(botAI, brundirLast, shift);

    IronAssemblyTargets targets;
    GatherIronAssemblyTargets(botAI, targets);

    if (!IsSteelbreakerEmpowered(botAI, targets.steelbreaker, targets.molgeim, targets.brundir))
    {
        if (bot->getClass() == CLASS_HUNTER && TryGetIronAssemblyHunterSoak(botAI, bot, position))
        {
            how = "rune-edge";
            tolerance = ULDUAR_IRON_ASSEMBLY_HUNTER_RUNE_TOLERANCE;
            return true;
        }

        IronAssemblySoakRune soak;
        if (IronAssemblyTakesRuneOfPower(bot) && TryGetIronAssemblyCasterRune(botAI, bot, soak))
        {
            how = "rune-power";
            position = soak.stand;
            tolerance = soak.tolerance;
            return true;
        }

        if (!IronAssemblyOpensOnStack(botAI, bot, stack))
        {
            IronAssemblyStandState const stand = SettleIronAssemblyCaster(botAI, bot, position);
            if (stand != IronAssemblyStandState::Nowhere)
            {
                how = stand == IronAssemblyStandState::Walk ? "walk" : "hold";
                tolerance = 0.0f;
                return stand == IronAssemblyStandState::Walk;
            }
        }

        how = brundirLast ? IronAssemblySpotLabel(shift, "stack-late", "stack-late-rune",
                                                  "stack-late-overload")
                          : IronAssemblySpotLabel(shift, "stack", "stack-rune", "stack-overload");

        position = stack;
        return true;
    }

    if (TryGetIronAssemblyLastRuneSpot(botAI, bot, targets.steelbreaker, position, tolerance, how))
        return true;

    if (IronAssemblyHealerWaits(bot))
    {
        how = "wait";
        return false;
    }

    uint8 slot = ULDUAR_IRON_ASSEMBLY_SPREAD_SLOTS;
    if (IronAssemblyEncounterState const* state = IronAssemblyStateOf(bot))
        if (auto const assignment = state->spreadSlots.find(bot->GetGUID()); assignment != state->spreadSlots.end())
            slot = assignment->second;

    if (slot >= ULDUAR_IRON_ASSEMBLY_SPREAD_SLOTS && !IronAssemblyHeldPlace(bot))
    {
        how = IronAssemblySpotLabel(shift, "overflow", "overflow-rune", "overflow-overload");
        position = stack;
        return true;
    }

    float bearing = 2.0f * static_cast<float>(M_PI) * static_cast<float>(slot) /
                    static_cast<float>(ULDUAR_IRON_ASSEMBLY_SPREAD_SLOTS);

    Position steelbreakerSpot;
    if (!TryGetIronAssemblyBossTankSpot(botAI, targets.steelbreaker, steelbreakerSpot))
    {
        how = IronAssemblySpotLabel(shift, "spread", "spread-rune", "spread-overload");
        position = IronAssemblyRingPoint(stack, ULDUAR_IRON_ASSEMBLY_SPREAD_RING_RADIUS, bearing);
        return true;
    }

    float const ringRadius = ULDUAR_IRON_ASSEMBLY_EMPOWERED_SPREAD_RING_RADIUS;
    IronAssemblyRingMask const onFloor = IronAssemblyRingOnFloor(bot, steelbreakerSpot, ringRadius);
    std::vector<Position> const runes = GetIronAssemblyScan(botAI).RunesOfDeath();

    float const sampleStep =
        2.0f * static_cast<float>(M_PI) / static_cast<float>(ULDUAR_IRON_ASSEMBLY_SPREAD_RING_SAMPLES);
    IronAssemblyRingMask clear{};
    bool floorCut = false;
    for (uint8 i = 0; i < ULDUAR_IRON_ASSEMBLY_SPREAD_RING_SAMPLES; ++i)
    {
        Position const point = IronAssemblyRingPoint(steelbreakerSpot, ringRadius, sampleStep * static_cast<float>(i));
        clear[i] = onFloor[i] &&
                   IsIronAssemblyPositionClearOfRunes(point, runes, ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_CLEARANCE);
        floorCut = floorCut || !onFloor[i];
    }

    if (!floorCut)
        how = SqueezeIronAssemblyRing(clear, bearing) ? "spread-rune" : "spread";
    else if (SpreadIronAssemblyRingOver(clear, bearing) || SpreadIronAssemblyRingOver(onFloor, bearing))
        how = "spread-floor";
    else
    {
        how = "spread-nofloor";
        position = stack;
        return true;
    }

    position = IronAssemblyRingPoint(steelbreakerSpot, ringRadius, bearing);
    return true;
}

bool TryGetIronAssemblyRaidSpot(PlayerbotAI* botAI, Player* bot, Position& position, float* tolerance)
{
    if (!IronAssemblyTakesRaidSpot(botAI, bot))
        return false;

    char const* how = "none";
    float spotTolerance = ULDUAR_IRON_ASSEMBLY_SLOT_TOLERANCE;
    bool const found = DeriveIronAssemblyRaidSpot(botAI, bot, position, spotTolerance, how);
    if (tolerance)
        *tolerance = spotTolerance;

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "ironassembly.spot", how);

    return found;
}

static bool DeriveIronAssemblyMeleeRuneSpot(PlayerbotAI* botAI, Player* bot, Position& spot, char const*& how)
{
    Unit* focus = IronAssemblyFocusTarget(botAI);
    Position rune;
    if (!focus || !TryGetIronAssemblyBossRuneOfPower(botAI, focus, rune))
    {
        how = "none:norune";
        return false;
    }

    float const dx = focus->GetPositionX() - rune.GetPositionX();
    float const dy = focus->GetPositionY() - rune.GetPositionY();
    float const offset = std::sqrt(dx * dx + dy * dy);
    if (offset < 0.5f)
    {
        how = "none:centred";
        return false;
    }

    float const reach = bot->GetMeleeRange(focus) - 1.0f;
    float const depth = std::clamp(offset - reach + 0.5f, ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_MELEE_DEPTH,
                                   ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_MELEE_DEPTH_MAX);
    spot = Position(rune.GetPositionX() + dx / offset * depth, rune.GetPositionY() + dy / offset * depth,
                    rune.GetPositionZ());

    if (focus->GetExactDist2d(spot.GetPositionX(), spot.GetPositionY()) > reach)
    {
        how = "none:far";
        return false;
    }

    std::vector<Position> const runesOfDeath = GetIronAssemblyScan(botAI).RunesOfDeath();
    if (!IsIronAssemblyPositionClearOfRunes(spot, runesOfDeath, ULDUAR_IRON_ASSEMBLY_RUNE_OF_DEATH_ROUTE_RADIUS))
    {
        how = "none:deathrune";
        return false;
    }

    Unit* brundir = GetIronAssemblyMember(botAI, NPC_BRUNDIR);
    if (brundir && (IronAssemblyOverloadActive(brundir) || IronAssemblyTendrilsActive(brundir)))
    {
        how = "none:brundir";
        return false;
    }

    float const fromRune = bot->GetExactDist2d(rune.GetPositionX(), rune.GetPositionY());
    if (fromRune <= ULDUAR_IRON_ASSEMBLY_RUNE_OF_POWER_MELEE_HOLD && bot->IsWithinMeleeRange(focus))
    {
        how = "in";
        return false;
    }

    how = "walk";
    return true;
}

bool TryGetIronAssemblyMeleeRuneSpot(PlayerbotAI* botAI, Player* bot, Position& spot)
{
    if (!botAI || !bot || PlayerbotAI::IsRanged(bot) || PlayerbotAI::IsTank(bot))
        return false;

    char const* how = "none:norune";
    bool const walk = DeriveIronAssemblyMeleeRuneSpot(botAI, bot, spot, how);

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "ironassembly.meleerune", how);

    return walk;
}

bool IsIronAssemblyMeleeRuneDue(PlayerbotAI* botAI, Player* bot)
{
    if (!IronAssemblyFormationActive(botAI))
        return false;

    Position spot;
    return TryGetIronAssemblyMeleeRuneSpot(botAI, bot, spot);
}

bool IsIronAssemblyRaidPositionDue(PlayerbotAI* botAI, Player* bot)
{
    if (!IronAssemblyFormationActive(botAI))
        return false;

    Position spot;
    return TryGetIronAssemblyRaidSpot(botAI, bot, spot);
}
}
