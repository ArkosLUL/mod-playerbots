#include "ToCStagingHelpers.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <initializer_list>
#include <list>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Anubarak.h"
#include "CombatManager.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "FactionChampions.h"
#include "FactionChampionsGripChain.h"
#include "InstanceScript.h"
#include "Jaraxxus.h"
#include "Map.h"
#include "NorthrendBeasts.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidFight.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "SharedDefines.h"
#include "Timer.h"
#include "ToCData.h"
#include "TwinValkyr.h"

namespace TrialOfTheCrusaderHelpers
{
namespace
{
using RaidRows::Distance;
using RaidRows::Point;

std::vector<uint32> const BARRETT_ENTRIES = {34816, 35909, 35035, 35766, 35770, 35771};
constexpr float BARRETT_SEARCH_RADIUS = 250.0f;
constexpr uint32 BARRETT_SEARCH_MS = 500;

constexpr uint32 STAGING_NOTE_TAIL_MS = 2000;

constexpr float ARENA_ROOM_RADIUS = 80.0f;
constexpr float ARENA_ROOM_MIN_Z = 380.0f;
constexpr float ANUBARAK_ROOM_MIN_X = 661.6f;
constexpr float ANUBARAK_ROOM_MAX_Z = 200.0f;

constexpr float ARENA_STAND_Z = 394.5f;
constexpr float ANUBARAK_STAND_Z = 142.2f;

constexpr Point LOC_GATE_FRONT{563.93f, 178.37f};
constexpr Point LOC_DREADSCALE{575.74f, 171.5f};
constexpr Point LOC_ACIDMAW{549.93f, 171.5f};
constexpr Point LOC_CENTER{563.672974f, 139.571f};
constexpr Point JARAXXUS_INTRO_SPOT{563.672974f, 129.571f};
constexpr Point LOC_ANUBARAK{785.90f, 133.42f};

constexpr Point FACTION_CHAMPION_LANDING[] = {
    {535.469f, 113.012f}, {526.417f, 137.465f}, {528.108f, 111.057f}, {519.92f, 134.285f},  {533.648f, 119.148f},
    {531.399f, 125.63f},  {528.958f, 131.47f},  {526.309f, 116.667f}, {524.238f, 122.411f}, {521.901f, 128.488f},
};

constexpr float GORMOK_CLEARANCE = ReleaseClearance(GORMOK_COMBAT_REACH);
constexpr float DREADSCALE_CLEARANCE = ReleaseClearance(WORM_MOBILE_COMBAT_REACH);
constexpr float ACIDMAW_CLEARANCE = ReleaseClearance(WORM_STATIONARY_COMBAT_REACH);
constexpr float ICEHOWL_CLEARANCE = ReleaseClearance(ICEHOWL_COMBAT_REACH);
constexpr float JARAXXUS_CLEARANCE = ReleaseClearance(JARAXXUS_COMBAT_REACH);

struct RingSlot
{
    float radius;
    float degrees;
};

constexpr float GORMOK_SWAP_STAND = 9.0f;
constexpr float GORMOK_MELEE_DEG = 80.0f;
constexpr float GORMOK_CASTER_INNER = 25.0f;
constexpr RingSlot GORMOK_CASTER_SLOTS[] = {
    {GORMOK_CASTER_INNER, 44.0f}, {GORMOK_CASTER_INNER, 62.0f}, {GORMOK_CASTER_INNER, 80.0f},
    {33.0f, 35.0f},               {33.0f, 49.0f},               {33.0f, 63.0f},
    {40.0f, 25.0f},               {40.0f, 37.0f},
};

constexpr Point WORM_LATTICE_ORIGIN{566.27f, 157.5f};
constexpr float WORM_LATTICE_STEP = 10.5f;
constexpr float WORM_CASTER_ACIDMAW_MIN = WORM_SWEEP_CLEARANCE + 1.0f;
constexpr float WORM_CASTER_DREADSCALE_MIN = WORM_MELEE_STACK_CLEARANCE;
constexpr float WORM_CASTER_DREADSCALE_MAX = 36.0f;
constexpr float WORM_STAGING_MELEE_DEG[] = {54.0f, 90.0f};
constexpr float WORM_STAGING_MELEE_NEAR_COS = 0.5878f;

constexpr float ICEHOWL_RANGED_STAND = ICEHOWL_SPREAD_RANGED_MAX;
constexpr float ICEHOWL_HEALER_STAND = ICEHOWL_RANGED_STAND + 2.5f;
constexpr float ICEHOWL_RANGED_ARC_DEG = 72.0f;
constexpr float ICEHOWL_BEARING_EPSILON_DEG = 0.01f;

constexpr float JARAXXUS_ADD_TANK_STAND = 8.0f;
constexpr float JARAXXUS_MELEE_DEGREES[] = {0.0f, 25.0f, -25.0f, 50.0f, -50.0f};
constexpr float JARAXXUS_STACK_AHEAD = 21.0f;
constexpr float JARAXXUS_STACK_RADIUS = 6.0f;
constexpr float JARAXXUS_STACK_STEP = 3.0f;

constexpr float PROXIMITY_AGGRO = 23.0f;
constexpr float PROXIMITY_TANK_CLEARANCE = PROXIMITY_AGGRO + STAGING_UNPARK;
constexpr float TANK_CLEARANCE_STEP = 0.5f;

constexpr float CHAMPION_CLEARANCE = PROXIMITY_AGGRO + STAGING_RELEASE_MARGIN;
constexpr float CHAMPION_TANK_SEARCH_MAX = 60.0f;
constexpr float CHAMPION_SIDE_STEP = 3.0f;
constexpr float CHAMPION_TANK_LEAD = 3.0f;
constexpr float CHAMPION_GRIP_POST = 54.0f;
constexpr float CHAMPION_GRIP_CARRY = 24.0f;
constexpr float CHAMPION_LAST_POST = CHAMPION_GRIP_POST + CHAMPION_GRIP_CARRY;
constexpr float CHAMPION_GRIP_LANE = 10.0f;
constexpr float CHAMPION_LANE_PENALTY = 1000.0f;
constexpr float CHAMPION_HEAL_BEHIND = 12.0f;
constexpr uint32 SPELL_DEATH_GRIP = 49576;
constexpr float CHAMPION_LATTICE_STEP = 10.0f;

constexpr float ANUBARAK_MELEE_STAND = 8.0f;
constexpr float ANUBARAK_MELEE_DEGREES[] = {0.0f, 40.0f, -40.0f};
constexpr RingSlot ANUBARAK_CASTER_SLOTS[] = {
    {22.0f, 180.0f}, {22.0f, 160.0f}, {22.0f, 200.0f}, {22.0f, 140.0f}, {22.0f, 220.0f}, {22.0f, 120.0f},
    {22.0f, 240.0f}, {30.0f, 170.0f}, {30.0f, 190.0f}, {30.0f, 150.0f}, {30.0f, 210.0f}, {30.0f, 130.0f},
    {30.0f, 230.0f},
};
constexpr float ANUBARAK_HEROIC_MELEE_STAND = 31.0f;
constexpr float ANUBARAK_HEROIC_MELEE_DEGREES[] = {0.0f, 25.0f, -25.0f};
constexpr RingSlot ANUBARAK_HEROIC_CASTER_SLOTS[] = {
    {34.0f, 0.0f},  {34.0f, 20.0f},  {34.0f, -20.0f}, {34.0f, 40.0f},  {34.0f, -40.0f},
    {34.0f, 60.0f}, {34.0f, -60.0f}, {40.0f, 10.0f},  {40.0f, -10.0f}, {40.0f, 30.0f},
    {40.0f, -30.0f}, {40.0f, 50.0f}, {40.0f, -50.0f},
};

constexpr float LATTICE_EPSILON = 0.01f;

static_assert(GORMOK_SWAP_STAND > STAGING_DUTY_STAND, "his tank stands nearest");
static_assert(GORMOK_CASTER_INNER >= GORMOK_CLEARANCE, "gormok release margin");
constexpr float WORM_RELEASE_GAP = LOC_DREADSCALE.x - LOC_ACIDMAW.x;
static_assert(LOC_DREADSCALE.y - LOC_ACIDMAW.y < 0.01f && LOC_ACIDMAW.y - LOC_DREADSCALE.y < 0.01f,
              "the worms' line runs along x");
static_assert(WORM_RELEASE_GAP * WORM_RELEASE_GAP + DREADSCALE_CLEARANCE * DREADSCALE_CLEARANCE -
                      2.0f * WORM_RELEASE_GAP * DREADSCALE_CLEARANCE * WORM_STAGING_MELEE_NEAR_COS >=
                  ACIDMAW_CLEARANCE * ACIDMAW_CLEARANCE,
              "worm melee clear of Acidmaw's release");
static_assert(WORM_CASTER_ACIDMAW_MIN >= ACIDMAW_CLEARANCE && WORM_CASTER_DREADSCALE_MIN >= DREADSCALE_CLEARANCE,
              "worm casters clear of both releases");
static_assert(WORM_RELEASE_GAP > 2.0f * STAGING_DUTY_STAND, "each worm's holder stands nearest it");
static_assert(ICEHOWL_RANGED_STAND >= ICEHOWL_CLEARANCE && ICEHOWL_HEALER_STAND >= ICEHOWL_CLEARANCE,
              "icehowl release margin");
static_assert(ICEHOWL_SPREAD_RANGED_MIN <= ICEHOWL_RANGED_STAND && ICEHOWL_RANGED_STAND <= ICEHOWL_SPREAD_RANGED_MAX,
              "icehowl ranged sit in the breath spread's band");
static_assert(JARAXXUS_ADD_TANK_STAND > STAGING_DUTY_STAND, "his main tank stands nearest");
static_assert(JARAXXUS_STACK_AHEAD - JARAXXUS_STACK_RADIUS >= JARAXXUS_CLEARANCE, "jaraxxus release margin");
static_assert(ANUBARAK_HEROIC_MELEE_STAND >= PROXIMITY_TANK_CLEARANCE + STAGING_RELEASE_MARGIN,
              "heroic anub'arak melee wait past the tanks and the release margin");

enum class StandRole : uint8
{
    Healer,
    Ranged,
    Melee
};

constexpr std::array<StandRole, 3> STAND_ROLES = {StandRole::Healer, StandRole::Ranged, StandRole::Melee};
constexpr std::array<char const*, STAND_ROLES.size()> ROLE_NAMES = {"healer", "ranged", "melee"};
constexpr std::array<char const*, 8> ARRIVAL_NAMES = {"none",     "gormok",    "worms", "icehowl",
                                                      "jaraxxus", "champions", "twins", "anubarak"};

struct DealtStand
{
    Position stand;
    char const* role = "none";
    bool duty = false;
    Position release;
    float clearance = 0.0f;
};

struct StagingHold
{
    Position raw;
    std::optional<Position> spot;
    bool parked = false;
};

struct StageNote
{
    ToCStagingBoss arrival = ToCStagingBoss::None;
    std::string label;
};

struct StagingState
{
    std::optional<uint32> readMs;
    ToCStagingBoss arrival = ToCStagingBoss::None;

