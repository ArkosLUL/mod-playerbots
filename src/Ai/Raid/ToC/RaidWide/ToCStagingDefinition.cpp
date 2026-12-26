#include "ToCDefinitions.h"

#include "NorthrendBeastsWalk.h"
#include "RaidRows.h"
#include "Strategy.h"
#include "ToCEncounterGate.h"
#include "ToCStagingHelpers.h"

using namespace RaidRows;
using namespace TrialOfTheCrusaderHelpers;
using ToCNorthrendBeasts::BeastsWalkAction;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
bool StandDue(Player* bot)
{
    ToCStagingRead const read = GetToCStagingRead(AiOf(bot));
    return read.held && read.walk;
}

bool WalkToStand(BeastsWalkAction& walk, Player* bot)
{
    ToCStagingRead const read = GetToCStagingRead(AiOf(bot));
    if (!read.held || !read.walk)
        return walk.Stop();

    Position const* spot = walk.WalkInFlight();
    if (spot && spot->GetExactDist2d(read.spot) <= STAGING_STAND_MOVED)
        return true;

    return walk.WalkTo(read.spot, MovementPriority::MOVEMENT_NORMAL);
}

RowAction ToStand() { return MakeRow<BeastsWalkAction>(&WalkToStand); }

void DefineStaging(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("toc staging stand", When(&StandDue), "toc move to staging stand", ToStand(), ACTION_RAID);

    e.Block("toc staging hold", Role::Any, IsToCStagingHeld,
            Family::Follow | Family::CombatFormationMove | Family::SetBehind | Family::TankFace | Family::RearFlank |
                Family::MoveRandom | Family::TankAssist | Family::DpsAssist,
            {"return to stay position", "return"});
    e.Block("toc staging rest guard", Role::Any, IsToCStagingRestHeld, 0, {"eat", "drink"});
    e.Block("toc staging tank form guard", Role::Tank, IsToCStagingHeld, 0, {"caster form"});
    e.Block("toc staging ritual guard", Role::Any, IsToCStagingHeld, 0,
            {"ritual of souls", "join ritual of souls", "use soulwell"});
}
}

EncounterDefinition const& ToCStagingDefinition()
{
    static EncounterDefinition const definition(static_cast<uint32>(ToCEncounter::None), ToCRaidWideGate, nullptr,
                                                &DefineStaging);
    return definition;
}
