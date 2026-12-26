/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrTanks.h"

#include <algorithm>

#include "AiObjectContext.h"
#include "EncounterHelpers.h"
#include "Group.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "RaidObs.h"
#include "RaidPrePull.h"
#include "TwinValkyrCamp.h"
#include "TwinValkyrOrbs.h"
#include "TwinValkyrState.h"
#include "TwinValkyrTankStep.h"
#include "TwinValkyrWalks.h"

namespace ToCTwinValkyr
{
namespace
{
constexpr float TAUNT_RANGE = 30.0f;
constexpr float FETCH_STOP = 25.0f;
constexpr uint32 FETCH_STALL_MS = 2000;
constexpr float LEAD_TRIGGER = 7.5f;
constexpr uint32 PARK_SETTLE_MS = 3000;
constexpr uint32 OUT_SETTLE_MS = 500;
constexpr uint32 STEP_WAIT_MS = 600;
constexpr uint32 STEP_CAP_MS = 5000;
constexpr uint32 STEP_PAUSE_MS = 3000;
constexpr uint32 STEP_GIVE_UP_MS = 15000;
constexpr uint32 STEP_MISSES = 3;

bool CountCalled(Player* bot)
{
    std::optional<RaidPrePullClock> const clock = GetRaidPrePullClock(bot);
    if (!clock)
        return false;

    std::optional<int32> leadMs;
    for (Creature* twin : ViewOf(bot).twins)
    {
        Player* tank = GetTwinTank(bot, twin);
        if (!tank || !AiOf(tank))
            continue;

        float const reach = TAUNT_RANGE + twin->GetCombatReach() + tank->GetCombatReach();
        int32 const departMs =
            RaidPrePullSchedule::DepartMs(tank->GetExactDist2d(twin), reach, tank->GetSpeed(MOVE_RUN));
        leadMs = leadMs ? std::min(*leadMs, departMs) : departMs;
    }

    return leadMs && clock->untilZeroMs <= *leadMs;
}

bool PullCalled(Player* bot)
{
    if (CountCalled(bot))
        return true;

    TwinFight const& fight = FightOf(bot);
    return std::ranges::any_of(
        fight.tanks,
        [&](ObjectGuid guid)
        {
            Player* tank = ObjectAccessor::GetPlayer(*bot, guid);
            PlayerbotAI* tankAI = tank ? AiOf(tank) : nullptr;
            ObjectGuid const target =
                tankAI ? tankAI->GetAiObjectContext()->GetValue<ObjectGuid>("pull target")->Get() : ObjectGuid::Empty;
            return target && std::ranges::find(fight.twins, target) != fight.twins.end();
        });
}

bool StepOpen(Player* bot, Unit* twin)
{
    TwinFight const& fight = FightOf(bot);
    if (!fight.pull.engaged || twin->GetVictim() != bot || fight.pull.camp != CampFor(fight.pull.raid) ||
        fight.pact != TwinColour::None || fight.shield != TwinColour::None)
        return false;

    return fight.vortex == TwinColour::None || (fight.tanks.size() > 1 && fight.vortex != TwinColourOf(twin));
}

struct TankWalker
{
    ToCTankAction& tank;
    Player* bot;
    Unit* twin;
    TwinTankWalk& walk;
    TwinFight const& fight = FightOf(bot);
    TwinColour colour = TwinColourOf(twin);
    uint32 now = getMSTime();

    float To(Position const& spot) const { return bot->GetExactDist2d(spot); }
    bool Settled() const { return twin->movespline->Finalized(); }
    bool OffTheStack() const
    {
        return twin->GetExactDist2d(CampStackSpot(fight.pull.camp)) > TWIN_STACK_MELEE_REACH;
    }

    Position HomeAt(Position const& spot) const
    {
        Point const home = TwinValkyrTankStep::HomeOf(Flat(spot), At(twin));
        return CampFloor(bot, Position(home.x, home.y, spot.GetPositionZ()));
    }

    bool Facing(Position const& to) const
    {
        Point const from = At(bot);
        bool const behind = (to.GetPositionX() - from.x) * (twin->GetPositionX() - from.x) +
                                (to.GetPositionY() - from.y) * (twin->GetPositionY() - from.y) <
                            0.0f;
        return GoTo(tank, bot, to, {.priority = MovementPriority::MOVEMENT_COMBAT,
                                    .exact = true,
                                    .backwards = twin->GetVictim() == bot && behind});
    }