    std::unordered_map<ObjectGuid, StageNote> stageNotes;
    ToCStagingBoss closedArrival = ToCStagingBoss::None;
    uint32 closedMs = 0;

    ObjectGuid barrett;
    std::optional<uint32> barrettSearchMs;
    ToCEncounter gossipSeenFor = ToCEncounter::None;

    ToCStagingBoss dealArrival = ToCStagingBoss::None;
    std::optional<uint32> dealMs;
    std::unordered_map<ObjectGuid, DealtStand> stands;

    std::unordered_map<ObjectGuid, StagingHold> holds;
};

RaidInstanceState<StagingState> stagingStates;

Point PointOf(Position const& position) { return {position.GetPositionX(), position.GetPositionY()}; }

Point Direction(Point from, Point to)
{
    float const length = Distance(from, to);
    if (length <= 0.0f)
        return {0.0f, 1.0f};

    return {(to.x - from.x) / length, (to.y - from.y) / length};
}

Point Along(Point from, Point direction, float yards, float degrees = 0.0f)
{
    float const c = std::cos(RaidRows::Radians(degrees));
    float const s = std::sin(RaidRows::Radians(degrees));
    return {from.x + (direction.x * c - direction.y * s) * yards, from.y + (direction.x * s + direction.y * c) * yards};
}

struct Layout
{
    PlayerbotAI* botAI;
    Player* bot;
    std::vector<Player*> bots;
    std::unordered_map<ObjectGuid, DealtStand>& stands;
    float z = ARENA_STAND_Z;
    std::vector<Position> slots;
    std::array<std::vector<std::size_t>, STAND_ROLES.size()> order;

