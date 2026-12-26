/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrCamp.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "Group.h"
#include "RaidObs.h"
#include "TwinValkyrEssence.h"
#include "TwinValkyrState.h"
#include "TwinValkyrTankStep.h"
#include "TwinValkyrTanks.h"
#include "TwinValkyrWalks.h"

namespace ToCTwinValkyr
{
namespace
{
Position const LIGHT_CAMP_PORTAL{586.2006f, 162.1455f, 394.6261f};
Position const DARK_CAMP_PORTAL{586.0602f, 117.5148f, 394.3140f};
Position const STAGING_SOAK_PORTAL{541.0211f, 117.2629f, 395.3148f};
constexpr float CAMP_Z = 394.6f;
constexpr float STAGING_SOAK_IN = 7.0f;
constexpr float STAGING_SOAK_SIDE = -3.0f;
constexpr float STAGING_SOAK_SPACING = 3.0f;
constexpr float TWIN_STACK_IN = 4.0f;
constexpr float TANK_SIDE = 2.5f;
constexpr float SOAK_ARC_DEGREES = 240.0f;
constexpr float SOAK_WALL_OUT = 18.0f;
constexpr float SOAK_WALL_SIDE = 10.0f;
constexpr std::size_t SOAKERS_25 = 4;
constexpr std::size_t SOAKERS_10 = 2;
constexpr uint32 STAND_DEAL_MS = 1000;

struct CampFrame
{
    Point at;
    Point in;
    Point across;