    bool Fetch() const
    {
        walk.homing = false;
        walk.stepping = false;
        walk.homeward = false;
        Position const spot = TankSpot(fight, colour);
        if (To(*twin) <= FETCH_STOP || twin->GetExactDist2d(spot) <= 0.0f)
            return false;

        Point const to = Ahead(At(twin), Bearing(At(twin), Flat(spot)), FETCH_STOP);
        float const ground = bot->GetMapWaterOrGroundLevel(to.x, to.y, bot->GetPositionZ());
        return GoTo(tank, bot, Position(to.x, to.y, ground > INVALID_HEIGHT ? ground : bot->GetPositionZ()),
                    {.priority = MovementPriority::MOVEMENT_COMBAT});
    }

    bool StepDue(float off) const
    {
        if (walk.leading || walk.homeward || off > LEAD_TRIGGER || !Settled() || !StepOpen(bot, twin) || !OffTheStack())
        {
            walk.outMs = 0;
            return false;
        }

        if (!walk.outMs)
            walk.outMs = now;

        uint32 const pause = walk.stepMisses < STEP_MISSES ? STEP_PAUSE_MS : STEP_GIVE_UP_MS;
        if (getMSTimeDiff(walk.outMs, now) < OUT_SETTLE_MS ||
            (walk.stepDoneMs && getMSTimeDiff(walk.stepDoneMs, now) < pause))
            return false;

        walk.stepSpot = CampFloor(bot, TankStepSpot(fight, twin, walk.stepMisses));
        return OrbStepClear(bot, walk.stepSpot);
    }

    void JudgeStep() const
    {
        if (!walk.stepUnjudged || walk.homeward)
            return;

        bool const open = StepOpen(bot, twin);
        if (open && !Settled())
            return;

        walk.stepUnjudged = false;
        if (open)
            walk.stepMisses = OffTheStack() ? std::min(walk.stepMisses + 1, STEP_MISSES) : 0;
    }

    bool StepsIn(Position const& spot, float off) const
    {
        if (!walk.stepping)
        {
            JudgeStep();
            walk.stepping = StepDue(off);
            walk.stepMs = now;
            walk.stepReachedMs = 0;
            return walk.stepping;
        }

        bool const open = StepOpen(bot, twin);
        if (!walk.stepReachedMs && To(walk.stepSpot) <= TWIN_STAND_PARK)
            walk.stepReachedMs = now;

        bool const waited =
            walk.stepReachedMs && getMSTimeDiff(walk.stepReachedMs, now) >= STEP_WAIT_MS && Settled();
        if (open && !waited && getMSTimeDiff(walk.stepMs, now) < STEP_CAP_MS)
            return true;

        walk.stepping = false;
        walk.stepUnjudged = open;
        walk.stepDoneMs = now;
        walk.outMs = 0;
        walk.homing = true;
        walk.homeward = true;
        walk.home = HomeAt(spot);
        return false;
    }