    Position On(Point point) const { return Position(point.x, point.y, z); }

    void Duty(ObjectGuid guid, DealtStand const& dealt)
    {
        if (std::ranges::any_of(bots, [guid](Player* member) { return member->GetGUID() == guid; }))
            stands.try_emplace(guid, dealt);
    }

    void Duty(ObjectGuid guid, char const* role, Point stand) { Duty(guid, {On(stand), role, false, {}, 0.0f}); }

    void HoldRelease(Player* tank, char const* role, Point stand, Point release, float clearance)
    {
        if (tank)
            Duty(tank->GetGUID(), {On(stand), role, true, On(release), clearance});
    }

    void Slot(Point point, std::initializer_list<StandRole> roles)
    {
        if (z == ARENA_STAND_Z && Distance(point, PointOf(ARENA_CENTER)) > WORM_SPOT_FLOOR_RADIUS)
            return;

        for (StandRole role : roles)
            order[static_cast<std::size_t>(role)].push_back(slots.size());

        slots.push_back(On(point));
    }

    void Sort(StandRole role, std::function<float(Point)> const& key)
    {
        std::ranges::stable_sort(order[static_cast<std::size_t>(role)], {},
                                 [&](std::size_t slot) { return key(PointOf(slots[slot])); });
    }
};

std::vector<Point> HexLattice(Point origin, float step, Point centre, float radius)
{
    std::vector<Point> points;
    int32 const span = static_cast<int32>(std::ceil((Distance(origin, centre) + radius) / step)) * 2 + 1;
    float const rowHeight = step * std::sqrt(3.0f) / 2.0f;
    for (int32 j = -span; j <= span; ++j)
    {
        for (int32 i = -span; i <= span; ++i)
        {
            Point const point{origin.x + step * (static_cast<float>(i) + static_cast<float>(j) / 2.0f),
                              origin.y + rowHeight * static_cast<float>(j)};
            if (Distance(point, centre) <= radius + LATTICE_EPSILON)
                points.push_back(point);
        }
    }

    return points;
}

Player* Nth(std::vector<Player*> const& roster, std::size_t place)
{
    return place < roster.size() ? roster[place] : nullptr;
}

void LayoutGormok(Layout& layout)
{
    std::vector<Player*> const roster = GetBeastsTankRoster(layout.bot);
    Point const inward = Direction(LOC_GATE_FRONT, LOC_CENTER);
    layout.HoldRelease(Nth(roster, 0), "tank", Along(LOC_GATE_FRONT, inward, STAGING_DUTY_STAND),
                       LOC_GATE_FRONT, GORMOK_CLEARANCE);
    layout.HoldRelease(Nth(roster, 1), "swap", Along(LOC_GATE_FRONT, inward, GORMOK_SWAP_STAND),
                       LOC_GATE_FRONT, GORMOK_CLEARANCE);

    for (float side : {GORMOK_MELEE_DEG, -GORMOK_MELEE_DEG})
        layout.Slot(Along(LOC_GATE_FRONT, inward, GORMOK_CLEARANCE, side), {StandRole::Melee});

    for (RingSlot const& slot : GORMOK_CASTER_SLOTS)
        for (float sign : {1.0f, -1.0f})
            layout.Slot(Along(LOC_GATE_FRONT, inward, slot.radius, sign * slot.degrees),
                        {StandRole::Healer, StandRole::Ranged});
}

void LayoutWorms(Layout& layout)
{
    std::vector<Player*> const roster = GetBeastsTankRoster(layout.bot);
    Point const toDreadscale = Direction(LOC_ACIDMAW, LOC_DREADSCALE);
    Point const mobileStand = Along(LOC_DREADSCALE, toDreadscale, STAGING_DUTY_STAND);
    Point const stationaryStand = Along(LOC_ACIDMAW, toDreadscale, -STAGING_DUTY_STAND);
    layout.HoldRelease(Nth(roster, 0), "mobile", mobileStand, LOC_DREADSCALE, DREADSCALE_CLEARANCE);
    layout.HoldRelease(Nth(roster, 1), "stationary", stationaryStand, LOC_ACIDMAW, ACIDMAW_CLEARANCE);

    for (float side : WORM_STAGING_MELEE_DEG)
        layout.Slot(Along(LOC_DREADSCALE, toDreadscale, -DREADSCALE_CLEARANCE, side), {StandRole::Melee});

    float const spewClear = WormSpewHalfArc(layout.botAI) + WORM_SPEW_CLEAR_PAD;
    for (Point point : HexLattice(WORM_LATTICE_ORIGIN, WORM_LATTICE_STEP, LOC_DREADSCALE, WORM_CASTER_DREADSCALE_MAX))
    {
        float const away = Distance(point, LOC_DREADSCALE);
        if (Distance(point, LOC_ACIDMAW) < WORM_CASTER_ACIDMAW_MIN || away < WORM_CASTER_DREADSCALE_MIN)
            continue;

        float const along = ((point.x - LOC_DREADSCALE.x) * toDreadscale.x +
                             (point.y - LOC_DREADSCALE.y) * toDreadscale.y) / away;
        if (std::acos(std::clamp(along, -1.0f, 1.0f)) > spewClear)
            layout.Slot(point, {StandRole::Healer, StandRole::Ranged});
    }

    layout.Sort(StandRole::Healer, [=](Point slot)
                { return std::max(Distance(slot, mobileStand), Distance(slot, stationaryStand)); });
    layout.Sort(StandRole::Ranged, [](Point slot) { return Distance(slot, LOC_DREADSCALE); });
}

void LayoutIcehowl(Layout& layout)
{
    Point const toGate = Direction(LOC_CENTER, LOC_GATE_FRONT);
    layout.HoldRelease(Nth(GetBeastsTankRoster(layout.bot), 0), "tank",
                       Along(LOC_GATE_FRONT, toGate, STAGING_DUTY_STAND), LOC_GATE_FRONT, ICEHOWL_CLEARANCE);

    float const step = IcehowlBreathStepDeg(layout.bot);
    if (step <= 0.0f)
        return;

    std::vector<float> bearings = {0.0f};
    for (int32 k = 1; static_cast<float>(k) * step <= ICEHOWL_SPREAD_HALF_ARC_DEG + ICEHOWL_BEARING_EPSILON_DEG; ++k)
        bearings.insert(bearings.end(), {static_cast<float>(k) * step, -static_cast<float>(k) * step});

    auto const place = [&](float yards, float arc, StandRole role)
    {
        for (float bearing : bearings)
            if (std::fabs(bearing) <= arc + ICEHOWL_BEARING_EPSILON_DEG)
                layout.Slot(Along(LOC_GATE_FRONT, toGate, -yards, bearing), {role});
    };
    place(ICEHOWL_CLEARANCE, ICEHOWL_SPREAD_MELEE_ARC_DEG, StandRole::Melee);
    place(ICEHOWL_RANGED_STAND, ICEHOWL_RANGED_ARC_DEG, StandRole::Ranged);

    std::ranges::stable_sort(bearings, {}, [](float bearing)
                             { return std::fabs(std::fabs(bearing) - ICEHOWL_SPREAD_HEALER_BEARING_DEG); });
    place(ICEHOWL_HEALER_STAND, ICEHOWL_SPREAD_HALF_ARC_DEG, StandRole::Healer);
}

void LayoutJaraxxus(Layout& layout)
{
    InstanceScript* instance = layout.bot->GetInstanceScript();
    bool const intro = instance && instance->GetData(TOC_DATA_INSTANCE_PROGRESS) == TOC_PROGRESS_BEASTS_DEAD;
    Unit* jaraxxus = intro ? nullptr : GetJaraxxus(layout.botAI);
    Point const anchor = intro ? JARAXXUS_INTRO_SPOT : jaraxxus ? PointOf(jaraxxus->GetPosition()) : LOC_CENTER;
    Point const front{0.0f, 1.0f};

    auto const hold = [&](Player* tank, char const* role, float yards, float degrees)
    { layout.HoldRelease(tank, role, Along(anchor, front, yards, degrees), anchor, JARAXXUS_CLEARANCE); };
    for (Player* member : layout.bots)
    {
        if (PlayerbotAI::IsMainTank(member))
            hold(member, "tank", STAGING_DUTY_STAND, 0.0f);
        else if (PlayerbotAI::IsAssistTankOfIndex(member, 0, true))
            hold(member, "addtank0", JARAXXUS_ADD_TANK_STAND, 90.0f);
        else if (PlayerbotAI::IsAssistTankOfIndex(member, 1, true))
            hold(member, "addtank1", JARAXXUS_ADD_TANK_STAND, -90.0f);
    }

    for (float degrees : JARAXXUS_MELEE_DEGREES)
        layout.Slot(Along(anchor, front, -JARAXXUS_CLEARANCE, degrees), {StandRole::Melee});

    Point const stack = Along(anchor, front, JARAXXUS_STACK_AHEAD);
    for (Point point : HexLattice(stack, JARAXXUS_STACK_STEP, stack, JARAXXUS_STACK_RADIUS))
        layout.Slot(point, {StandRole::Healer, StandRole::Ranged});

    for (StandRole role : {StandRole::Healer, StandRole::Ranged})
        layout.Sort(role, [stack](Point slot) { return Distance(slot, stack); });
}

struct ChampionField
{
    std::vector<Point> landing;
    Point centroid;
    Point inward;