    Position Spot(float along, float side) const
    {
        return Position(at.x + in.x * along + across.x * side, at.y + in.y * along + across.y * side, CAMP_Z);
    }
};

CampFrame FrameAt(Position const& portal)
{
    Point const at = Flat(portal);
    float const span = std::max(Distance(at, Flat(ARENA_CENTER)), 1.0f);
    Point const in{(ARENA_CENTER.GetPositionX() - at.x) / span, (ARENA_CENTER.GetPositionY() - at.y) / span};
    return {at, in, in.x >= 0.0f ? Point{-in.y, in.x} : Point{in.y, -in.x}};
}

CampFrame FrameOf(TwinCamp camp) { return FrameAt(camp == TwinCamp::Light ? LIGHT_CAMP_PORTAL : DARK_CAMP_PORTAL); }

float TankLane(TwinFight const& fight, TwinColour twin)
{
    if (fight.tanks.size() == 1)
        return 0.0f;

    return twin == TwinColour::Light ? TANK_SIDE : -TANK_SIDE;
}

Position SoakSpot(TwinCamp camp, std::size_t index, std::size_t count)
{
    float const place = static_cast<float>(index);
    if (camp == TwinCamp::Staging)
        return FrameAt(STAGING_SOAK_PORTAL)
            .Spot(STAGING_SOAK_IN, STAGING_SOAK_SIDE + STAGING_SOAK_SPACING *
                                                           (place - (static_cast<float>(count) - 1.0f) / 2.0f));

    if (count > 1 && index + 1 == count)
        return FrameOf(camp).Spot(TWIN_STACK_IN - SOAK_WALL_OUT,
                                  camp == TwinCamp::Light ? SOAK_WALL_SIDE : -SOAK_WALL_SIDE);

    float const ring = static_cast<float>(count > 1 ? count - 1 : count);
    float const angle = Radians(-SOAK_ARC_DEGREES / 2.0f + SOAK_ARC_DEGREES * (place + 0.5f) / ring);
    return FrameOf(camp).Spot(TWIN_STACK_IN + TwinValkyrSoakPlanner::TWIN_SOAK_RING * std::cos(angle),
                              TwinValkyrSoakPlanner::TWIN_SOAK_RING * std::sin(angle));
}

std::vector<Player*> CampBots(Player* bot)
{
    if (!bot->GetGroup())
        return {bot};

    std::vector<Player*> bots = Raiders(bot);
    std::erase_if(bots, [bot](Player* member) { return !member->IsInMap(bot) || !AiOf(member); });
    std::ranges::sort(bots, {}, [](Player* member) { return member->GetGUID().GetRawValue(); });
    return bots;
}

int32 SoakRank(Player* member)
{
    uint8 const playerClass = member->getClass();
    return playerClass == CLASS_HUNTER ? 0 : playerClass == CLASS_PRIEST ? 1 : 2;
}

GuidVector PickSoakers(std::vector<Player*> bots, GuidVector const& tanks, std::size_t wanted)
{
    std::erase_if(bots,
                  [&](Player* member)
                  {
                      return !member->IsAlive() || std::ranges::find(tanks, member->GetGUID()) != tanks.end() ||
                             IsToCTank(member) || PlayerbotAI::IsHeal(member) || !PlayerbotAI::IsRangedDps(member);
                  });
    std::ranges::stable_sort(bots, {}, &SoakRank);
    GuidVector soakers;
    for (std::size_t i = 0; i < std::min(wanted, bots.size()); ++i)
        soakers.push_back(bots[i]->GetGUID());

    return soakers;
}

std::string DescribeStand(TwinStand const& stand)
{
    if (stand.role == TwinStandRole::None)
        return "none";

    constexpr std::array<char const*, 4> ROLE_NAMES = {"none", "tank", "stack", "soak"};
    char note[48];
    std::snprintf(note, sizeof(note), "%s:%.1f,%.1f", ROLE_NAMES[static_cast<std::size_t>(stand.role)],
                  stand.spot.GetPositionX(), stand.spot.GetPositionY());
    return note;
}
}

TwinCamp CampFor(TwinColour raid) { return raid == TwinColour::Light ? TwinCamp::Dark : TwinCamp::Light; }

TwinColour SoakColourOf(TwinPull const& pull)
{
    if (pull.camp == TwinCamp::Staging)
        return OtherColour(pull.raid);

    return pull.camp == TwinCamp::Light ? TwinColour::Light : TwinColour::Dark;
}

Position CampStackSpot(TwinCamp camp) { return FrameOf(camp).Spot(TWIN_STACK_IN, 0.0f); }

Position TankSpot(TwinFight const& fight, TwinColour twin, float along)
{
    return FrameOf(fight.pull.camp).Spot(along, TankLane(fight, twin));
}

Position TankStepSpot(TwinFight const& fight, Unit* twin, uint32 misses)
{
    CampFrame const frame = FrameOf(fight.pull.camp);
    Point const off{twin->GetPositionX() - frame.at.x, twin->GetPositionY() - frame.at.y};
    Point const parked{off.x * frame.in.x + off.y * frame.in.y, off.x * frame.across.x + off.y * frame.across.y};
    float const lane = TankLane(fight, TwinColourOf(twin));
    return frame.Spot(TwinValkyrTankStep::StepAlong(parked, lane, TWIN_STACK_IN, TWIN_STACK_MELEE_REACH, misses), lane);
}

void DealStands(TwinFight& fight, Player* bot, uint32 now)
{
    ObjectGuid const group = ToCGroupGuid(bot);
    TwinCamp const camp = fight.pull.camp;
    if (fight.dealt && fight.dealtGroup == group && fight.dealtCamp == camp &&
        getMSTimeDiff(fight.dealtMs, now) < STAND_DEAL_MS)
        return;

    fight.dealt = true;
    fight.dealtMs = now;
    fight.dealtGroup = group;
    fight.dealtCamp = camp;
    fight.stands.clear();

    std::vector<Player*> const bots = CampBots(bot);
    fight.soakers = PickSoakers(bots, fight.tanks, bot->GetMap()->Is25ManRaid() ? SOAKERS_25 : SOAKERS_10);
    for (Player* member : bots)
    {
        ObjectGuid const guid = member->GetGUID();
        std::size_t const soaker = std::ranges::find(fight.soakers, guid) - fight.soakers.begin();
        TwinStand& stand = fight.stands[guid];
        if (std::ranges::find(fight.tanks, guid) != fight.tanks.end())
        {
            TwinColour const twin = guid == fight.tanks[0] ? TwinColour::Light : TwinColour::Dark;
            stand = {TwinStandRole::Tank,
                     fight.tanks.size() == 1      ? "both"
                     : twin == TwinColour::Light ? "fjola"
                                                 : "eydis",
                     TankSpot(fight, twin)};
        }
        else if (soaker < fight.soakers.size())
        {
            stand = {TwinStandRole::Soak, "soak", SoakSpot(camp, soaker, fight.soakers.size())};
        }
        else
        {
            stand = {TwinStandRole::Stack, "stack", CampStackSpot(camp)};
        }
    }
}

TwinStand const& GetTwinCampStand(Player* bot)
{
    TwinView const& view = ViewOf(bot);
    if (RaidObs::Active() && view.fight->valid)
        RaidObs::NoteDerived(bot, "tv.stand", DescribeStand(view.stand));

    return view.stand;
}

bool HoldsCamp(Player* bot)
{
    if (GetTwinCampStand(bot).role == TwinStandRole::None)
        return false;

    TwinView const& view = ViewOf(bot);
    if (!view.fight->pull.engaged &&
        (view.role == TwinTankRole::None || std::ranges::none_of(view.twins, &IsTwinAttackable)))
        return false;

    return std::ranges::none_of(
        view.twins, [bot](Creature* twin) { return twin && IsTwinTank(bot, twin) && FetchDue(bot, twin); });
}

bool ParkedWalkDue(bool& parked, float distance)
{
    if (distance <= TWIN_STAND_PARK)
        parked = true;
    else if (distance > TWIN_STAND_UNPARK)
        parked = false;

    return !parked;
}

bool StandWalkDue(Player* bot)
{
    TwinView const& view = ViewOf(bot);
    TwinFight const& fight = *view.fight;
    if (!fight.pull.engaged || !bot->IsAlive() || view.role != TwinTankRole::None ||
        GetTwinCampStand(bot).role == TwinStandRole::None || ClickDue(bot, WantOf(bot)))
        return false;

    if (fight.vortex != TwinColour::None && view.held == fight.vortex && view.held != BaseWantOf(bot).colour)
        return false;

    return !NextPortalOf(bot).portal && !fight.soakSpots.contains(bot->GetGUID()) &&
           ParkedWalkDue(MineOf(bot).standParked, bot->GetExactDist2d(view.stand.spot));
}

bool WalkToStand(RaidWalkAction& walk, Player* bot)
{
    TwinStand const& stand = GetTwinCampStand(bot);
    if (stand.role == TwinStandRole::None)
        return false;

    Position const spot = CampFloor(bot, stand.spot);
    if (bot->GetExactDist2d(spot) <= TWIN_STAND_PARK)
        return false;

    std::optional<bool> const waits =
        WaitFor(bot, spot, TwinEssenceReason::None, TwinColour::None, MineOf(bot).standWait);
    return waits ? *waits : GoTo(walk, bot, spot, {.priority = MovementPriority::MOVEMENT_COMBAT, .exact = true});
}
}