    bool ToSpot() const
    {
        Position const spot = CampFloor(bot, TankSpot(fight, colour));
        Position const lead = CampFloor(bot, TankSpot(fight, colour, TWIN_TANK_LEAD - TWIN_TANK_OUT));
        float const off = To(spot);

        bool const stepping = StepsIn(spot, off);
        walk.homing = walk.homing && walk.home.GetExactDist2d(spot) <= TWIN_STAND_UNPARK;
        walk.homeward = walk.homeward && walk.homing && To(walk.home) > TWIN_STAND_PARK;
        NoteDerived(bot, "tv.step", stepping ? "out" : walk.homeward ? "back" : "none");
        if (stepping)
            return !walk.stepReachedMs && Facing(walk.stepSpot);

        bool const holds = twin->GetVictim() == bot;
        if (!holds)
        {
            walk.leading = false;
        }
        else if (!walk.leading && !walk.homeward && off > LEAD_TRIGGER && To(lead) > TWIN_STAND_UNPARK)
        {
            walk.leading = true;
            walk.leadReachedMs = 0;
            walk.homing = false;
        }

        if (walk.leading)
        {
            if (!walk.leadReachedMs && To(lead) > TWIN_STAND_PARK)
                return Facing(lead);

            if (!walk.leadReachedMs)
                walk.leadReachedMs = now;

            if (!Settled() && getMSTimeDiff(walk.leadReachedMs, now) < PARK_SETTLE_MS)
                return false;

            walk.leading = false;
        }

        if (!walk.homing)
        {
            if (off <= TWIN_STAND_UNPARK)
                return false;

            walk.home = holds ? HomeAt(spot) : spot;
        }

        walk.homing = To(walk.home) > TWIN_STAND_PARK;
        return walk.homing && Facing(walk.home);
    }
};

bool HoldTwin(ToCTankAction& tank, Player* bot, TwinColour colour)
{
    Unit* twin = TwinOf(bot, colour);
    if (!twin)
        return false;

    TankWalker const walker{tank, bot, twin, MineOf(bot).tankWalks[Slot(colour)]};
    bool const fetch = FetchDue(bot, twin);
    if (!twin->IsInCombat() && !fetch)
        return walker.ToSpot();

    if (CurrentTargetOf(bot) != twin && tank.Attack(twin))
        return true;

    char const* form = EncounterHelpers::TankFormSpell(AiOf(bot));
    if (form && AiOf(bot)->CastSpell(form, bot))
        return true;

    for (Creature* assigned : ViewOf(bot).twins)
        if (assigned && assigned->GetVictim() != bot && IsTwinTank(bot, assigned) &&
            EncounterHelpers::CastClassTaunt(AiOf(bot), assigned))
            return true;

    return fetch ? walker.Fetch() : walker.ToSpot();
}

bool Holds(Player* bot, TwinColour colour)
{
    Unit* twin = TwinOf(bot, colour);
    return IsTwinAttackable(twin) && IsTwinTank(bot, twin);
}
}

GuidVector ResolveTanks(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return {};

    ObjectGuid flagged;
    for (Group::MemberSlot const& slot : group->GetMemberSlots())
        if (!flagged && (slot.flags & MEMBER_FLAG_MAINTANK))
            flagged = slot.guid;

    std::vector<Player*> tanks = Raiders(bot);
    std::erase_if(tanks, [&](Player* member)
                  { return !member->IsAlive() || (member->GetGUID() != flagged && !IsToCTank(member)); });
    auto const rank = [&](Player* tank)
    { return tank->GetGUID() == flagged ? 0 : group->IsAssistant(tank->GetGUID()) ? 1 : 2; };
    std::size_t const settled = !flagged && !tanks.empty() ? 1 : 0;
    std::ranges::stable_sort(tanks.begin() + settled, tanks.end(), {}, rank);

    GuidVector guids;
    for (std::size_t i = 0; i < std::min<std::size_t>(tanks.size(), 2); ++i)
        guids.push_back(tanks[i]->GetGUID());

    return guids;
}

Player* GetTwinTank(Player* bot, Unit* twin)
{
    GuidVector const& tanks = FightOf(bot).tanks;
    TwinColour const colour = TwinColourOf(twin);
    if (colour == TwinColour::None || tanks.empty())
        return nullptr;

    return ObjectAccessor::GetPlayer(*bot, colour == TwinColour::Light ? tanks.front() : tanks.back());
}

bool IsTwinTank(Player* bot, Unit* twin)
{
    TwinColour const colour = TwinColourOf(twin);
    if (colour == TwinColour::None)
        return false;

    TwinTankRole const role = ViewOf(bot).role;
    if (RaidObs::Active() && IsToCTank(bot))
    {
        constexpr std::array<char const*, 4> NAMES = {"none", "fjola", "eydis", "both"};
        RaidObs::NoteDerived(bot, "tv.tank", NAMES[static_cast<std::size_t>(role)]);
    }

    return role == TwinTankRole::Both ||
           role == (colour == TwinColour::Light ? TwinTankRole::Fjola : TwinTankRole::Eydis);
}

bool FetchDue(Player* bot, Unit* twin)
{
    TwinFight const& fight = FightOf(bot);
    if (twin->GetVictim() == bot)
        return false;

    if (!fight.pull.engaged)
        return IsTwinAttackable(twin) && PullCalled(bot);

    TwinColour const colour = TwinColourOf(twin);
    TwinApproach const& approach = fight.pull.approach[Slot(colour)];
    return approach.valid && twin->GetExactDist2d(TankSpot(fight, colour)) > TAUNT_RANGE &&
           getMSTimeDiff(approach.sinceMs, getMSTime()) >= FETCH_STALL_MS;
}

bool HoldsFjola(Player* bot) { return Holds(bot, TwinColour::Light); }

bool HoldsEydis(Player* bot)
{
    return Holds(bot, TwinColour::Dark) && !IsTwinTank(bot, TwinOf(bot, TwinColour::Light));
}

bool HoldsEitherTwin(Player* bot) { return Holds(bot, TwinColour::Light) || Holds(bot, TwinColour::Dark); }

bool HoldFjola(ToCTankAction& tank, Player* bot) { return HoldTwin(tank, bot, TwinColour::Light); }

bool HoldEydis(ToCTankAction& tank, Player* bot) { return HoldTwin(tank, bot, TwinColour::Dark); }
}