    explicit ChampionField(Player* bot)
    {
        InstanceScript* instance = bot->GetInstanceScript();
        bool const alliance = instance && instance->GetTeamIdInInstance() == TEAM_ALLIANCE;
        for (Point const& slot : FACTION_CHAMPION_LANDING)
        {
            landing.push_back({alliance ? slot.x : 2.0f * LOC_CENTER.x - slot.x, slot.y});
            centroid.x += landing.back().x;
            centroid.y += landing.back().y;
        }
        centroid.x /= static_cast<float>(landing.size());
        centroid.y /= static_cast<float>(landing.size());
        inward = Direction(centroid, PointOf(ARENA_CENTER));
    }

    Point TankStand(float side = 0.0f) const
    {
        Point const base = Along(centroid, inward, side, 90.0f);
        for (float yards = 0.0f; yards < CHAMPION_TANK_SEARCH_MAX; yards += TANK_CLEARANCE_STEP)
        {
            Point const stand = Along(base, inward, yards);
            if (std::ranges::all_of(landing, [stand](Point slot)
                                    { return Distance(stand, slot) >= PROXIMITY_TANK_CLEARANCE; }))
                return stand;
        }

        return Along(base, inward, CHAMPION_TANK_SEARCH_MAX);
    }

    Point ChainPost(std::size_t post, bool tank) const
    {
        if (post == 0)
            return tank ? TankStand() : Along(TankStand(), inward, CHAMPION_TANK_LEAD);

        return Along(centroid, inward, post == 1 ? CHAMPION_GRIP_POST : CHAMPION_LAST_POST);
    }

    bool InGripLane(Point slot) const
    {
        float const along = (slot.x - centroid.x) * inward.x + (slot.y - centroid.y) * inward.y;
        if (along < 0.0f)
            return Distance(slot, centroid) < CHAMPION_GRIP_LANE;
        if (along > CHAMPION_LAST_POST)
            return Distance(slot, Along(centroid, inward, CHAMPION_LAST_POST)) < CHAMPION_GRIP_LANE;

        return std::fabs((slot.x - centroid.x) * inward.y - (slot.y - centroid.y) * inward.x) < CHAMPION_GRIP_LANE;
    }
};

float ChampionSideOffset(std::size_t index)
{
    float const steps = static_cast<float>((index + 1) / 2);
    return (index % 2 ? steps : -steps) * CHAMPION_SIDE_STEP;
}

void LayoutChampions(Layout& layout)
{
    ChampionField const field(layout.bot);

    std::vector<FactionChampionsGripChain::Dk> dks;
    for (Player* member : layout.bots)
        if (member->getClass() == CLASS_DEATH_KNIGHT && member->HasSpell(SPELL_DEATH_GRIP))
            dks.push_back({member->GetGUID().GetRawValue(), PlayerbotAI::IsTank(member)});

    std::vector<uint64> const links = FactionChampionsGripChain::OrderLinks(dks);
    std::vector<Point> tankStands;
    std::size_t spares = 0;
    for (Player* member : layout.bots)
    {
        std::size_t const post = std::ranges::find(links, member->GetGUID().GetRawValue()) - links.begin();
        bool const linked = post < links.size();
        bool const tank = PlayerbotAI::IsTank(member);
        if (tank && (!linked || post == 0))
        {
            tankStands.push_back(field.TankStand(ChampionSideOffset(tankStands.size())));
            layout.HoldRelease(member, "tank", tankStands.back(), field.centroid, 0.0f);
        }
        else if (linked)
        {
            Point const stand = post < FactionChampionsGripChain::MAX_LINKS
                                    ? field.ChainPost(post, tank)
                                    : Along(field.ChainPost(1, tank), field.inward, ChampionSideOffset(++spares), 90.0f);
            layout.Duty(member->GetGUID(), "grip", stand);
        }
    }

    std::vector<std::pair<Point, float>> keepOff;
    for (Point slot : field.landing)
    {
        float yards = CHAMPION_CLEARANCE;
        auto const toSlot = [slot](Point stand) { return Distance(stand, slot); };
        if (!tankStands.empty())
            yards = std::max(yards, toSlot(std::ranges::min(tankStands, {}, toSlot)) + CHAMPION_TANK_LEAD);
        keepOff.emplace_back(slot, yards);
    }

    Point const centre = PointOf(ARENA_CENTER);
    for (Point point : HexLattice(centre, CHAMPION_LATTICE_STEP, centre, WORM_SPOT_FLOOR_RADIUS))
        if (std::ranges::all_of(keepOff, [point](auto const& slot)
                                { return Distance(point, slot.first) >= slot.second; }))
            layout.Slot(point, {StandRole::Healer, StandRole::Ranged, StandRole::Melee});

    Point const front = tankStands.empty() ? field.TankStand() : tankStands.front();
    Point const healAnchor = Along(front, field.inward, CHAMPION_HEAL_BEHIND);
    auto const penalty = [&field](Point slot) { return field.InGripLane(slot) ? CHAMPION_LANE_PENALTY : 0.0f; };
    layout.Sort(StandRole::Healer, [&](Point slot) { return Distance(slot, healAnchor) + penalty(slot); });
    layout.Sort(StandRole::Ranged, [&](Point slot) { return -Distance(slot, field.centroid) + penalty(slot); });
    layout.Sort(StandRole::Melee, [&](Point slot) { return Distance(slot, field.centroid); });
}

void LayoutTwins(Layout& layout)
{
    if (!TwinValkyrArrived(layout.botAI))
        return;

    for (Player* member : layout.bots)
    {
        TwinStand const& stand = GetTwinCampStand(member);
        if (stand.role != TwinStandRole::None)
            layout.Duty(member->GetGUID(), {stand.spot, stand.label, false, {}, 0.0f});
    }
}

void LayoutAnubarak(Layout& layout)
{
    Point const centre = PointOf(ANUBARAK_ROOM_CENTER);
    auto const clearOfHim = [centre](Position const& stand)
    {
        Point const point = PointOf(stand);
        Point const inward = Direction(point, centre);
        int32 const steps = static_cast<int32>(Distance(point, centre) / TANK_CLEARANCE_STEP);
        for (int32 step = 0; step < steps; ++step)
        {
            Point const clear = Along(point, inward, static_cast<float>(step) * TANK_CLEARANCE_STEP);
            if (Distance(clear, LOC_ANUBARAK) >= PROXIMITY_TANK_CLEARANCE)
                return clear;
        }

        return centre;
    };

    AnubarakPrepullTanks const tanks = GetAnubarakPrepullTanks(layout.bot);
    layout.Duty(tanks.pickup, "pickup", clearOfHim(GetAnubarakPickupStand(layout.bot)));
    for (uint8 side = 0; side < 2; ++side)
        if (!tanks.side[side].IsEmpty())
            layout.Duty(tanks.side[side], side ? "side1" : "side0",
                        clearOfHim(GetAnubarakPrepullSideStand(layout.bot, side)));

    auto const melee = [&layout](Point from, Point direction, float yards, auto const& bearings)
    {
        for (float degrees : bearings)
            layout.Slot(Along(from, direction, yards, degrees), {StandRole::Melee});
    };
    auto const casters = [&layout](Point from, Point direction, auto const& ring)
    {
        for (RingSlot const& slot : ring)
            layout.Slot(Along(from, direction, slot.radius, slot.degrees), {StandRole::Healer, StandRole::Ranged});
    };
    if (layout.bot->GetMap()->IsHeroic())
    {
        Point const inward = Direction(LOC_ANUBARAK, centre);
        melee(LOC_ANUBARAK, inward, ANUBARAK_HEROIC_MELEE_STAND, ANUBARAK_HEROIC_MELEE_DEGREES);
        casters(LOC_ANUBARAK, inward, ANUBARAK_HEROIC_CASTER_SLOTS);
        return;
    }

    melee(centre, {-1.0f, 0.0f}, ANUBARAK_MELEE_STAND, ANUBARAK_MELEE_DEGREES);
    casters(centre, {1.0f, 0.0f}, ANUBARAK_CASTER_SLOTS);
}

constexpr std::array<void (*)(Layout&), ARRIVAL_NAMES.size()> LAYOUTS = {
    nullptr, &LayoutGormok, &LayoutWorms, &LayoutIcehowl, &LayoutJaraxxus, &LayoutChampions, &LayoutTwins,
    &LayoutAnubarak};

std::size_t RoleOf(Player* member)
{
    if (PlayerbotAI::IsHeal(member))
        return static_cast<std::size_t>(StandRole::Healer);

    return static_cast<std::size_t>(PlayerbotAI::IsRangedDps(member) ? StandRole::Ranged : StandRole::Melee);
}

bool FightingSomething(Player* bot)
{
    CombatManager const& combat = bot->GetCombatManager();
    auto const fights = [bot](auto const& entry) { return !entry.second->IsSuppressedFor(bot); };
    return std::ranges::any_of(combat.GetPvPCombatRefs(), fights) ||
           std::ranges::any_of(combat.GetPvECombatRefs(),
                               [&](auto const& entry)
                               {
                                   Unit* other = entry.second->GetOther(bot);
                                   return fights(entry) && other->IsAlive() &&
                                          !other->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) &&
                                          !other->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                               });
}

std::vector<Player*> StagingBots(Player* bot)
{
    std::vector<Player*> bots = bot->GetGroup() ? RaidRows::Raiders(bot) : std::vector<Player*>{bot};
    std::erase_if(bots,
                  [bot](Player* member)
                  {
                      return !member->IsInWorld() || !member->IsAlive() ||
                             member->GetMapId() != TRIAL_OF_THE_CRUSADER_MAP_ID ||
                             member->GetInstanceId() != bot->GetInstanceId() || !GET_PLAYERBOT_AI(member);
                  });
    std::ranges::sort(bots, {}, [](Player* member) { return member->GetGUID().GetRawValue(); });
    return bots;
}

void Deal(PlayerbotAI* botAI, StagingState& state, ToCStagingBoss arrival, uint32 now)
{
    state.dealArrival = arrival;
    state.dealMs = now;
    state.stands.clear();

    Player* bot = botAI->GetBot();
    float const z = arrival == ToCStagingBoss::Anubarak ? ANUBARAK_STAND_Z : ARENA_STAND_Z;
    Layout layout{botAI, bot, StagingBots(bot), state.stands, z, {}, {}};
    LAYOUTS[static_cast<std::size_t>(arrival)](layout);

    std::vector<uint32> taken(layout.slots.size(), 0);
    for (std::size_t role = 0; role < layout.order.size(); ++role)
    {
        std::vector<std::size_t> const& order = layout.order[role];
        for (Player* member : layout.bots)
        {
            if (order.empty() || state.stands.contains(member->GetGUID()) || RoleOf(member) != role)
                continue;

            std::size_t const slot = std::ranges::min(order, {}, [&taken](std::size_t index) { return taken[index]; });
            ++taken[slot];
            state.stands[member->GetGUID()] = {layout.slots[slot], ROLE_NAMES[role], false, {}, 0.0f};
        }
    }
}

StagingState* StateFor(Player* bot)
{
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != TRIAL_OF_THE_CRUSADER_MAP_ID || !bot->GetInstanceId())
        return nullptr;

    return &stagingStates.For(bot->GetInstanceId());
}

Creature* FindBarrett(Player* bot, StagingState& state, uint32 now)
{
    if (!state.barrett.IsEmpty())
    {
        if (Creature* barrett = bot->GetMap()->GetCreature(state.barrett))
            return barrett;
    }
    else if (state.barrettSearchMs && getMSTimeDiff(*state.barrettSearchMs, now) < BARRETT_SEARCH_MS)
        return nullptr;

    state.barrettSearchMs = now;
    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, BARRETT_ENTRIES, BARRETT_SEARCH_RADIUS);
    auto const living = std::ranges::find_if(found, [](Creature* creature) { return creature->IsAlive(); });
    Creature* barrett = living != found.end() ? *living : nullptr;
    state.barrett = barrett ? barrett->GetGUID() : ObjectGuid::Empty;
    return barrett;
}

ToCStagingBoss NextBeast(Map* map, InstanceScript* instance)
{
    auto const beast = [&](uint32 type) -> Creature*
    {
        ObjectGuid const guid = instance->GetGuidData(type);
        return guid.IsEmpty() ? nullptr : map->GetCreature(guid);
    };

    if (beast(TOC_DATA_ICEHOWL))
        return ToCStagingBoss::Icehowl;

    Creature* const dreadscale = beast(TOC_DATA_DREADSCALE);
    Creature* const acidmaw = beast(TOC_DATA_ACIDMAW);
    if (dreadscale || acidmaw)
        return (dreadscale && dreadscale->IsAlive()) || (acidmaw && acidmaw->IsAlive()) ? ToCStagingBoss::Worms
                                                                                        : ToCStagingBoss::Icehowl;

    Creature* const gormok = beast(TOC_DATA_GORMOK);
    return gormok && !gormok->IsAlive() ? ToCStagingBoss::Worms : ToCStagingBoss::Gormok;
}

ToCStagingBoss ReadArrival(PlayerbotAI* botAI, StagingState& state, uint32 now)
{
    Player* bot = botAI->GetBot();
    InstanceScript* instance = bot->GetInstanceScript();
    if (!instance)
        return ToCStagingBoss::None;

    uint32 const stage = instance->GetData(TOC_DATA_INSTANCE_PROGRESS);
    bool const nothingLive = ToCLiveEncounter(botAI) == ToCEncounter::None;
    if (stage == TOC_PROGRESS_ANUB_ARAK)
        return nothingLive ? ToCStagingBoss::Anubarak : ToCStagingBoss::None;

    ToCEncounter const encounter = ToCEncounterOfStage(stage);
    Creature* barrett = FindBarrett(bot, state, now);
    bool const gossip = barrett && barrett->IsAlive() && barrett->HasNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    if (gossip)
        state.gossipSeenFor = encounter;

    bool const retry = stage == TOC_PROGRESS_JARAXXUS_INTRO_DONE;
    if (!nothingLive || (!retry && (gossip || state.gossipSeenFor != encounter)))
        return ToCStagingBoss::None;

    switch (encounter)
    {
        case ToCEncounter::NorthrendBeasts:
            return NextBeast(bot->GetMap(), instance);
        case ToCEncounter::Jaraxxus:
            return ToCStagingBoss::Jaraxxus;
        case ToCEncounter::FactionChampions:
            return ToCStagingBoss::Champions;
        case ToCEncounter::TwinValkyr:
            return ToCStagingBoss::Twins;
        default:
            return ToCStagingBoss::None;
    }
}

bool InArrivalRoom(Player* player, ToCStagingBoss arrival)
{
    if (arrival == ToCStagingBoss::Anubarak)
        return player->GetPositionX() > ANUBARAK_ROOM_MIN_X && player->GetPositionZ() < ANUBARAK_ROOM_MAX_Z;

    return player->GetExactDist2d(ARENA_CENTER) <= ARENA_ROOM_RADIUS && player->GetPositionZ() > ARENA_ROOM_MIN_Z;
}

DealtStand const* DealtFor(PlayerbotAI* botAI, StagingState& state, ToCStagingBoss arrival)
{
    uint32 const now = getMSTime();
    if (!state.dealMs || state.dealArrival != arrival || getMSTimeDiff(*state.dealMs, now) >= STAGING_DEAL_MS)
        Deal(botAI, state, arrival, now);

    auto const itr = state.stands.find(botAI->GetBot()->GetGUID());
    return itr == state.stands.end() ? nullptr : &itr->second;
}

bool HasOtherWork(PlayerbotAI* botAI, ToCStagingBoss arrival)
{
    if (arrival == ToCStagingBoss::Champions)
        return FactionChampionsChainGripDue(botAI);

    return arrival == ToCStagingBoss::Twins && TwinValkyrMustSwapEssence(botAI, false) &&
           GetEssencePortal(botAI->GetBot(), GetWantedEssence(botAI).colour);
}

bool HumanInsideRelease(Player* bot, DealtStand const& dealt, Position const& spot)
{
    if (!dealt.duty)
        return false;

    float const radius = std::max(dealt.clearance, spot.GetExactDist2d(dealt.release));
    return std::ranges::any_of(RaidRows::LivingRaiders(bot), [&](Player* member)
                               { return IsRealPlayer(member) && member->GetExactDist2d(dealt.release) < radius; });
}

void NoteStage(Player* bot, StagingState& state, ToCStagingBoss arrival, DealtStand const* dealt, Position const& spot)
{
    std::string label = "none";
    if (dealt)
    {
        label = std::string(ARRIVAL_NAMES[static_cast<std::size_t>(arrival)]) + "." + dealt->role + " " +
                RaidObs::DescribeDerived(spot);
        if (HumanInsideRelease(bot, *dealt, spot))
            label += " human";
    }

    state.stageNotes[bot->GetGUID()] = {arrival, label};
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "toc.stage", label);
}

void NoteClosedArrival(Player* bot, StagingState& state)
{
    if (state.closedArrival == ToCStagingBoss::None)
        return;

    if (getMSTimeDiff(state.closedMs, getMSTime()) > STAGING_NOTE_TAIL_MS)
    {
        std::erase_if(state.stageNotes, [&](auto const& note) { return note.second.arrival == state.closedArrival; });
        state.closedArrival = ToCStagingBoss::None;
        return;
    }

    if (!RaidObs::Active())
        return;

    for (auto const& [guid, stageNote] : state.stageNotes)
        if (stageNote.arrival == state.closedArrival)
            if (Player* member = ObjectAccessor::GetPlayer(*bot, guid))
                RaidObs::NoteDerived(member, "toc.stage", stageNote.label);
}

ToCStagingRead ReadStand(PlayerbotAI* botAI, bool note)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    StagingState* state = StateFor(bot);
    if (!state)
        return {};

    ToCStagingBoss const arrival = GetToCStagingBoss(botAI);
    if (note)
        NoteClosedArrival(bot, *state);

    DealtStand const* dealt = arrival != ToCStagingBoss::None ? DealtFor(botAI, *state, arrival) : nullptr;
    if (!dealt || HasOtherWork(botAI, arrival))
    {
        state->holds.erase(bot->GetGUID());
        if (note && arrival != ToCStagingBoss::None)
            NoteStage(bot, *state, arrival, nullptr, Position());

        return {};
    }

    StagingHold& hold = state->holds[bot->GetGUID()];
    Position const stand = PushOutOfSlimePools(botAI, dealt->stand);
    if (!hold.spot || hold.raw.GetExactDist2d(stand) > STAGING_STAND_MOVED)
    {
        Position const floor = EncounterHelpers::ValidateFloorPoint(bot, stand);
        hold = {stand, floor.GetExactDist(stand) <= STAGING_FLOOR_TOLERANCE ? floor : stand, false};
    }

    bool const parked = bot->GetExactDist2d(*hold.spot) <= (hold.parked ? STAGING_UNPARK : STAGING_PARK);
    if (note)
        NoteStage(bot, *state, arrival, dealt, *hold.spot);

    return {true, !parked, dealt->duty, *hold.spot};
}
}

Position GetFactionChampionsLandingCentre(Player* bot)
{
    Point const centre = ChampionField(bot).centroid;
    return Position(centre.x, centre.y, ARENA_STAND_Z);
}

Position GetFactionChampionsChainPost(Player* bot, uint32 post, bool tank)
{
    Point const stand = ChampionField(bot).ChainPost(post, tank);
    return Position(stand.x, stand.y, ARENA_STAND_Z);
}

ToCStagingBoss GetToCStagedArrival(PlayerbotAI* botAI)
{
    StagingState* state = StateFor(botAI ? botAI->GetBot() : nullptr);
    if (!state)
        return ToCStagingBoss::None;

    uint32 const now = getMSTime();
    if (state->readMs == now)
        return state->arrival;

    ToCStagingBoss const previous = state->arrival;
    state->readMs = now;
    state->arrival = ReadArrival(botAI, *state, now);
    if (previous != ToCStagingBoss::None && state->arrival != previous)
    {
        state->closedArrival = previous;
        state->closedMs = now;
    }

    return state->arrival;
}

ToCStagingBoss GetToCStagingBoss(PlayerbotAI* botAI)
{
    ToCStagingBoss const arrival = GetToCStagedArrival(botAI);
    if (arrival == ToCStagingBoss::None)
        return arrival;

    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || FightingSomething(bot) || !InArrivalRoom(bot, arrival))
        return ToCStagingBoss::None;

    Player* leader = GetRaidLeaderOnInstance(botAI);
    return leader && InArrivalRoom(leader, arrival) ? arrival : ToCStagingBoss::None;
}

ToCStagingRead GetToCStagingRead(PlayerbotAI* botAI) { return ReadStand(botAI, true); }

void UpdateToCStagingPark(PlayerbotAI* botAI)
{
    ToCStagingRead const read = ReadStand(botAI, false);
    if (read.held)
        StateFor(botAI->GetBot())->holds[botAI->GetBot()->GetGUID()].parked = !read.walk;
}

bool IsToCStagingHeld(PlayerbotAI* botAI) { return ReadStand(botAI, false).held; }

bool IsToCStagingRestHeld(PlayerbotAI* botAI)
{
    ToCStagingRead const read = ReadStand(botAI, false);
    return read.held && (read.walk || read.duty);
}

}
